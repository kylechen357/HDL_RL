"""
Task 4 — Export Trained PPO Policy to ONNX (fp32)
==================================================
Extracts the MLP actor network from SB3's PPO model and exports it
via torch.onnx.export().  The ONNX graph is then validated with
onnxruntime to confirm numerical equivalence before quantization.

Saves:
  - policy_fp32.onnx
  - export_onnx_results.json
"""

import sys
from unittest.mock import MagicMock
for _mod in ["tensorboard", "torch.utils.tensorboard",
             "torch.utils.tensorboard.writer", "torch.utils.tensorboard.summary"]:
    sys.modules.setdefault(_mod, MagicMock())

import json
import time
import numpy as np
import torch
import torch.nn as nn
import gymnasium as gym
import onnx
import onnxruntime as ort
from stable_baselines3 import PPO

# ── Config ────────────────────────────────────────────────────────────────────
ENV_ID     = "CartPole-v1"
MODEL_PATH = "ppo_cartpole.zip"
ONNX_PATH  = "policy_fp32.onnx"
# ─────────────────────────────────────────────────────────────────────────────


class PolicyExtractor(nn.Module):
    """
    Wraps the SB3 actor network to produce discrete action logits.
    SB3 MlpPolicy separates feature extractor, mlp_extractor, and action_net.
    We compose them here for a single forward pass suitable for ONNX export.
    """
    def __init__(self, policy):
        super().__init__()
        self.features_extractor = policy.features_extractor
        self.mlp_extractor       = policy.mlp_extractor
        self.action_net          = policy.action_net

    def forward(self, obs: torch.Tensor) -> torch.Tensor:
        features        = self.features_extractor(obs)
        latent_pi, _    = self.mlp_extractor(features)
        action_logits   = self.action_net(latent_pi)
        return action_logits


def export_onnx(model: PPO, path: str, obs_shape: tuple) -> dict:
    policy    = model.policy.cpu().eval()
    extractor = PolicyExtractor(policy)

    dummy_input = torch.randn(1, *obs_shape, dtype=torch.float32)

    t0 = time.time()
    torch.onnx.export(
        extractor,
        dummy_input,
        path,
        input_names=["obs"],
        output_names=["action_logits"],
        dynamic_axes={"obs": {0: "batch_size"}, "action_logits": {0: "batch_size"}},
        opset_version=17,
        verbose=False,
    )
    export_time = time.time() - t0

    # ── Validate with onnxruntime ─────────────────────────────────────────────
    onnx_model = onnx.load(path)
    onnx.checker.check_model(onnx_model)

    ort_session = ort.InferenceSession(path, providers=["CPUExecutionProvider"])
    test_obs    = np.random.randn(4, *obs_shape).astype(np.float32)  # batch=4

    # PyTorch reference
    with torch.no_grad():
        pt_logits = extractor(torch.from_numpy(test_obs)).numpy()

    # ONNX Runtime output
    ort_logits = ort_session.run(None, {"obs": test_obs})[0]

    max_diff = float(np.max(np.abs(pt_logits - ort_logits)))
    print(f"  Max logit diff (PT vs ORT): {max_diff:.2e}  {'[PASS]' if max_diff < 1e-4 else '[WARN]'}")

    return {
        "onnx_path":      path,
        "opset":          17,
        "export_time_s":  round(export_time, 4),
        "obs_shape":      list(obs_shape),
        "max_pt_ort_diff": round(max_diff, 8),
        "validation":     "PASS" if max_diff < 1e-4 else "WARN",
    }


def main():
    print("[Task 4] Loading trained PPO model...")
    model = PPO.load(MODEL_PATH)

    env = gym.make(ENV_ID)
    obs_shape = env.observation_space.shape
    env.close()

    print(f"         Exporting to ONNX → {ONNX_PATH}")
    info = export_onnx(model, ONNX_PATH, obs_shape)

    print(f"         Export time : {info['export_time_s']}s")
    print(f"         Validation  : {info['validation']}")

    # Load prior results for the combined record
    with open("train_ppo_results.json") as f:
        prior = json.load(f)

    results = {**prior, "onnx_export": info}
    with open("export_onnx_results.json", "w") as f:
        json.dump(results, f, indent=2)

    print(f"\n[OK] export_onnx_results.json written  |  {ONNX_PATH} ready")
    print("\nNext step: run quantize.py")


if __name__ == "__main__":
    main()
