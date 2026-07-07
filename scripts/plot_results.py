import csv
from pathlib import Path
from collections import defaultdict
import matplotlib.pyplot as plt

REPO_ROOT = Path(__file__).resolve().parent.parent
CSV_PATH = REPO_ROOT / "build" / "results.csv"
OUT_DIR = REPO_ROOT / "results"
OUT_DIR.mkdir(exist_ok=True)

rows = []
with open(CSV_PATH) as f:
    for row in csv.DictReader(f):
        row["tol"] = float(row["tol"])
        row["iterations"] = int(row["iterations"])
        row["time"] = float(row["time"])
        row["error"] = float(row["error"])
        rows.append(row)

matrices = list(dict.fromkeys(r["matrix"] for r in rows))
solvers = list(dict.fromkeys(r["solver"] for r in rows))
colors = {"Jacobi": "#1f77b4", "Gauß-Seidel": "#ff7f0e",
          "Gradiente semplice": "#2ca02c", "Conjugate Gradient": "#d62728"}
markers = {"Jacobi": "o", "Gauß-Seidel": "s",
           "Gradiente semplice": "^", "Conjugate Gradient": "D"}
linestyles = {"Jacobi": "-", "Gauß-Seidel": "--",
              "Gradiente semplice": "-.", "Conjugate Gradient": ":"}

metrics = [
    ("iterations", "Iterazioni"),
    ("time", "Tempo (s)"),
    ("error", "Errore relativo"),
]

for metric, ylabel in metrics:
    fig, axes = plt.subplots(1, 4, figsize=(18, 4.5), sharey=True)
    fig.suptitle(f"{ylabel} vs Tolleranza", fontsize=14, fontweight="bold")

    for ax, mat in zip(axes, matrices):
        for solver in solvers:
            pts = sorted(
                [r for r in rows if r["matrix"] == mat and r["solver"] == solver],
                key=lambda r: r["tol"],
            )
            ax.plot([p["tol"] for p in pts], [p[metric] for p in pts],
                    marker=markers.get(solver, "o"), color=colors.get(solver),
                    linestyle=linestyles.get(solver, "-"),
                    label=solver, linewidth=1.8, markersize=7)

        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.invert_xaxis()
        ax.set_xlabel("Tolleranza")
        ax.set_title(mat, fontsize=12)
        ax.grid(True, which="both", ls="--", alpha=0.4)

    axes[0].set_ylabel(ylabel)
    handles, labels = axes[0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="lower center", ncol=4,
               fontsize=10, bbox_to_anchor=(0.5, -0.02))
    fig.tight_layout(rect=[0, 0.06, 1, 0.95])
    fig.savefig(OUT_DIR / f"plot_{metric}.png", dpi=200, bbox_inches="tight")

plt.show()
