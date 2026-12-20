#!/usr/bin/env python3
"""Build the three required SVG plots from completed experiment series."""

import argparse
import csv
from pathlib import Path
from xml.sax.saxutils import escape

PLOTS = (
    ("stability.svg", "Stability: worst - best", "Spread (live cells)", "spread"),
    ("quality.svg", "Quality: best run", "Best result (live cells)", "best"),
    ("cpu_time.svg", "CPU cost: slowest run", "Maximum CPU time (ms)", "cpu_time_ms"),
)


def summarize(rows):
    summaries = []
    for series in range(10):
        group = [row for row in rows if int(row["series"]) == series]
        seen = set()
        for row in group:
            run = int(row["run"])
            if not 1 <= run <= 10:
                raise ValueError(f"series {series}: run {run} is outside 1..10")
            if run in seen:
                raise ValueError(f"series {series}: duplicate run {run}")
            seen.add(run)
        successful = [row for row in group if row["status"] == "ok"]
        if len(successful) != 10:
            summaries.append({"series": series, "pmut": 0.0004 * 1.5 ** series,
                              "status": "incomplete", "successful_runs": len(successful)})
            continue
        values = [int(row["best_alive"]) for row in successful]
        summaries.append({
            "series": series,
            "pmut": 0.0004 * 1.5 ** series,
            "status": "complete",
            "successful_runs": 10,
            "best": min(values),
            "spread": max(values) - min(values),
            "cpu_time_ms": max(float(row["cpu_time_ms"]) for row in successful),
        })
    return summaries


def make_svg(data, title, ylabel, key):
    width, height = 800, 480
    left, right, top, bottom = 85, 35, 55, 75
    plot_width = width - left - right
    plot_height = height - top - bottom
    maximum = max((item[key] for item in data), default=0)
    maximum = max(maximum * 1.1, 1)

    def x(series):
        return left + series * plot_width / 9

    def y(value):
        return top + plot_height * (1 - value / maximum)

    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">',
        '<rect width="100%" height="100%" fill="white"/>',
        f'<text x="{width / 2}" y="30" text-anchor="middle" font-size="20">{escape(title)}</text>',
        f'<line x1="{left}" y1="{top}" x2="{left}" y2="{top + plot_height}" stroke="black"/>',
        f'<line x1="{left}" y1="{top + plot_height}" x2="{left + plot_width}" y2="{top + plot_height}" stroke="black"/>',
    ]
    for tick in range(5):
        value = maximum * tick / 4
        yy = y(value)
        parts.append(f'<line x1="{left}" y1="{yy:.1f}" x2="{left + plot_width}" y2="{yy:.1f}" stroke="#ddd"/>')
        parts.append(f'<text x="{left - 10}" y="{yy + 4:.1f}" text-anchor="end" font-size="12">{value:.1f}</text>')
    for series in range(10):
        parts.append(f'<text x="{x(series):.1f}" y="{top + plot_height + 22}" text-anchor="middle" font-size="12">{series}</text>')
    parts.append(f'<text x="{width / 2}" y="{height - 20}" text-anchor="middle" font-size="14">Series i</text>')
    parts.append(f'<text x="18" y="{height / 2}" text-anchor="middle" font-size="14" transform="rotate(-90 18 {height / 2})">{escape(ylabel)}</text>')
    if data:
        points = " ".join(f'{x(item["series"]):.1f},{y(item[key]):.1f}' for item in data)
        if len(data) == 10:
            parts.append(f'<polyline points="{points}" fill="none" stroke="#1764ad" stroke-width="2"/>')
        for item in data:
            xx, yy = x(item["series"]), y(item[key])
            parts.append(f'<circle cx="{xx:.1f}" cy="{yy:.1f}" r="4" fill="#1764ad"/>')
            parts.append(f'<title>i={item["series"]}, Pmut={item["pmut"]:.8f}, value={item[key]:.3f}</title>')
    parts.append('</svg>')
    return "\n".join(parts) + "\n"


def plot(csv_path, output_dir):
    with csv_path.open(newline="", encoding="utf-8") as source:
        rows = list(csv.DictReader(source))
    data = summarize(rows)
    complete = [row for row in data if row["status"] == "complete"]
    output_dir.mkdir(parents=True, exist_ok=True)
    for filename, title, ylabel, key in PLOTS:
        (output_dir / filename).write_text(make_svg(complete, title, ylabel, key), encoding="utf-8")
    with (output_dir / "summary.csv").open("w", newline="", encoding="utf-8") as target:
        writer = csv.DictWriter(target, fieldnames=("series", "pmut", "best", "spread", "cpu_time_ms", "status", "successful_runs"))
        writer.writeheader()
        writer.writerows(data)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", type=Path)
    parser.add_argument("--output-dir", type=Path, default=Path("results"))
    args = parser.parse_args()
    plot(args.csv, args.output_dir)
