#!/usr/bin/env python3
"""Run ten experiments for each of the ten mutation probabilities."""

import argparse
import csv
import random
import subprocess
import sys
from tempfile import TemporaryDirectory
from pathlib import Path

from plot_results import plot

FIELDS = ("series", "run", "seed", "pmut", "cpu_time_ms", "best_alive", "status")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--binary", type=Path, default=Path("build/genetic_algorithm_life"))
    parser.add_argument("--output-dir", type=Path, default=Path("results"))
    parser.add_argument("--base-seed", type=int, default=20261219)
    args = parser.parse_args()

    binary = args.binary.resolve()
    if not binary.is_file():
        parser.error(f"binary does not exist: {binary}")
    args.output_dir.mkdir(parents=True, exist_ok=True)
    output_dir = args.output_dir.resolve()
    csv_path = output_dir / "runs.csv"

    generator = random.Random(args.base_seed)
    seeds = generator.sample(range(2**32), 100)
    expected_seeds = {(series, run): seeds[series * 10 + run - 1]
                      for series in range(10) for run in range(1, 11)}
    existing = {}
    has_header = csv_path.exists() and csv_path.stat().st_size > 0
    if has_header:
        with csv_path.open(newline="", encoding="utf-8") as source:
            reader = csv.DictReader(source)
            if tuple(reader.fieldnames or ()) != FIELDS:
                raise ValueError("existing CSV has an unexpected header")
            for row in reader:
                key = (int(row["series"]), int(row["run"]))
                if key not in expected_seeds or key in existing or int(row["seed"]) != expected_seeds[key]:
                    raise ValueError("existing CSV has duplicate or unexpected series/run/seed")
                existing[key] = row

    with csv_path.open("a", newline="", encoding="utf-8") as target:
        writer = csv.DictWriter(target, fieldnames=FIELDS)
        if not has_header:
            writer.writeheader()
            target.flush()
        for series in range(10):
            for run in range(1, 11):
                key = (series, run)
                prefix = f"series_{series}_run_{run}_sol"
                fields = [output_dir / f"{prefix}.txt", output_dir / f"{prefix}_after100.txt"]
                previous = existing.get(key)
                if previous and (previous["status"] == "no_feasible_solution" or
                                 all(path.is_file() for path in fields)):
                    continue
                seed = expected_seeds[key]
                command = [str(binary), "--series", str(series), "--run", str(run), "--seed", str(seed)]
                with TemporaryDirectory(dir=output_dir) as directory:
                    work = Path(directory)
                    result = subprocess.run(command, cwd=work, capture_output=True, text=True)
                    if result.returncode != 0:
                        raise RuntimeError(f"run {series}/{run} failed: {result.stderr.strip()}")
                    lines = result.stdout.splitlines()
                    if len(lines) != 1:
                        raise ValueError(f"run {series}/{run} returned {len(lines)} CSV lines")
                    values = next(csv.reader(lines))
                    if len(values) != len(FIELDS):
                        raise ValueError(f"run {series}/{run} returned an invalid CSV row")
                    row = dict(zip(FIELDS, values))
                    if (int(row["series"]), int(row["run"]), int(row["seed"])) != (series, run, seed):
                        raise ValueError(f"run {series}/{run} returned wrong identifiers")
                    if abs(float(row["pmut"]) - 0.0004 * 1.5 ** series) > 1e-12:
                        raise ValueError(f"run {series}/{run} returned wrong mutation probability")
                    if row["status"] not in ("ok", "no_feasible_solution"):
                        raise ValueError(f"run {series}/{run} returned wrong status")
                    if row["status"] == "ok":
                        if not row["best_alive"] or int(row["best_alive"]) < 1:
                            raise ValueError(f"run {series}/{run} returned wrong best result")
                        if not all((work / path.name).is_file() for path in fields):
                            raise ValueError(f"run {series}/{run} did not save both fields")
                    elif row["best_alive"]:
                        raise ValueError(f"run {series}/{run} has a result despite no feasible solution")
                    if previous and any(row[k] != previous[k] for k in ("status", "best_alive")):
                        raise ValueError(f"run {series}/{run} does not reproduce the recorded result")
                    if row["status"] == "ok":
                        for path in fields:
                            (work / path.name).replace(path)
                if previous:
                    continue  # Keep the original CPU measurement.
                writer.writerow(row)
                target.flush()
                print(f"completed series {series}, run {run}: {row['status']}, best={row['best_alive']}", flush=True)

    plot(csv_path, output_dir)
    print(f"Wrote {csv_path} and three SVG plots", flush=True)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, RuntimeError) as error:
        print(error, file=sys.stderr)
        sys.exit(1)
