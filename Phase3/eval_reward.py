#!/usr/bin/env python3
"""
eval_reward.py — CartPole episode reward for each policy variant
================================================================
Runs on the HOST (requires numpy and gymnasium/gym).
Saves reward.json which compare.py reads for the Reward column.

Usage:
    python3 phase3/eval_reward.py
    python3 phase3/eval_reward.py --episodes 200 --out reward.json
"""

import argparse
import json
import math
import os

import numpy as np

try:
    import gymnasium as gym
    _RESET_KWARGS = True   # gymnasium reset() accepts seed=
except ImportError:
    import gym
    _RESET_KWARGS = False

SCRIPT_DIR = os.path.dirname(os.path.realpath(__file__))
DEFAULT_WEIGHTS = os.path.join(SCRIPT_DIR, "../phase4/data/policy_int8.npz")
DEFAULT_OUT     = os.path.join(SCRIPT_DIR, "reward.json")


# ── Policy implementations ────────────────────────────────────────────────────

def fp32_tanh_policy(w):
    def fn(obs):
        x = np.array(obs, dtype=np.float32)
        def layer(inp, wt, b, act=True):
            out = inp @ wt.T.astype(np.float32) + b.astype(np.float32)
            return np.tanh(out) if act else out
        a1 = layer(x,  w["w1"].astype(np.float32), w["b1"].astype(np.float32))
        a2 = layer(a1, w["w2"].astype(np.float32), w["b2"].astype(np.float32))
        a3 = layer(a2, w["w3"].astype(np.float32), w["b3"].astype(np.float32), act=False)
        return int(np.argmax(a3))
    return fn


def int8_tanh_policy(w):
    shift = int(w["shift"])
    obs_scale = float(w["obs_scale"])

    def fn(obs):
        obs_i8 = np.clip(np.round(np.array(obs, dtype=np.float32) * obs_scale),
                         -127, 127).astype(np.int8)

        def layer(x, wt, b, act=True):
            acc = x.astype(np.int32) @ wt.T.astype(np.int32) + b.astype(np.int32)
            if act:
                return np.clip(
                    np.round(np.tanh(acc.astype(np.float32) / (1 << shift)) * 127),
                    -127, 127).astype(np.int8)
            return acc

        a1 = layer(obs_i8, w["w1"], w["b1"])
        a2 = layer(a1,     w["w2"], w["b2"])
        a3 = layer(a2,     w["w3"], w["b3"], act=False)
        return int(np.argmax(a3))
    return fn


def int8_relu_policy(w):
    shift = int(w["shift"])
    obs_scale = float(w["obs_scale"])

    def fn(obs):
        obs_i8 = np.clip(np.round(np.array(obs, dtype=np.float32) * obs_scale),
                         -127, 127).astype(np.int8)

        def layer(x, wt, b, relu=True):
            acc = x.astype(np.int32) @ wt.T.astype(np.int32) + b.astype(np.int32)
            if relu:
                return np.clip(acc >> shift, 0, 127).astype(np.int8)
            return acc

        a1 = layer(obs_i8, w["w1"], w["b1"])
        a2 = layer(a1,     w["w2"], w["b2"])
        a3 = layer(a2,     w["w3"], w["b3"], relu=False)
        return int(np.argmax(a3))
    return fn


# ── Episode runner ────────────────────────────────────────────────────────────

def run_episodes(policy_fn, n_episodes, seed=42):
    env = gym.make("CartPole-v1")
    rewards = []
    for i in range(n_episodes):
        if _RESET_KWARGS:
            obs, _ = env.reset(seed=seed + i)
        else:
            env.seed(seed + i)
            obs = env.reset()
        total = 0.0
        while True:
            action = policy_fn(obs)
            step = env.step(action)
            obs, r, done = step[0], step[1], step[2] or step[3]
            total += r
            if done:
                break
        rewards.append(total)
    env.close()
    return rewards


def summarize(rewards):
    n = len(rewards)
    mean = sum(rewards) / n
    std  = math.sqrt(sum((r - mean) ** 2 for r in rewards) / n)
    return {
        "mean_reward": round(mean, 2),
        "std_reward":  round(std,  2),
        "min_reward":  min(rewards),
        "max_reward":  max(rewards),
        "n_episodes":  n,
    }


# ── Main ─────────────────────────────────────────────────────────────────────

def main():
    ap = argparse.ArgumentParser(description="Measure CartPole reward per policy variant")
    ap.add_argument("--weights",  default=DEFAULT_WEIGHTS)
    ap.add_argument("--episodes", type=int, default=100)
    ap.add_argument("--seed",     type=int, default=42)
    ap.add_argument("--out",      default=DEFAULT_OUT)
    args = ap.parse_args()

    weights_path = os.path.realpath(args.weights)
    if not os.path.exists(weights_path):
        raise FileNotFoundError(f"Weights not found: {weights_path}")

    w = dict(np.load(weights_path, allow_pickle=False))
    print(f"  Weights : {weights_path}")
    print(f"  Episodes: {args.episodes}  seed={args.seed}")
    print()

    variants = [
        ("fp32_tanh",    fp32_tanh_policy(w)),
        ("int8_tanh",    int8_tanh_policy(w)),
        ("int8_relu_hw", int8_relu_policy(w)),
    ]

    results = {}
    for name, policy in variants:
        print(f"  {name:<18} running {args.episodes} episodes ...", end=" ", flush=True)
        rewards = run_episodes(policy, args.episodes, seed=args.seed)
        s = summarize(rewards)
        results[name] = s
        print(f"mean={s['mean_reward']:.1f}  std={s['std_reward']:.1f}  "
              f"min={s['min_reward']:.0f}  max={s['max_reward']:.0f}")

    with open(args.out, "w") as f:
        json.dump(results, f, indent=2)
    print(f"\n[OK] Reward data → {args.out}")

    # Summary table
    print()
    print(f"  {'Variant':<18}  {'Mean':>8}  {'Std':>7}  {'Min':>5}  {'Max':>5}")
    print(f"  {'-'*18}  {'-'*8}  {'-'*7}  {'-'*5}  {'-'*5}")
    for name, s in results.items():
        print(f"  {name:<18}  {s['mean_reward']:>8.1f}  {s['std_reward']:>7.1f}  "
              f"{s['min_reward']:>5.0f}  {s['max_reward']:>5.0f}")
    print()


if __name__ == "__main__":
    main()