import pandas as pd, numpy as np
import matplotlib
matplotlib.use("QtAgg")
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

saveFig = False

df = pd.read_csv("../results/trajectory.csv")
pf = pd.read_csv("../results/params.csv")
M, a = float(pf["bh.M"][0]), float(pf["bh.a"][0])
rh = M + np.sqrt(max(0.0, M**2 - a**2))
rho = np.sqrt(rh**2 + a**2)
lim = df[["x", "y", "z"]].abs().max().max() * 1.1

u, v = np.mgrid[0:2*np.pi:30j, 0:np.pi:15j]
fig = plt.figure(figsize=(8, 8), facecolor="#0b0d17")
ax = fig.add_subplot(111, projection="3d", facecolor="#0b0d17")
ax.plot_surface(rho*np.cos(u)*np.sin(v), rho*np.sin(u)*np.sin(v), rh*np.cos(v),
                color="black", edgecolor="#ff6b35", linewidth=0.3)
ax.plot(df.x, df.y, df.z, color="#4cc9f0", lw=1)
ax.set_xlim(-lim, lim); ax.set_ylim(-lim, lim); ax.set_zlim(-lim, lim)
ax.set_box_aspect((1, 1, 1))

step = 5
idx = range(0, len(df), step)
dot, = ax.plot([df.x[0]], [df.y[0]], [df.z[0]], "o", color="#f72585", ms=7)

def update(k):
    dot.set_data_3d([df.x[k]], [df.y[k]], [df.z[k]])
    return dot,

anim = FuncAnimation(fig, update, frames=idx, interval=40, blit=False)
if saveFig:
    anim.save("../results/orbit.mp4", writer="ffmpeg", fps=30, dpi=120)
plt.show()