
import pandas as pd
import numpy as np
import matplotlib

matplotlib.use("QtAgg")

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

saveFig = False

zoom = 1.2       # Increase to zoom out, decrease to zoom in
bhScale = 2.5    # Minimum viewing scale relative to black hole

step = 5       # Plot every nth trajectory point
interval = 40    # Animation interval in milliseconds



df = pd.read_csv("../results/trajectory.csv")
pf = pd.read_csv("../results/params.csv")

M = float(pf["bh.M"][0])
a = float(pf["bh.a"][0])

rh = M + np.sqrt(max(0.0, M**2 - a**2))
rho = np.sqrt(rh**2 + a**2)

trajectory_extent = df[["x", "y", "z"]].abs().max().max()

lim = max(
    zoom * trajectory_extent,
    bhScale * rho
)


u, v = np.mgrid[0:2*np.pi:30j, 0:np.pi:15j]

fig = plt.figure(figsize=(8, 8), facecolor="#0b0d17")

ax = fig.add_subplot(
    111,
    projection="3d",
    facecolor="#0b0d17"
)

ax.plot_surface(
    rho*np.cos(u)*np.sin(v),
    rho*np.sin(u)*np.sin(v),
    rh*np.cos(v),
    color="black",
    edgecolor="#ff6b35",
    linewidth=0.3
)

ax.plot(
    df.x,
    df.y,
    df.z,
    color="#4cc9f0",
    lw=1
)

ax.set_xlim(-lim, lim)
ax.set_ylim(-lim, lim)
ax.set_zlim(-lim, lim)

ax.set_box_aspect((1, 1, 1))

# Dark styling
ax.tick_params(colors="white")

ax.set_xlabel("X", color="white")
ax.set_ylabel("Y", color="white")
ax.set_zlabel("Z", color="white")

idx = range(0, len(df), step)

dot, = ax.plot(
    [df.x.iloc[0]],
    [df.y.iloc[0]],
    [df.z.iloc[0]],
    "o",
    color="#f72585",
    ms=7
)

def update(k):
    dot.set_data_3d(
        [df.x.iloc[k]],
        [df.y.iloc[k]],
        [df.z.iloc[k]]
    )
    return dot,

anim = FuncAnimation(
    fig,
    update,
    frames=idx,
    interval=interval,
    blit=False
)

if saveFig:
    anim.save(
        "../results/orbit.mp4",
        writer="ffmpeg",
        fps=30,
        dpi=120
    )

plt.show()
