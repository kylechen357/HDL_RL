"""
Task 5 & 6 — Post-Training Quantization: int8 and int4
=======================================================
Produces two quantized variants of the fp32 policy:

  int8  — torch.quantization.quantize_dynamic()
           Standard PyTorch PTQ; uses per-tensor affine quantization.

  int4  — Manual fixed-point truncation
           Simulates 4-bit signed fixed-point (range −8 to +7).
           Chosen over bitsandbytes for full Windows compatibility and
           transparency: each weight W is scaled, rounded, clamped to
           [−8, 7], then dequantized back to float for inference.
           This mirrors what an FPGA accelerator would implement in hardware.

Saves:
  - policy_int8.pt
  - policy_int4.pt   (state dict with simulated int4 weights)
  - quantize_results.json
"""

import sys
from unittest.mock import MagicMock
for _mod in ["tensorboard", "torch.utils.tensorboard",
             "torch.utils.tensorboard.writer", "torch.utils.tensorboard.summary"]:
    sys.modules.setdefault(_mod, MagicMock())

import json
import time
import copy
import torch
import torch.nn as nn
import numpy as np
from stable_baselines3 import PPO

# ── Config ────────────────────────────────────────────────────────────────────
MODEL_PATH = "ppo_cartpole.zip"
INT8_PATH  = "policy_int8.pt"
INT4_PATH  = "policy_int4.pt"
# ─────────────────────────────────────────────────────────────────────────────


# ── Shared: policy extractor (same as step 3) ─────────────────────────────────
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


# ── int8 via torch.quantization.quantize_dynamic ──────────────────────────────
def quantize_int8(extractor: nn.Module) -> nn.Module:
    model_copy = copy.deepcopy(extractor).cpu().eval()
    quantized  = torch.quantization.quantize_dynamic(
        model_copy,
        {nn.Linear},
        dtype=torch.qint8,
    )
    return quantized


def count_param_bits(model: nn.Module, label: str) -> dict:
    """Estimate total bits for all parameters."""
    total = sum(p.numel() for p in model.parameters())
    return {"label": label, "total_params": total}


# ── int4 via manual fixed-point simulation ────────────────────────────────────
def symmetric_int4_quantize(tensor: torch.Tensor) -> torch.Tensor:
    """
    Per-tensor symmetric int4 quantization simulation.
    Signed 4-bit range: [−8, 7]
    Scale = max(|W|) / 7
    """
    max_val  = tensor.abs().max().clamp(min=1e-8)
    scale    = max_val / 7.0
    w_scaled = (tensor / scale).round().clamp(-8, 7)
    return w_scaled * scale          # dequantize back to float


def quantize_int4(extractor: nn.Module) -> nn.Module:
    """Apply simulated int4 quantization to all Linear layer weights & biases."""
    model_copy = copy.deepcopy(extractor).cpu().eval()
    with torch.no_grad():
        for module in model_copy.modules():
            if isinstance(module, nn.Linear):
                module.weight.data = symmetric_int4_quantize(module.weight.data)
                if module.bias is not None:
                    module.bias.data = symmetric_int4_quantize(module.bias.data)
    return model_copy


# ── Weight-distribution stats (for paper table) ───────────────────────────────
def weight_stats(model: nn.Module) -> dict:
    all_weights = torch.cat([
        p.data.flatten() for p in model.parameters()
    ])
    return {
        "n_params":  int(all_weights.numel()),
        "mean":      float(all_weights.mean()),
        "std":       float(all_weights.std()),
        "min":       float(all_weights.min()),
        "max":       float(all_weights.max()),
        "sparsity":  float((all_weights == 0).float().mean()),
    }


def main():
    print("[Tasks 5&6] Loading trained PPO model...")
    model = PPO.load(MODEL_PATH)
    policy    = model.policy.cpu().eval()
    extractor = PolicyExtractor(policy)

    # ── int8 ──────────────────────────────────────────────────────────────────
    print("\n[Task 5] Applying int8 quantization (torch.quantization.quantize_dynamic)...")
    t0 = time.time()
    model_int8 = quantize_int8(extractor)
    int8_time  = time.time() - t0
    torch.save(model_int8.state_dict(), INT8_PATH)
    print(f"         Done in {int8_time:.3f}s  → {INT8_PATH}")

    # ── int4 ──────────────────────────────────────────────────────────────────
    print("\n[Task 6] Applying int4 fixed-point simulation (symmetric per-tensor)...")
    t0 = time.time()
    model_int4 = quantize_int4(extractor)
    int4_time  = time.time() - t0
    torch.save(model_int4.state_dict(), INT4_PATH)
    print(f"         Done in {int4_time:.3f}s  → {INT4_PATH}")

    # ── Weight distribution stats ─────────────────────────────────────────────
    fp32_stats = weight_stats(extractor)
    int4_stats = weight_stats(model_int4)

    print(f"\n  fp32 weight range : [{fp32_stats['min']:.4f}, {fp32_stats['max']:.4f}]")
    print(f"  int4 weight range : [{int4_stats['min']:.4f}, {int4_stats['max']:.4f}]")
    print(f"  int4 sparsity     : {int4_stats['sparsity']*100:.1f}%")

    # ── Load prior results ────────────────────────────────────────────────────
    with open("export_onnx_results.json") as f:
        prior = json.load(f)

    results = {
        **prior,
        "quantization": {
            "int8": {
                "method":      "torch.quantization.quantize_dynamic",
                "dtype":       "qint8",
                "time_s":      round(int8_time, 4),
                "path":        INT8_PATH,
                "weight_stats": weight_stats(extractor),
            },
            "int4": {
                "method":      "symmetric_per_tensor_fixed_point",
                "bits":        4,
                "range":       "[-8, 7]",
                "time_s":      round(int4_time, 4),
                "path":        INT4_PATH,
                "weight_stats": int4_stats,
            },
        }
    }

    with open("quantize_results.json", "w") as f:
        json.dump(results, f, indent=2)

    print(f"\n[OK] quantize_results.json written")
    print("\nNext step: run evaluate.py")


if __name__ == "__main__":
    main()
