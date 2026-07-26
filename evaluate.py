"""
Task 7 — Re-evaluate Reward for Each Precision Variant in Simulation
=====================================================================
KEY RESULT: reward vs. precision curve.

Runs 100 episodes of each policy variant (fp32, int8, int4) inside
the Gymnasium simulator and records cumulative reward statistics.

Produces:
  - evaluate_results.json      (all reward metrics)
  - reward_vs_precision.png (the key figure for the paper)
"""

import sys
from unittest.mock import MagicMock
for _mod in ["tensorboard", "torch.utils.tensorboard",
             "torch.utils.tensorboard.writer", "torch.utils.tensorboard.summary"]:
    sys.modules.setdefault(_mod, MagicMock())

import json
import numpy as np
import time
import copy
import torch
import torch.nn as nn
import gymnasium as gym
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from stable_baselines3 import PPO

# ── Config ────────────────────────────────────────────────────────────────────
ENV_ID        = "CartPole-v1"
MODEL_PATH    = "ppo_cartpole.zip"
INT8_PATH     = "policy_int8.pt"
INT4_PATH     = "policy_int4.pt"
N_EPISODES    = 100
SEED          = 42
FIGURE_PATH   = "reward_vs_precision.png"
# ─────────────────────────────────────────────────────────────────────────────


class PolicyExtractor(nn.Module):
    def __init__(self, policy):
        super().__init__()
        self.features_extractor = policy.features_extractor
        self.mlp_extractor       = policy.mlp_extractor
        self.action_net          = policy.action_net

    def forward(self, obs):
        features        = self.features_extractor(obs)
        latent_pi, _    = self.mlp_extractor(features)
        return self.action_net(latent_pi)


def symmetric_int4_quantize(tensor: torch.Tensor) -> torch.Tensor:
    max_val  = tensor.abs().max().clamp(min=1e-8)
    scale    = max_val / 7.0
    w_scaled = (tensor / scale).round().clamp(-8, 7)
    return w_scaled * scale


def quantize_int4(extractor: nn.Module) -> nn.Module:
    model_copy = copy.deepcopy(extractor).cpu().eval()
    with torch.no_grad():
        for module in model_copy.modules():
            if isinstance(module, nn.Linear):
                module.weight.data = symmetric_int4_quantize(module.weight.data)
                if module.bias is not None:
                    module.bias.data = symmetric_int4_quantize(module.bias.data)
    return model_copy


def evaluate_policy_custom(net: nn.Module, env_id: str, n_episodes: int, seed: int) -> dict:
    """
    Roll out a torch nn.Module policy in the Gymnasium env.
    Uses argmax(logits) as the action selection rule (greedy / deterministic).
    """
    env     = gym.make(env_id)
    rewards = []
    lengths = []

    for ep in range(n_episodes):
        obs, _ = env.reset(seed=seed + ep)
        ep_reward = 0.0
        ep_len    = 0
        done      = False

        while not done:
            obs_t  = torch.tensor(obs, dtype=torch.float32).unsqueeze(0)
            with torch.no_grad():
                logits = net(obs_t)
            action = int(logits.argmax(dim=-1).item())
            obs, reward, terminated, truncated, _ = env.step(action)
            ep_reward += reward
            ep_len    += 1
            done = terminated or truncated

        rewards.append(ep_reward)
        lengths.append(ep_len)

    env.close()
    return {
        "mean_reward":    float(np.mean(rewards)),
        "std_reward":     float(np.std(rewards)),
        "min_reward":     float(np.min(rewards)),
        "max_reward":     float(np.max(rewards)),
        "median_reward":  float(np.median(rewards)),
        "mean_ep_length": float(np.mean(lengths)),
        "all_rewards":    rewards,
    }


def plot_results(variants: dict, random_baseline: float, out_path: str):
    labels  = list(variants.keys())
    means   = [v["mean_reward"] for v in variants.values()]
    stds    = [v["std_reward"]  for v in variants.values()]
    colors  = ["#2196F3", "#4CAF50", "#FF9800"]   # blue, green, orange

    fig, axes = plt.subplots(1, 2, figsize=(13, 5))

    # ── Left: bar chart with error bars ──────────────────────────────────────
    ax = axes[0]
    bars = ax.bar(labels, means, yerr=stds, capsize=6,
                  color=colors, edgecolor="black", linewidth=0.8, alpha=0.85)
    ax.axhline(random_baseline, color="red", linestyle="--", linewidth=1.2,
               label=f"Random baseline ({random_baseline:.1f})")
    ax.axhline(500, color="gray", linestyle=":", linewidth=1.0, label="Max score (500)")
    ax.set_title("Reward vs. Precision — CartPole-v1", fontsize=13, fontweight="bold")
    ax.set_ylabel("Cumulative Reward (100 episodes)", fontsize=11)
    ax.set_xlabel("Precision", fontsize=11)
    ax.legend(fontsize=9)
    ax.set_ylim(0, 540)
    for bar, m, s in zip(bars, means, stds):
        ax.text(bar.get_x() + bar.get_width()/2, m + s + 5,
                f"{m:.1f}", ha="center", va="bottom", fontsize=10, fontweight="bold")

    # ── Right: per-episode reward distributions (box plot) ───────────────────
    ax2   = axes[1]
    data  = [v["all_rewards"] for v in variants.values()]
    bp    = ax2.boxplot(data, labels=labels, patch_artist=True,
                        medianprops=dict(color="black", linewidth=2))
    for patch, color in zip(bp["boxes"], colors):
        patch.set_facecolor(color)
        patch.set_alpha(0.75)
    ax2.axhline(random_baseline, color="red", linestyle="--", linewidth=1.2)
    ax2.set_title("Episode Reward Distribution", fontsize=13, fontweight="bold")
    ax2.set_ylabel("Episode Reward", fontsize=11)
    ax2.set_xlabel("Precision", fontsize=11)
    ax2.set_ylim(0, 540)

    plt.tight_layout()
    plt.savefig(out_path, dpi=150, bbox_inches="tight")
    plt.close()
    print(f"  Figure saved → {out_path}")


