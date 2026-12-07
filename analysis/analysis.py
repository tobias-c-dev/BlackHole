import io
import multiprocessing as mp
import pandas as pd
import numpy as np
import matplotlib
matplotlib.use("Agg")  # Force fast off-screen rendering for worker processes
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from PIL import Image

# Load data globally so forked worker processes share it in memory
df = pd.read_csv("../results/trajectory.csv")
pf = pd.read_csv("../results/params.csv")
M, a = float(pf["bh.M"][0]), float(pf["bh.a"][0])
r_horizon = M + np.sqrt(max(0.0, M**2 - a**2))
max_r = max(df["x"].abs().max(), df["y"].abs().max()) * 1.15

# Precompute 3D horizon sphere mesh once
u, v = np.mgrid[0:2*np.pi:20j, 0:np.pi:10j]
xs = r_horizon * np.cos(u) * np.sin(v)
ys = r_horizon * np.sin(u) * np.sin(v)
zs = r_horizon * np.cos(v)

def render_frame(idx):
    fig = plt.figure(figsize=(11, 5), facecolor="#0b0d17", dpi=85)

    # Left: 2D Top-Down
    ax2d = fig.add_subplot(121, facecolor="#0b0d17")
    ax2d.set_aspect("equal")
    ax2d.set_title("Top-Down View (X-Y)", color="white")
    ax2d.tick_params(colors="white")
    ax2d.add_patch(plt.Circle((0, 0), r_horizon, color="black", ec="#ff6b35", lw=1.5, zorder=5))
    ax2d.plot(df["x"].iloc[:idx+1], df["y"].iloc[:idx+1], color="#4cc9f0", lw=1.2)
    ax2d.plot([df["x"].iloc[idx]], [df["y"].iloc[idx]], "o", color="#f72585", markersize=7, zorder=6)
    ax2d.set_xlim(-max_r, max_r)
    ax2d.set_ylim(-max_r, max_r)
    ax2d.grid(True, color="#1f2438", linestyle="--", linewidth=0.6)

    # Right: 3D View
    ax3d = fig.add_subplot(122, projection="3d", facecolor="#0b0d17")
    ax3d.set_title("3D Kerr Orbit", color="white")
    ax3d.tick_params(colors="white")
    ax3d.xaxis.pane.fill = ax3d.yaxis.pane.fill = ax3d.zaxis.pane.fill = False
    ax3d.plot_surface(xs, ys, zs, color="black", edgecolor="#ff6b35", linewidth=0.3, alpha=0.9)
    ax3d.plot(df["x"].iloc[:idx+1], df["y"].iloc[:idx+1], df["z"].iloc[:idx+1], color="#4cc9f0", lw=1.2)
    ax3d.plot(
        np.array([df["x"].iloc[idx]]),
        np.array([df["y"].iloc[idx]]),
        np.array([df["z"].iloc[idx]]),
        "o", color="#f72585", markersize=7
    )
    ax3d.set_xlim(-max_r, max_r)
    ax3d.set_ylim(-max_r, max_r)
    ax3d.set_zlim(-max_r, max_r)

    fig.suptitle(f"t = {df['t'].iloc[idx]:.1f}  |  r = {df['r'].iloc[idx]:.2f}", color="white")
    plt.tight_layout()

    # Render directly into an in-memory PNG buffer (no slow temp files on disk)
    buf = io.BytesIO()
    fig.savefig(buf, format="png", facecolor=fig.get_facecolor())
    plt.close(fig)
    buf.seek(0)
    img = Image.open(buf).convert("RGB")
    buf.close()
    return img


if __name__ == "__main__":
    frame_indices = list(range(0, len(df), 2))
    num_cores = min(2, mp.cpu_count())
    print(f"Rendering {len(frame_indices)} frames across {num_cores} CPU cores...")

    with mp.Pool(processes=num_cores) as pool:
        frames = pool.map(render_frame, frame_indices)

    frames[0].save(
        "../results/orbit.gif",
        save_all=True,
        append_images=frames[1:],
        duration=40,  # FPS
        loop=0
    )
    print("Saved orbit.gif")
