"""Writes a SYNTHETIC sequence in EuRoC folder format, with exact truth and EuRoC-like
IMU noise. It tests the pipeline. Results on it must never be called real-data results."""
import sys
from pathlib import Path

import numpy as np
from scipy.spatial.transform import Rotation


def main(out="data/synthetic", T=120.0, fs=200.0, seed=7):
    r = np.random.default_rng(seed)
    t = np.arange(0, T, 1 / fs)
    W = 2 * np.pi * np.array([0.07, 0.11, 0.05])
    A = np.array([4.0, 3.0, 0.6])
    o = np.array([0, 0, 1.5])
    p = A * np.sin(np.outer(t, W)) + o
    v = A * W * np.cos(np.outer(t, W))
    a = -A * W**2 * np.sin(np.outer(t, W))
    yaw = 0.5 * np.sin(0.2 * t)
    # Tilt follows thrust direction, as on a multirotor.
    thrust = a + [0, 0, 9.81]
    z = thrust / np.linalg.norm(thrust, axis=1, keepdims=True)
    xc = np.stack([np.cos(yaw), np.sin(yaw), 0 * yaw], 1)
    y = np.cross(z, xc)
    y /= np.linalg.norm(y, axis=1, keepdims=True)
    x = np.cross(y, z)
    R = np.stack([x, y, z], 2)
    dR = np.einsum("nji,njk->nik", R[:-1], R[1:])  # body-frame relative rotation
    w = np.stack([dR[:, 2, 1] - dR[:, 1, 2], dR[:, 0, 2] - dR[:, 2, 0], dR[:, 1, 0] - dR[:, 0, 1]], 1) / 2 * fs
    w = np.vstack([w, w[-1]])
    f = np.einsum("nji,nj->ni", R, thrust)
    dt = 1 / fs
    bg = np.cumsum(r.normal(0, 1.9e-5 * np.sqrt(dt), (len(t), 3)), 0)
    ba = np.cumsum(r.normal(0, 3e-3 * np.sqrt(dt), (len(t), 3)), 0)
    wm = w + bg + r.normal(0, 1.7e-4 / np.sqrt(dt), w.shape)
    fm = f + ba + r.normal(0, 2e-3 / np.sqrt(dt), f.shape)
    q = Rotation.from_matrix(R).as_quat()  # x y z w
    ns = (t * 1e9).astype(np.int64) + 10**12
    root = Path(out) / "mav0"
    (root / "imu0").mkdir(parents=True, exist_ok=True)
    (root / "state_groundtruth_estimate0").mkdir(parents=True, exist_ok=True)
    with open(root / "imu0/data.csv", "w") as h:
        h.write("#timestamp,wx,wy,wz,ax,ay,az\n")
        for i in range(len(t)):
            h.write(f"{ns[i]},{wm[i,0]:.9f},{wm[i,1]:.9f},{wm[i,2]:.9f},{fm[i,0]:.9f},{fm[i,1]:.9f},{fm[i,2]:.9f}\n")
    with open(root / "state_groundtruth_estimate0/data.csv", "w") as h:
        h.write("#timestamp,px,py,pz,qw,qx,qy,qz,vx,vy,vz\n")
        for i in range(len(t)):
            h.write(
                f"{ns[i]},{p[i,0]:.7f},{p[i,1]:.7f},{p[i,2]:.7f},{q[i,3]:.9f},{q[i,0]:.9f},{q[i,1]:.9f},{q[i,2]:.9f},"
                f"{v[i,0]:.7f},{v[i,1]:.7f},{v[i,2]:.7f}\n"
            )
    print("wrote", out)


if __name__ == "__main__":
    main(*sys.argv[1:2])
