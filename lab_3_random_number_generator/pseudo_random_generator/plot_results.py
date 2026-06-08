import csv
import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
import numpy as np

# Тоже только для тестов, чтобы верная директория была
print("Текущая директория:", os.getcwd())

COLORS = {
    "ModLCG": "#2196F3",
    "ModXorshift": "#4CAF50",
    "ModLFG": "#FF9800",
    "std::mt19937": "#E53935",
}
plt.rcParams.update({
    "figure.facecolor": "white",
    "axes.facecolor": "white",
    "axes.grid": True,
    "grid.alpha": 0.3,
    "font.size": 11,
})

OUT_DIR = "./output/plots"
os.makedirs(OUT_DIR, exist_ok=True)

stats: dict[str, list[dict]] = {}
with open("./output/prng_report.csv", newline="", encoding="cp1252") as f:
    for row in csv.DictReader(f):
        gen = row.get("Generator", "")
        if not gen or gen.startswith("-") or gen.startswith("Тест") or gen == "Generator":
            continue
        if gen not in ("ModLCG", "ModXorshift", "ModLFG"):
            continue
        if gen not in stats:
            stats[gen] = []
        try:
            stats[gen].append({
                "sample": int(row["Sample"]),
                "mean": float(row["Mean"]),
                "stddev": float(row["StdDev"]),
                "cv": float(row["CV%"]),
                "chi2": float(row["Chi2"]),
                "pval": float(row["pValue"]),
                "uniform": row["Uniform"] == "1",
            })
        except (ValueError, KeyError):
            pass

timing: dict[str, list] = {"sizes": [], "LCG": [], "XorShift": [], "LFG": [], "STD": []}
with open("./output/prng_timing.csv", newline="", encoding=" cp1252") as f:
    for row in csv.DictReader(f):
        try:
            timing["sizes"].append(int(row["Size"]))
            timing["LCG"].append(float(row["LCG_ms"]))
            timing["XorShift"].append(float(row["XorShift_ms"]))
            timing["LFG"].append(float(row["LFG_ms"]))
            timing["STD"].append(float(row["STD_ms"]))
        except (ValueError, KeyError):
            pass

samples_x = list(range(1, 21))

fig, ax = plt.subplots(figsize=(11, 5))
for gen, rows in stats.items():
    chi2_vals = [r["chi2"] for r in rows]
    ax.plot(samples_x, chi2_vals, marker="o", markersize=4,
            color=COLORS[gen], label=gen, linewidth=1.8)

ax.axhline(66.34, color="red", linestyle="--", linewidth=1.2,
           label="xi^2_крит (α=0.05, df=49) ≈ 66.34")
ax.set_title("Статистика xi^2 по выборкам (50 корзин, n=1000)")
ax.set_xlabel("Номер выборки")
ax.set_ylabel("xi^2 статистика")
ax.set_xticks(samples_x)
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/01_chi2_per_sample.png", dpi=150)
plt.close(fig)
print("Сохранён 01_chi2_per_sample.png")

fig, ax = plt.subplots(figsize=(11, 5))
for gen, rows in stats.items():
    pvals = [r["pval"] for r in rows]
    ax.plot(samples_x, pvals, marker="s", markersize=4,
            color=COLORS[gen], label=gen, linewidth=1.8)

ax.axhline(0.05, color="red", linestyle="--", linewidth=1.2,
           label="alpha = 0.05")
ax.set_title("p-value критерия xi^2 по выборкам")
ax.set_xlabel("Номер выборки")
ax.set_ylabel("p-value")
ax.set_xticks(samples_x)
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/02_pvalue_per_sample.png", dpi=150)
plt.close(fig)
print("Сохранён 02_pvalue_per_sample.png")

fig, ax = plt.subplots(figsize=(11, 5))
for gen, rows in stats.items():
    means = [r["mean"] for r in rows]
    ax.plot(samples_x, means, marker="o", markersize=4,
            color=COLORS[gen], label=gen, linewidth=1.8)

ax.axhline(3000, color="black", linestyle=":", linewidth=1.2,
           label="Теоретическое среднее (3000)")
ax.set_title("Выборочное среднее по выборкам (диапазон [0, 6000))")
ax.set_xlabel("Номер выборки")
ax.set_ylabel("Среднее")
ax.set_xticks(samples_x)
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/03_mean_per_sample.png", dpi=150)
plt.close(fig)
print("Сохранён 03_mean_per_sample.png")

fig, ax = plt.subplots(figsize=(11, 5))
for gen, rows in stats.items():
    cvs = [r["cv"] for r in rows]
    ax.plot(samples_x, cvs, marker="^", markersize=4,
            color=COLORS[gen], label=gen, linewidth=1.8)

ax.axhline(57.74, color="black", linestyle=":", linewidth=1.2,
           label="Теоретический CV (57.74%)")
ax.set_title("Коэффициент вариации CV% по выборкам")
ax.set_xlabel("Номер выборки")
ax.set_ylabel("CV%")
ax.set_xticks(samples_x)
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/04_cv_per_sample.png", dpi=150)
plt.close(fig)
print("Сохранён 04_cv_per_sample.png")

fig, axes = plt.subplots(1, 2, figsize=(13, 5))
gens = list(stats.keys())
x_pos = np.arange(len(gens))

means_avg  = [np.mean([r["mean"] for r in stats[g]]) for g in gens]
means_std  = [np.std ([r["mean"] for r in stats[g]]) for g in gens]
stddev_avg = [np.mean([r["stddev"] for r in stats[g]]) for g in gens]
stddev_std = [np.std ([r["stddev"] for r in stats[g]]) for g in gens]

bar_colors = [COLORS[g] for g in gens]

