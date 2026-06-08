"""
plot_results.py
Строит графики по результатам бенчмарка.
Требует: matplotlib, pandas
"""

import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker
import os

RESULTS_FILE = "results/benchmark.csv"
OUT_DIR = "results/"

os.makedirs(OUT_DIR, exist_ok=True)

df = pd.read_csv(RESULTS_FILE)

SEARCH_COLS = {
    "linear_ms":   "Линейный поиск",
    "bst_ms":      "BST",
    "rbtree_ms":   "RB-дерево",
    "hash_ms":     "Хэш-таблица",
    "multimap_ms": "std::multimap",
}

COLORS = ["#e74c3c", "#3498db", "#2ecc71", "#f39c12", "#9b59b6"]


fig, ax = plt.subplots(figsize=(11, 6))
for col, label, color in zip(SEARCH_COLS.keys(), SEARCH_COLS.values(), COLORS):
    ax.plot(df["size"], df[col], marker="o", label=label, color=color, linewidth=2)

ax.set_xlabel("Размер массива (N)", fontsize=13)
ax.set_ylabel("Среднее время поиска (мс)", fontsize=13)
ax.set_title("Сравнение времени поиска по методам", fontsize=15)
ax.legend(fontsize=11)
ax.xaxis.set_major_formatter(ticker.FuncFormatter(lambda x, _: f"{int(x):,}"))
ax.grid(True, linestyle="--", alpha=0.5)
plt.tight_layout()
plt.savefig(OUT_DIR + "search_time_all.png", dpi=150)
plt.close()
print("Сохранён: search_time_all.png")


fast_cols = {k: v for k, v in SEARCH_COLS.items() if k != "linear_ms"}
fig, ax = plt.subplots(figsize=(11, 6))
for col, label, color in zip(fast_cols.keys(), fast_cols.values(), COLORS[1:]):
    ax.plot(df["size"], df[col], marker="o", label=label, color=color, linewidth=2)

ax.set_xlabel("Размер массива (N)", fontsize=13)
ax.set_ylabel("Среднее время поиска (мс)", fontsize=13)
ax.set_title("Время поиска: быстрые методы (без линейного)", fontsize=15)
ax.legend(fontsize=11)
ax.xaxis.set_major_formatter(ticker.FuncFormatter(lambda x, _: f"{int(x):,}"))
ax.grid(True, linestyle="--", alpha=0.5)
plt.tight_layout()
plt.savefig(OUT_DIR + "search_time_fast.png", dpi=150)
plt.close()
print("Сохранён: search_time_fast.png")


fig, ax = plt.subplots(figsize=(9, 5))
ax.bar(df["size"].astype(str), df["collisions"], color="#f39c12", edgecolor="black", width=0.6)
ax.set_xlabel("Размер массива (N)", fontsize=13)
ax.set_ylabel("Число коллизий", fontsize=13)
ax.set_title("Коллизии хэш-таблицы в зависимости от размера массива", fontsize=14)
ax.grid(True, axis="y", linestyle="--", alpha=0.5)
plt.xticks(rotation=30)
plt.tight_layout()
plt.savefig(OUT_DIR + "hash_collisions.png", dpi=150)
plt.close()
print("Сохранён: hash_collisions.png")

print("\nВсе графики сохранены в папку results/")
