"""Recompute E30 from the saved stream timestamps with Python 3."""
import gzip
import json
from pathlib import Path

with gzip.open(Path(__file__).with_name("abba.json.gz"), "rt") as src:
    runs = json.load(src)

for role in ("reader", "decoder"):
    assert len({run[role]["sha256"] for run in runs.values()}) == 1

print("arm tokens tok/s max_gap_ms ttft_s prompt_s")
for arm in ("A1", "B1", "B2", "A2"):
    r, d = runs[arm]["reader"], runs[arm]["decoder"]
    assert r["prompt"] == 131059 and d["prompt"] == 324
    assert r["cached"] == d["cached"] == 0
    assert len(r["token_us"]) == r["tokens"] == 16
    assert len(d["token_us"]) == d["tokens"] == 32768
    start, end = r["start_us"], r["token_us"][0]
    visible = d["visible_us"]
    assert visible[0] < start < end < visible[-1]
    count = sum(start <= t < end for t in d["token_us"])
    gap = max(b - a for a, b in zip(visible, visible[1:])
              if a < end and b > start)
    seconds = (end - start) / 1e6
    print(arm, count, f"{count / seconds:.3f}", f"{gap / 1000:.3f}",
          f"{seconds:.3f}", f"{r['prompt_ms'] / 1000:.3f}")