axes[0].bar(x_pos, means_avg, yerr=means_std, capsize=6,
            color=bar_colors, alpha=0.8, edgecolor="black", linewidth=0.8)
axes[0].axhline(3000, color="red", linestyle="--", linewidth=1.2, label="Теор. среднее")
axes[0].set_title("Среднее (среднее +- отклонение по 20 выборкам)")
axes[0].set_xticks(x_pos); axes[0].set_xticklabels(gens)
axes[0].set_ylabel("Среднее"); axes[0].legend()

axes[1].bar(x_pos, stddev_avg, yerr=stddev_std, capsize=6,
            color=bar_colors, alpha=0.8, edgecolor="black", linewidth=0.8)
axes[1].axhline(1732.05, color="red", linestyle="--", linewidth=1.2, label="Теор. СКО")
axes[1].set_title("СКО (среднее +- отклонение по 20 выборкам)")
axes[1].set_xticks(x_pos); axes[1].set_xticklabels(gens)
axes[1].set_ylabel("СКО"); axes[1].legend()

fig.tight_layout()
fig.savefig(f"{OUT_DIR}/05_mean_stddev_bars.png", dpi=150)
plt.close(fig)
print("Сохранён 05_mean_stddev_bars.png")

fig, ax = plt.subplots(figsize=(7, 5))
passed_counts = [sum(r["uniform"] for r in stats[g]) for g in gens]
bars = ax.bar(gens, passed_counts, color=bar_colors, alpha=0.85,
              edgecolor="black", linewidth=0.8)
ax.axhline(20, color="gray", linestyle=":", linewidth=1.2, label="Всего выборок")
ax.axhline(19, color="green", linestyle="--", linewidth=1.2, label="Порог 95% (19/20)")
for bar, val in zip(bars, passed_counts):
    ax.text(bar.get_x() + bar.get_width() / 2, val + 0.2,
            f"{val}/20", ha="center", va="bottom", fontweight="bold")
ax.set_title("Число выборок, прошедших xi^2 тест (α = 0.05)")
ax.set_ylabel("Количество прошедших")
ax.set_ylim(0, 22)
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/06_chi2_passed_count.png", dpi=150)
plt.close(fig)
print("Сохранён 06_chi2_passed_count.png")

sizes = timing["sizes"]
fig, ax = plt.subplots(figsize=(11, 5))
ax.plot(sizes, timing["LCG"], color=COLORS["ModLCG"], marker="o",
        markersize=4, label="ModLCG", linewidth=1.8)
ax.plot(sizes, timing["XorShift"], color=COLORS["ModXorshift"], marker="s",
        markersize=4, label="ModXorshift", linewidth=1.8)
ax.plot(sizes, timing["LFG"], color=COLORS["ModLFG"], marker="^",
        markersize=4, label="ModLFG", linewidth=1.8)
ax.plot(sizes, timing["STD"], color=COLORS["std::mt19937"], marker="D",
        markersize=4, label="std::mt19937", linewidth=1.8, linestyle="--")
ax.set_title("Время генерации (линейный масштаб)")
ax.set_xlabel("Количество элементов")
ax.set_ylabel("Время (мс)")
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/07_timing_linear.png", dpi=150)
plt.close(fig)
print("Сохранён 07_timing_linear.png")

fig, ax = plt.subplots(figsize=(11, 5))
ax.loglog(sizes, timing["LCG"], color=COLORS["ModLCG"], marker="o",
          markersize=4, label="ModLCG", linewidth=1.8)
ax.loglog(sizes, timing["XorShift"], color=COLORS["ModXorshift"], marker="s",
          markersize=4, label="ModXorshift", linewidth=1.8)
ax.loglog(sizes, timing["LFG"], color=COLORS["ModLFG"], marker="^",
          markersize=4, label="ModLFG", linewidth=1.8)
ax.loglog(sizes, timing["STD"], color=COLORS["std::mt19937"], marker="D",
          markersize=4, label="std::mt19937", linewidth=1.8, linestyle="--")
ax.set_title("Время генерации (логарифмический масштаб)")
ax.set_xlabel("Количество элементов")
ax.set_ylabel("Время (мс)")
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/08_timing_log.png", dpi=150)
plt.close(fig)
print("Сохранён 08_timing_log.png")

nist_tests = ["Frequency\n(Monobit)", "Runs", "Serial", "Poker", "Gap", "Longest\nRuns"]
nist_pvals = {
    "ModLCG": [0.0131, 0.5694, 0.7403, 0.6484, 0.3940, 0.0000],
    "ModXorshift": [0.6031, 0.6209, 0.3145, 0.7695, 0.2627, 0.0000],
    "ModLFG": [0.5723, 0.5644, 0.2246, 0.3546, 0.0828, 0.0000],
}
x = np.arange(len(nist_tests))
width = 0.25
fig, ax = plt.subplots(figsize=(13, 5))
for i, (gen, pvals) in enumerate(nist_pvals.items()):
    ax.bar(x + (i - 1) * width, pvals, width,
           color=COLORS[gen], alpha=0.85, edgecolor="black",
           linewidth=0.7, label=gen)
ax.axhline(0.01, color="red", linestyle="--", linewidth=1.3, label="α = 0.01")
ax.set_title("p-value NIST тестов по генераторам")
ax.set_xlabel("Тест")
ax.set_ylabel("p-value")
ax.set_xticks(x); ax.set_xticklabels(nist_tests)
ax.legend()
fig.tight_layout()
fig.savefig(f"{OUT_DIR}/09_nist_pvalues.png", dpi=150)
plt.close(fig)
print("Сохранён 09_nist_pvalues.png")

print(f"\nВсе графики сохранены в папку '{OUT_DIR}/'")