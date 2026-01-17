import csv
import sys
import matplotlib.pyplot as plt

def main():
    if len(sys.argv) != 3:
        print("Usage: plot_hist.py <input.csv> <output.svg>")
        return 2

    inp = sys.argv[1]
    out = sys.argv[2]

    lefts = []
    rights = []
    counts = []

    with open(inp, newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            left = float(row["left"])
            right = float(row["right"])
            count = int(row["count"])
            lefts.append(left)
            rights.append(right)
            counts.append(count)

    plt.figure()

    if not counts:
        plt.title("Histogram (empty)")
        plt.savefig(out, format="svg")
        return 0

    widths = [r - l for l, r in zip(lefts, rights)]
    centers = [l + w / 2.0 for l, w in zip(lefts, widths)]
    labels = [f"[{l:g}, {r:g})" for l, r in zip(lefts, rights)]

    plt.bar(centers, counts, width=widths, align="center")
    plt.xticks(centers, labels, rotation=45, ha="right")
    plt.xlabel("Range")
    plt.ylabel("Count")
    plt.title("Histogram")
    plt.tight_layout()
    plt.savefig(out, format="svg")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
