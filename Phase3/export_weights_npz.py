"""
Phase 3 — Export PPO Policy Weights to .npz for RISC-V Inference
=================================================================
Extracts the three linear layers from the trained SB3 PPO policy,
applies symmetric per-tensor int8 quantization, and saves everything
(weights, biases, scales) as a single .npz archive.

The same file is used by:
  • phase3/inference.py  (NumPy inference on RISC-V Linux)
  • phase4/tools/export_weights_hex.py  (RTL hex file generation)

Saves:
  phase4/data/policy_int8.npz
  phase3/quant_stats.json   (scale factors for each layer)

Network (SB3 MlpPolicy default):
  obs (4) → Linear(4→64) + Tanh → Linear(64→64) + Tanh → Linear(64→2) → argmax
"""

import sys, os
from unittest.mock import MagicMock
for _m in ["tensorboard", "torch.utils.tensorboard",
           "torch.utils.tensorboard.writer", "torch.utils.tensorboard.summary"]:
    sys.modules.setdefault(_m, MagicMock())

import json, zipfile, io
import numpy as np
import torch
from stable_baselines3 import PPO

# ── Config ────────────────────────────────────────────────────────────────────
MODEL_PATH  = "../ppo_cartpole.zip"
NPZ_PATH    = "../phase4/data/policy_int8.npz"
STATS_PATH  = "quant_stats.json"

# Quantization scales (matched to phase4 hardware parameters)
OBS_SCALE   = 16.0    # 1 LSB = 1/16 of a unit; obs_int8 = round(obs * 16)
W_SCALE     = 64.0    # weight_int8 = round(w * 64), max |w|≈1.1 → max int8=70
ACT_SCALE   = 16.0    # activation_int8 = round(act * 16) post ReLU
BIAS_SCALE  = OBS_SCALE * W_SCALE  # = 1024; accumulator represents float * 1024
# ─────────────────────────────────────────────────────────────────────────────


def symmetric_int8(tensor: np.ndarray, scale: float) -> np.ndarray:
    """Quantize array to int8 using a fixed external scale factor."""
    return np.clip(np.round(tensor * scale), -127, 127).astype(np.int8)


def load_policy_weights(model_path: str) -> dict:
    """Extract policy network weights from SB3 zip archive (no GPU needed)."""
    z   = zipfile.ZipFile(model_path)
    buf = io.BytesIO(z.read("policy.pth"))
    sd  = torch.load(buf, map_location="cpu", weights_only=False)

    return {
        # Layer 1: 4 → 64
        "w1": sd["mlp_extractor.policy_net.0.weight"].numpy(),   # (64, 4)
        "b1": sd["mlp_extractor.policy_net.0.bias"].numpy(),     # (64,)
        # Layer 2: 64 → 64
        "w2": sd["mlp_extractor.policy_net.2.weight"].numpy(),   # (64, 64)
        "b2": sd["mlp_extractor.policy_net.2.bias"].numpy(),     # (64,)
        # Layer 3 (action head): 64 → 2
        "w3": sd["action_net.weight"].numpy(),                    # (2, 64)
        "b3": sd["action_net.bias"].numpy(),                      # (2,)
    }


def quantize_and_export(weights: dict) -> dict:
    """
    Apply fixed-scale int8 quantization to all layers.

    Weight quantization: W_int8 = round(W_float * W_SCALE).clip(-127, 127)
    Bias quantization:   b_int32 = round(b_float * BIAS_SCALE)

    The input/activation scales are chosen so that:
      acc = sum(x_int8 * w_int8) represents float_acc * OBS_SCALE * W_SCALE
      After right-shift by SHIFT=6: result is float_relu * ACT_SCALE
      SHIFT = log2(OBS_SCALE * W_SCALE / ACT_SCALE) = log2(1024/16) = 6

    NOTE: Activation function is Tanh in the trained model but the hardware
          accelerator implements ReLU (see phase4/rtl/nn_accelerator.v).
          Both activations are bounded [0, max] for positive inputs.
          For deployment accuracy, retrain with activation_fn=torch.nn.ReLU.
    """
    w1_int8 = symmetric_int8(weights["w1"], W_SCALE)   # (64, 4)
    b1_int32 = np.round(weights["b1"] * BIAS_SCALE).astype(np.int32)

    w2_int8 = symmetric_int8(weights["w2"], W_SCALE)   # (64, 64)
    b2_int32 = np.round(weights["b2"] * BIAS_SCALE).astype(np.int32)

    w3_int8 = symmetric_int8(weights["w3"], W_SCALE)   # (2, 64)
    b3_int32 = np.round(weights["b3"] * BIAS_SCALE).astype(np.int32)

    # Quantization error stats
    def qerr(orig, qs, s):
        return float(np.max(np.abs(orig - qs.astype(np.float32) / s)))

    stats = {
        "obs_scale":  OBS_SCALE,
        "w_scale":    W_SCALE,
        "act_scale":  ACT_SCALE,
        "bias_scale": BIAS_SCALE,
        "shift":      int(np.round(np.log2(BIAS_SCALE / ACT_SCALE))),
        "w1_max_qerr": qerr(weights["w1"], w1_int8, W_SCALE),
        "w2_max_qerr": qerr(weights["w2"], w2_int8, W_SCALE),
        "w3_max_qerr": qerr(weights["w3"], w3_int8, W_SCALE),
        "w1_range":  [float(w1_int8.min()), float(w1_int8.max())],
        "w2_range":  [float(w2_int8.min()), float(w2_int8.max())],
        "w3_range":  [float(w3_int8.min()), float(w3_int8.max())],
    }

    return {
        "w1": w1_int8, "b1": b1_int32,
        "w2": w2_int8, "b2": b2_int32,
        "w3": w3_int8, "b3": b3_int32,
    }, stats


