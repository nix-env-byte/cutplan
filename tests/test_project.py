import json
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = Path(sys.argv.pop(1)).resolve() if len(sys.argv) > 1 else ROOT / "build"


def run(name, *args, stdin="", success=True):
    p = subprocess.run(
        [BIN / name, *map(str, args)],
        check=False,
        input=stdin,
        capture_output=True,
        text=True,
        timeout=15,
    )
    if (success and p.returncode != 0) or (not success and p.returncode != 1):
        raise AssertionError(f"{name} status {p.returncode}: {p.stderr}")
    return p


class CutPlanTests(unittest.TestCase):
    def test_kerf_and_capacity(self):
        raw = (ROOT / "order.txt").read_text()
        out = json.loads(run("cutplan", stdin=raw).stdout)
        self.assertEqual(out["board_count"], 5)
        self.assertTrue(out["minimum_proven"])
        self.assertEqual(
            sorted(c["mm"] for b in out["boards"] for c in b["cuts"]),
            sorted([1320] * 2 + [1040] * 4 + [565] * 4 + [350] * 4),
        )
        for board in out["boards"]:
            cuts = board["cuts"]
            self.assertEqual(
                sum(c["mm"] for c in cuts)
                + 3 * (len(cuts) - 1)
                + board["remaining_mm"],
                2400,
            )

    def test_search_improves_greedy(self):
        # Greedy packs 6+3 then 5+2+2, leaving a 2. Optimum: 6+2+2 and 5+3+2.
        result = json.loads(
            run("cutplan", stdin="10 0\nA 6 1\nB 5 1\nC 3 1\nD 2 3\n").stdout
        )
        self.assertEqual(result["board_count"], 2)
        self.assertTrue(result["minimum_proven"])
        run("cutplan", stdin="10 1\nshelf 12 3\n", success=False)


if __name__ == "__main__":
    unittest.main(verbosity=2)
