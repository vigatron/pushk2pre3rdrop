import os
import subprocess
import sys
import unittest

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCRIPT = os.path.join(ROOT_DIR, "scripts", "merge", "merge_all.py")


class TestMergeAll(unittest.TestCase):

    def test_merge_all(self):
        result = subprocess.run(
            [sys.executable, SCRIPT],
            cwd=ROOT_DIR,
            capture_output=True,
            text=True,
        )
        output = result.stdout + result.stderr
        self.assertEqual(result.returncode, 0, output)
        self.assertIn("failed: 0", result.stdout)
        self.assertIn("MD5 OK", result.stdout)


if __name__ == "__main__":
    unittest.main()