def fp32_reference_forward(obs: np.ndarray, weights: dict) -> int:
    """Float32 Tanh forward pass — used to sanity-check weight loading."""
    x = np.tanh(obs @ weights["w1"].T + weights["b1"])
    x = np.tanh(x   @ weights["w2"].T + weights["b2"])
    logits = x @ weights["w3"].T + weights["b3"]
    return int(np.argmax(logits))


def int8_relu_forward(obs_int8: np.ndarray, qw: dict, shift: int) -> int:
    """
    Hardware-equivalent int8+ReLU forward pass using NumPy.
    Matches phase4/rtl/nn_accelerator.v computation exactly.
    obs_int8: shape (4,) int8
    """
    def layer(x, w, b, relu=True):
        acc = x.astype(np.int32) @ w.T.astype(np.int32) + b   # (N_out,) int32
        shifted = acc >> shift
        if relu:
            return np.clip(shifted, 0, 127).astype(np.int8)
        return acc  # keep int32 for final layer (argmax)

    a1 = layer(obs_int8, qw["w1"], qw["b1"], relu=True)
    a2 = layer(a1,       qw["w2"], qw["b2"], relu=True)
    a3 = layer(a2,       qw["w3"], qw["b3"], relu=False)
    return int(np.argmax(a3))


def main():
    print("[Phase 3] Exporting PPO policy weights for RISC-V + RTL deployment")
    print(f"          Source model : {MODEL_PATH}")

    weights = load_policy_weights(MODEL_PATH)
    print(f"  Loaded:  w1 {weights['w1'].shape}, w2 {weights['w2'].shape}, "
          f"w3 {weights['w3'].shape}")

    qw, stats = quantize_and_export(weights)
    print(f"  SHIFT   = {stats['shift']}")
    print(f"  w1 err  = {stats['w1_max_qerr']:.4f}")
    print(f"  w2 err  = {stats['w2_max_qerr']:.4f}")
    print(f"  w3 err  = {stats['w3_max_qerr']:.4f}")

    # Sanity check: compare fp32 Tanh vs int8 ReLU for 100 random inputs
    np.random.seed(0)
    n_agree = 0
    test_obs_list = []
    for _ in range(100):
        obs = np.array([
            np.random.uniform(-2.0, 2.0),   # position (safe range)
            np.random.uniform(-1.5, 1.5),   # velocity
            np.random.uniform(-0.2, 0.2),   # angle
            np.random.uniform(-1.5, 1.5),   # angular vel
        ], dtype=np.float32)
        obs_int8 = np.clip(np.round(obs * OBS_SCALE), -127, 127).astype(np.int8)
        fp32_action  = fp32_reference_forward(obs, weights)
        int8_action  = int8_relu_forward(obs_int8, qw, stats["shift"])
        if fp32_action == int8_action:
            n_agree += 1
        test_obs_list.append(obs.tolist())

    print(f"  Action agreement (fp32 Tanh vs int8 ReLU): {n_agree}/100")
    stats["action_agreement_pct"] = n_agree

    # Save npz (includes both int8 weights and float32 originals for Phase 3 script)
    np.savez(
        NPZ_PATH,
        # int8 quantized (for hardware-equivalent inference)
        w1=qw["w1"], b1=qw["b1"],
        w2=qw["w2"], b2=qw["b2"],
        w3=qw["w3"], b3=qw["b3"],
        # fp32 originals (for Tanh inference on RISC-V CPU, Phase 3 default)
        w1_fp32=weights["w1"].astype(np.float32),
        b1_fp32=weights["b1"].astype(np.float32),
        w2_fp32=weights["w2"].astype(np.float32),
        b2_fp32=weights["b2"].astype(np.float32),
        w3_fp32=weights["w3"].astype(np.float32),
        b3_fp32=weights["b3"].astype(np.float32),
        # Metadata
        obs_scale=np.float32(OBS_SCALE),
        w_scale=np.float32(W_SCALE),
        act_scale=np.float32(ACT_SCALE),
        shift=np.int32(stats["shift"]),
    )
    print(f"\n  Saved → {NPZ_PATH}")

    with open(STATS_PATH, "w") as f:
        json.dump(stats, f, indent=2)
    print(f"  Saved → {STATS_PATH}")
    print("\n[OK] Run phase4/tools/export_weights_hex.py to generate RTL hex files.")


if __name__ == "__main__":
    main()
