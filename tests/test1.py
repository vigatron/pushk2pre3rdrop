import os
import sys
import tempfile
import unittest

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCRIPTS_DIR = os.path.join(ROOT_DIR, "scripts")

if SCRIPTS_DIR not in sys.path:
    sys.path.insert(0, SCRIPTS_DIR)

from mod.mod_examples import example_count, get_example
from mod.mod_exec import (
    FLAG_COUNT,
    FLAG_INFILE,
    FLAG_LAYSMAX,
    FLAG_MERGE,
    FLAG_OUTFILE,
    FLAG_OUTLOGFOLDER,
    FLAG_RDROPTBL,
    FLAG_SPLIT,
    FLAGS_HELP,
    FLAGS_VERSION,
    build_merge_args,
    build_split_args,
    run_rdrop,
)
from mod.mod_glbdefs import EXMPLS_DIR as EXAMPLES_DIR
from mod.mod_md5 import file_md5

EXAMPLE1_FNAME = "example7b.bin"
EXAMPLE1 = get_example(EXAMPLE1_FNAME)
EXAMPLE1_SIZE = EXAMPLE1["size"]
EXAMPLE1_MD5 = EXAMPLE1["md5"]
EXAMPLE1_BLOCKSIZE = str(EXAMPLE1["block_size"])
EXAMPLE1_COUNT = str(example_count(EXAMPLE1))


