import csv, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

with open("output/benchmark_results.csv") as f:
    rows = list(csv.DictReader(f))

sizes   = [int(r["size"])   for r in rows]
bubble  = [float(r["bubble"])  if r["bubble"]  !="N/A" else None for r in rows]
shaker  = [float(r["shaker"])  if r["shaker"]  !="N/A" else None for r in rows]
heap    = [float(r["heap"])    for r in rows]
stdsort = [float(r["stdsort"]) for r in rows]

COLORS = {"bubble":"#E74C3C","shaker":"#F39C12","heap":"#27AE60","stdsort":"#2980B9"}
LABELS = {"bubble":"Bubble sort","shaker":"Shaker sort","heap":"Heap Sort","stdsort":"std::sort"}

plt.rcParams.update({"font.family":"DejaVu Sans","font.size":11,"figure.dpi":150,"grid.alpha":0.35})

fig, axes = plt.subplots(1,2,figsize=(15,6))
fig.suptitle("Сравнение алгоритмов сортировки", fontsize=14, fontweight="bold")

ax = axes[0]
ax.set_title("Линейный масштаб (n ≤ 20 000)")
for key, data in [("bubble",bubble),("shaker",shaker),("heap",heap),("stdsort",stdsort)]:
    pts = [(x,y) for x,y in zip(sizes,data) if y is not None and x<=20000]
    if pts: ax.plot(*zip(*pts),"o-",color=COLORS[key],label=LABELS[key],lw=2,ms=6)
ax.set_xlabel("n"); ax.set_ylabel("Время (мс)")
ax.xaxis.set_major_formatter(ticker.FuncFormatter(lambda x,_:f"{int(x):,}"))
ax.legend(); ax.grid(True); ax.set_xlim(left=0); ax.set_ylim(bottom=0)

ax2 = axes[1]
ax2.set_title("Логарифмическая шкала")
for key, data in [("bubble",bubble),("shaker",shaker),("heap",heap),("stdsort",stdsort)]:
    pts = [(x,y) for x,y in zip(sizes,data) if y is not None]
    if pts: ax2.plot(*zip(*pts),"o-",color=COLORS[key],label=LABELS[key],lw=2,ms=6)
ax2.set_xlabel("n"); ax2.set_ylabel("Время (мс, лог.)")
ax2.set_xscale("log"); ax2.set_yscale("log")
ax2.xaxis.set_major_formatter(ticker.FuncFormatter(lambda x,_:f"{int(x):,}"))
ax2.legend(); ax2.grid(True,which="both")

plt.tight_layout()
plt.savefig("output/sort_comparison.png", bbox_inches="tight")
print("Сохранено в: output/sort_comparison.png")

fig2,ax3 = plt.subplots(figsize=(9,5))
ax3.set_title("Близкое сравнение Heap Sort и std::sort", fontweight="bold")
for key,data in [("heap",heap),("stdsort",stdsort)]:
    ax3.plot(sizes,data,"o-",color=COLORS[key],label=LABELS[key],lw=2.5,ms=7)
ax3.set_xlabel("n"); ax3.set_ylabel("Время (мс)")
ax3.xaxis.set_major_formatter(ticker.FuncFormatter(lambda x,_:f"{int(x):,}"))
ax3.legend(); ax3.grid(True,alpha=0.4); ax3.set_xlim(left=0); ax3.set_ylim(bottom=0)
plt.tight_layout()
plt.savefig("output/heap_vs_std.png", bbox_inches="tight")
print("Сохранено в: output/heap_vs_std.png")