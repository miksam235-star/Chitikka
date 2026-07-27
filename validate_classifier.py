"""Validate face-shape classifier against face_dataset.csv (same metrics as the app)."""

import csv
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DATASET = ROOT / "face_dataset.csv"


def load_profiles(rows):
    profiles = defaultdict(lambda: {"fr": [], "jr": [], "ca": []})
    for row in rows:
        shape = row["Shape"]
        profiles[shape]["fr"].append(float(row["FaceRatio"]))
        profiles[shape]["jr"].append(float(row["JawRatio"]))
        profiles[shape]["ca"].append(float(row["ChinAngle"]))

    ref = {}
    for shape, data in profiles.items():
        ref[shape] = (
            sum(data["fr"]) / len(data["fr"]),
            sum(data["jr"]) / len(data["jr"]),
            sum(data["ca"]) / len(data["ca"]),
        )
    return ref


def score_row(row, profile):
    fr, jr, ca = float(row["FaceRatio"]), float(row["JawRatio"]), float(row["ChinAngle"])
    pfr, pjr, pca = profile
    return abs(fr - pfr) + abs(jr - pjr) + abs(ca - pca) / 100.0


def main():
    if not DATASET.exists():
        raise SystemExit(f"Missing dataset: {DATASET}")

    rows = list(csv.DictReader(DATASET.open(newline="")))
    ref = load_profiles(rows)

    correct = 0
    for row in rows:
        actual = row["Shape"]
        best = min(ref.keys(), key=lambda s: score_row(row, ref[s]))
        if best == actual:
            correct += 1

    pct = round(100 * correct / len(rows), 1)
    print(f"3-metric centroid accuracy on training CSV: {correct}/{len(rows)} = {pct}%")
    print("\nReference profiles (FaceRatio, JawRatio, ChinAngle):")
    for shape, profile in sorted(ref.items()):
        print(f'  {shape:8s}  fr={profile[0]:.10f}  jr={profile[1]:.10f}  ca={profile[2]:.10f}')


if __name__ == "__main__":
    main()
