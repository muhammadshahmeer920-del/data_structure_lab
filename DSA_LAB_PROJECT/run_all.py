"""
run_all.py - End-to-End Fraud Detection Pipeline Runner (Phase 6)

Executes the full workflow in strict order using subprocess:
    1. (If needed) Compile C++17 detector -> cpp/fraud_detector.exe
    2. python/preprocess.py (chunked cleaning & sampling of data/paysim.csv)
    3. cpp/fraud_detector.exe (Graph, Union-Find, DFS cycles, Max-Heap, Risk Score)
    4. python/evaluate.py (Precision, Recall, F1 vs. Amount Baseline)
    5. python/visualize.py (Cluster, Cycle, and Top-K Risk charts)
"""

import argparse
import os
import subprocess
import sys
import time


def run_step(name: str, cmd: list) -> None:
    """Run a subprocess command cleanly, streaming output and raising on failure."""
    print(f"\n--- [{name}] ---")
    print("Command:", " ".join(cmd))
    t0 = time.time()
    subprocess.run(cmd, check=True)
    print(f"[{name}] finished in {time.time() - t0:.2f}s")


def main():
    parser = argparse.ArgumentParser(
        description="Run the complete Graph-Based Fraud Detection pipeline."
    )
    parser.add_argument("--input", default="data/paysim.csv", help="Raw PaySim CSV path")
    parser.add_argument("--cleaned", default="data/cleaned.csv", help="Cleaned CSV path")
    parser.add_argument("--output-dir", default="output", help="Output directory")
    parser.add_argument("--sample-size", type=int, default=200000, help="Non-fraud sample size")
    parser.add_argument("--topk", type=int, default=25, help="Top-K accounts for Max-Heap")
    parser.add_argument("--block", type=float, default=65.0, help="Block risk threshold")
    parser.add_argument("--review", type=float, default=40.0, help="Manual review threshold")
    parser.add_argument(
        "--skip-preprocess",
        action="store_true",
        help="Skip preprocess.py and reuse existing data/cleaned.csv",
    )
    args = parser.parse_args()

    exe_name = "fraud_detector.exe" if os.name == "nt" else "fraud_detector"
    cpp_exe = os.path.join("cpp", exe_name)
    cpp_src = os.path.join("cpp", "main.cpp")

    os.makedirs(args.output_dir, exist_ok=True)
    t_total = time.time()

    try:
        # 1. Compile C++ binary if not present
        if not os.path.exists(cpp_exe):
            run_step(
                "0. Compile C++17 Detector",
                ["g++", "-O2", "-std=c++17", cpp_src, "-o", cpp_exe],
            )

        # 2. Preprocess PaySim dataset in chunks
        if not args.skip_preprocess:
            run_step(
                "1. Python Preprocessing",
                [
                    sys.executable,
                    os.path.join("python", "preprocess.py"),
                    "--input",
                    args.input,
                    "--output",
                    args.cleaned,
                    "--sample-size",
                    str(args.sample_size),
                ],
            )
        else:
            print(f"\n--- [1. Python Preprocessing] Skipped (using {args.cleaned}) ---")

        # 3. Run C++ Graph + Union-Find + DFS + Max-Heap detector
        run_step(
            "2. C++17 Graph Fraud Detector",
            [
                cpp_exe,
                args.cleaned,
                args.output_dir,
                "--topk",
                str(args.topk),
                "--block",
                str(args.block),
                "--review",
                str(args.review),
            ],
        )

        # 4. Evaluate predictions against is_fraud & baseline
        run_step(
            "3. Python Evaluation",
            [
                sys.executable,
                os.path.join("python", "evaluate.py"),
                "--cleaned",
                args.cleaned,
                "--results",
                os.path.join(args.output_dir, "results.csv"),
                "--output-dir",
                args.output_dir,
            ],
        )

        # 5. Generate visualizations
        run_step(
            "4. Python Visualization",
            [
                sys.executable,
                os.path.join("python", "visualize.py"),
                "--cleaned",
                args.cleaned,
                "--output-dir",
                args.output_dir,
                "--topk",
                str(args.topk),
            ],
        )

    except subprocess.CalledProcessError as exc:
        print(f"\nPipeline failed at command: {exc.cmd} (exit code {exc.returncode})", file=sys.stderr)
        sys.exit(exc.returncode)

    print(f"\n=== Full Pipeline Completed in {time.time() - t_total:.2f}s ===")
    print(f"Files in {args.output_dir}/:")
    for fname in sorted(os.listdir(args.output_dir)):
        fpath = os.path.join(args.output_dir, fname)
        size_kb = os.path.getsize(fpath) / 1024.0
        print(f"  - {fname} ({size_kb:,.1f} KB)")


if __name__ == "__main__":
    main()