class TestMyProgram(unittest.TestCase):

    def run_tool(self, *args, cwd=None):
        return run_rdrop(args, cwd=cwd, echo=False, report_failure=False)

    def test_version(self):
        for flag in FLAGS_VERSION:
            with self.subTest(flag=flag):
                result = self.run_tool(flag)
                self.assertEqual(result.returncode, 0)
                self.assertIn("AppName: pushk2pre3rdrop", result.stdout)

    def test_help(self):
        for flag in FLAGS_HELP:
            with self.subTest(flag=flag):
                result = self.run_tool(flag)
                self.assertEqual(result.returncode, 0)
                self.assertIn("USAGE", result.stdout)
                self.assertIn(FLAG_SPLIT, result.stdout)
                self.assertIn(FLAG_LAYSMAX, result.stdout)

    def test_no_args(self):
        result = self.run_tool()
        self.assertEqual(result.returncode, 0)
        self.assertIn("USAGE", result.stdout)

    def test_full(self):
        file_name = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        real_filesize = os.path.getsize(file_name)
        real_md5 = file_md5(file_name)
        self.assertEqual(real_filesize, EXAMPLE1_SIZE)
        self.assertEqual(real_md5, EXAMPLE1_MD5)

    def test_old_positional_syntax_rejected(self):
        file_name = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        result = self.run_tool(
            "s", file_name, "tbl.bin", "out.bin", "0", EXAMPLE1_COUNT, EXAMPLE1_BLOCKSIZE
        )
        self.assertNotEqual(result.returncode, 0)

    def test_cli_errors(self):
        src = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        with tempfile.TemporaryDirectory() as tmpdir:
            tbl = os.path.join(tmpdir, "tbl.bin")
            out = os.path.join(tmpdir, "out.bin")
            base = build_split_args(
                src, tbl, out, EXAMPLE1_BLOCKSIZE, count=EXAMPLE1_COUNT
            )
            missing_blocksize = [
                FLAG_SPLIT,
                FLAG_INFILE, src,
                FLAG_RDROPTBL, tbl,
                FLAG_OUTFILE, out,
                FLAG_COUNT, EXAMPLE1_COUNT,
            ]
            cases = {
                "unknown option": ["-bogus"],
                "both commands": [FLAG_SPLIT, FLAG_MERGE],
                "missing blocksize": missing_blocksize,
                "count too big": build_split_args(
                    src, tbl, out, EXAMPLE1_BLOCKSIZE,
                    count=str(int(EXAMPLE1_COUNT) + 1),
                ),
                "count negative": build_split_args(
                    src, tbl, out, EXAMPLE1_BLOCKSIZE, count=-1
                ),
                "blocksize zero": build_split_args(
                    src, tbl, out, "0", count=EXAMPLE1_COUNT
                ),
                "blocksize too big": build_split_args(
                    src, tbl, out, "16385", count=EXAMPLE1_COUNT
                ),
                "blocksize too big in merge": build_merge_args(
                    src, tbl, out, "16385", count=EXAMPLE1_COUNT
                ),
                "laysmax zero": base + [FLAG_LAYSMAX, "0"],
                "laysmax too big": base + [FLAG_LAYSMAX, "33"],
                "laysmax in merge": build_merge_args(
                    src, tbl, out, EXAMPLE1_BLOCKSIZE, count=EXAMPLE1_COUNT
                ) + [FLAG_LAYSMAX, "8"],
                "outlogfolder in merge": build_merge_args(
                    src, tbl, out, EXAMPLE1_BLOCKSIZE, count=EXAMPLE1_COUNT
                ) + [FLAG_OUTLOGFOLDER, tmpdir],
            }
            for name, args in cases.items():
                with self.subTest(name=name):
                    result = self.run_tool(*args, cwd=tmpdir)
                    self.assertNotEqual(result.returncode, 0)
            self.assertEqual(os.listdir(tmpdir), [])

    def test_split_autocount(self):
        src = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        for count_args in ([], [FLAG_COUNT, "0"]):
            with self.subTest(count_args=count_args):
                with tempfile.TemporaryDirectory() as tmpdir:
                    tbl = os.path.join(tmpdir, "tbl.bin")
                    trf = os.path.join(tmpdir, "trf.bin")
                    args = build_split_args(src, tbl, trf, EXAMPLE1_BLOCKSIZE)
                    result = self.run_tool(*args, *count_args)
                    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                    self.assertTrue(os.path.exists(tbl))
                    self.assertTrue(os.path.exists(trf))

    def test_split_outlogfolder(self):
        src = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        with tempfile.TemporaryDirectory() as tmpdir:
            logdir = os.path.join(tmpdir, "logs")
            tbl = os.path.join(tmpdir, "tbl.bin")
            trf = os.path.join(tmpdir, "trf.bin")
            args = build_split_args(
                src, tbl, trf, EXAMPLE1_BLOCKSIZE,
                count=EXAMPLE1_COUNT, laysmax=8, outlogfolder=logdir,
            )
            result = self.run_tool(*args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertTrue(os.path.exists(tbl))
            self.assertTrue(os.path.exists(trf))
            self.assertTrue(os.path.isfile(os.path.join(logdir, "trf.bin.rdrop_log.txt")))
            self.assertTrue(os.path.isfile(os.path.join(logdir, "trf.bin_tbl_0.bin")))
            self.assertFalse(os.path.exists(trf + ".rdrop_log.txt"))

    def test_split_merge_roundtrip(self):
        src = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        with tempfile.TemporaryDirectory() as tmpdir:
            tbl = os.path.join(tmpdir, "tbl.bin")
            trf = os.path.join(tmpdir, "trf.bin")
            restored = os.path.join(tmpdir, "restored.bin")

            split_args = build_split_args(
                src, tbl, trf, EXAMPLE1_BLOCKSIZE,
                count=EXAMPLE1_COUNT, laysmax=8,
            )
            result = self.run_tool(*split_args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertTrue(os.path.exists(tbl))
            self.assertTrue(os.path.exists(trf))

            merge_args = build_merge_args(
                trf, tbl, restored, EXAMPLE1_BLOCKSIZE, count=EXAMPLE1_COUNT
            )
            result = self.run_tool(*merge_args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertEqual(file_md5(restored), file_md5(src))

    def test_blocksize_max_roundtrip(self):
        src = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        with tempfile.TemporaryDirectory() as tmpdir:
            tbl = os.path.join(tmpdir, "tbl.bin")
            trf = os.path.join(tmpdir, "trf.bin")
            restored = os.path.join(tmpdir, "restored.bin")

            split_args = build_split_args(
                src, tbl, trf, "16384", count="1",
            )
            result = self.run_tool(*split_args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertTrue(os.path.exists(tbl))
            self.assertTrue(os.path.exists(trf))

            merge_args = build_merge_args(trf, tbl, restored, "16384", count="1")
            result = self.run_tool(*merge_args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertEqual(file_md5(restored), file_md5(src))

    def test_laysmax_32_roundtrip(self):
        src = os.path.join(EXAMPLES_DIR, EXAMPLE1_FNAME)
        with tempfile.TemporaryDirectory() as tmpdir:
            tbl = os.path.join(tmpdir, "tbl.bin")
            trf = os.path.join(tmpdir, "trf.bin")
            restored = os.path.join(tmpdir, "restored.bin")

            split_args = build_split_args(
                src, tbl, trf, EXAMPLE1_BLOCKSIZE,
                count=EXAMPLE1_COUNT, laysmax=32,
            )
            result = self.run_tool(*split_args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertTrue(os.path.exists(tbl))
            self.assertTrue(os.path.exists(trf))

            with open(tbl, "rb") as f:
                layers_count = f.read(1)[0]
            self.assertGreaterEqual(layers_count, 1)
            self.assertLessEqual(layers_count, 32)

            merge_args = build_merge_args(
                trf, tbl, restored, EXAMPLE1_BLOCKSIZE, count=EXAMPLE1_COUNT
            )
            result = self.run_tool(*merge_args)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertEqual(file_md5(restored), file_md5(src))


if __name__ == "__main__":
    unittest.main()
