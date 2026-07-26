"""
Task 1 — Gymnasium Environment Setup
====================================
Verifies the environment, logs observation/action space specs,
and runs a random-policy baseline to confirm the env is healthy.

Environment: CartPole-v1  (swap ENV_ID to 'LunarLander-v3' after
             installing Box2D:  pip install swig "gymnasium[box2d]")
"""

import gymnasium as gym
import numpy as np
import json
import time

# ── Config ────────────────────────────────────────────────────────────────────
ENV_ID        = "CartPole-v1"
N_EVAL_EPISODES = 20          # random-policy baseline episodes
SEED          = 42
# ─────────────────────────────────────────────────────────────────────────────


def make_env(env_id: str = ENV_ID, seed: int = SEED) -> gym.Env:
    """Create and seed the environment."""
    env = gym.make(env_id)
    env.reset(seed=seed)
    return env


def print_env_specs(env: gym.Env) -> dict:
    """Print and return environment metadata."""
    obs_space = env.observation_space
    act_space = env.action_space

    specs = {
        "env_id":          ENV_ID,
        "obs_space":       str(obs_space),
        "obs_shape":       list(obs_space.shape),
        "obs_dtype":       str(obs_space.dtype),
        "act_space":       str(act_space),
        "act_is_discrete": isinstance(act_space, gym.spaces.Discrete),
        "act_n":           int(act_space.n) if isinstance(act_space, gym.spaces.Discrete) else None,
    }

    print("=" * 60)
    print(f"  Environment : {specs['env_id']}")
    print(f"  Obs space   : {specs['obs_space']}")
    print(f"  Obs shape   : {specs['obs_shape']}")
    print(f"  Act space   : {specs['act_space']}")
    print("=" * 60)
    return specs


def random_policy_baseline(env: gym.Env, n_episodes: int = N_EVAL_EPISODES) -> dict:
    """
    Roll out a purely random policy to establish a lower-bound reward baseline.
    Returns episode statistics.
    """
    rewards = []
    lengths = []

    for ep in range(n_episodes):
        obs, _ = env.reset()
        ep_reward = 0.0
        ep_len    = 0
        done      = False

        while not done:
            action = env.action_space.sample()          # random action
            obs, reward, terminated, truncated, _ = env.step(action)
            ep_reward += reward
            ep_len    += 1
            done = terminated or truncated

        rewards.append(ep_reward)
        lengths.append(ep_len)

    stats = {
        "policy":         "random",
        "n_episodes":     n_episodes,
        "mean_reward":    float(np.mean(rewards)),
        "std_reward":     float(np.std(rewards)),
        "min_reward":     float(np.min(rewards)),
        "max_reward":     float(np.max(rewards)),
        "mean_ep_length": float(np.mean(lengths)),
    }

    print("\n--- Random Policy Baseline ---")
    print(f"  Episodes    : {stats['n_episodes']}")
    print(f"  Mean reward : {stats['mean_reward']:.2f} ± {stats['std_reward']:.2f}")
    print(f"  Min / Max   : {stats['min_reward']:.1f} / {stats['max_reward']:.1f}")
    print(f"  Mean length : {stats['mean_ep_length']:.1f} steps")
    return stats


def main():
    start = time.time()

    env   = make_env()
    specs = print_env_specs(env)
    stats = random_policy_baseline(env)
    env.close()

    # Persist specs for downstream tasks (training, ONNX export, etc.)
    results = {"env_specs": specs, "random_baseline": stats}
    with open("env_setup_results.json", "w") as f:
        json.dump(results, f, indent=2)

    print(f"\n[OK] env_setup_results.json written  ({time.time()-start:.1f}s)")
    print("\nNext step: run train_ppo.py")


if __name__ == "__main__":
    main()