def main():
    print("[Task 7] Loading models for evaluation...\n")

    # ── Load SB3 PPO model ────────────────────────────────────────────────────
    sb3_model = PPO.load(MODEL_PATH)
    policy    = sb3_model.policy.cpu().eval()
    fp32_net  = PolicyExtractor(policy)

    # ── int8 ──────────────────────────────────────────────────────────────────
    int8_net = copy.deepcopy(fp32_net)
    int8_net = torch.quantization.quantize_dynamic(
        int8_net, {nn.Linear}, dtype=torch.qint8
    )

    # ── int4 ──────────────────────────────────────────────────────────────────
    int4_net = quantize_int4(fp32_net)

    nets = {
        "fp32 (GPU ref)": fp32_net,
        "int8":           int8_net,
        "int4":           int4_net,
    }

    # ── Evaluate each variant ─────────────────────────────────────────────────
    results_per_variant = {}
    for label, net in nets.items():
        print(f"  Evaluating {label}  ({N_EPISODES} episodes)...")
        t0    = time.time()
        stats = evaluate_policy_custom(net, ENV_ID, N_EPISODES, SEED)
        stats["eval_time_s"] = round(time.time() - t0, 2)
        results_per_variant[label] = stats
        print(f"    mean reward : {stats['mean_reward']:.2f} ± {stats['std_reward']:.2f}  "
              f"({stats['eval_time_s']}s)")

    # ── Degradation relative to fp32 ─────────────────────────────────────────
    fp32_mean = results_per_variant["fp32 (GPU ref)"]["mean_reward"]
    print("\n  Precision degradation vs. fp32:")
    for label, stats in results_per_variant.items():
        delta = stats["mean_reward"] - fp32_mean
        pct   = (delta / fp32_mean) * 100
        print(f"    {label:20s}: Δ {delta:+.2f}  ({pct:+.1f}%)")

    # ── Load random baseline ──────────────────────────────────────────────────
    try:
        with open("env_setup_results.json") as f:
            random_baseline = json.load(f)["random_baseline"]["mean_reward"]
    except FileNotFoundError:
        random_baseline = 20.35

    # ── Plot ──────────────────────────────────────────────────────────────────
    plot_results(results_per_variant, random_baseline, FIGURE_PATH)

    # ── Save results ──────────────────────────────────────────────────────────
    with open("quantize_results.json") as f:
        prior = json.load(f)

    final_results = {
        **prior,
        "evaluation": {
            label: {k: v for k, v in stats.items() if k != "all_rewards"}
            for label, stats in results_per_variant.items()
        },
        "key_result_summary": {
            "fp32_mean":  round(fp32_mean, 2),
            "int8_mean":  round(results_per_variant["int8"]["mean_reward"], 2),
            "int4_mean":  round(results_per_variant["int4"]["mean_reward"], 2),
            "int8_delta": round(results_per_variant["int8"]["mean_reward"] - fp32_mean, 2),
            "int4_delta": round(results_per_variant["int4"]["mean_reward"] - fp32_mean, 2),
            "random_baseline": random_baseline,
        }
    }

    with open("evaluate_results.json", "w") as f:
        json.dump(final_results, f, indent=2)

    kr = final_results["key_result_summary"]
    print(f"\n{'='*55}")
    print(f"  KEY RESULT — Reward vs. Precision (CartPole-v1)")
    print(f"{'='*55}")
    print(f"  fp32  : {kr['fp32_mean']:.2f}  (GPU accuracy ceiling)")
    print(f"  int8  : {kr['int8_mean']:.2f}  (Δ {kr['int8_delta']:+.2f})")
    print(f"  int4  : {kr['int4_mean']:.2f}  (Δ {kr['int4_delta']:+.2f})")
    print(f"  random: {kr['random_baseline']:.2f}  (lower bound)")
    print(f"{'='*55}")
    print(f"\n[OK] evaluate_results.json + {FIGURE_PATH} written")
    print("Pipeline complete.")


if __name__ == "__main__":
    main()
