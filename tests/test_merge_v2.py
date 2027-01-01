"""Тесты merge для формата RDROP v2 (-fmtver 2).

Результаты пишутся в results_v2/. Аналог tests/test_merge.py, но для v2.
Проверяется полный круг split v2 -> merge v2 со сверкой MD5.
"""
import os
import unittest

from helper import (  # noqa: E402
    RESULTS_V2_DIR,
    build_merge_args_v2,
    ensure_results_v2_dir,
    example_count,
    example_src_path,
    file_md5,
    load_examples_v1,
    rdrop_tbl_path_v2,
    run_merge_v2,
    run_split_v2,
    validate_v2_header,
)


class TestMergeV2(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        ensure_results_v2_dir()

    def test_merge_all_v2(self):
        """Для каждого примера: split v2 -> merge v2, сверка MD5 восстановленного файла."""
        examples = load_examples_v1()
        self.assertGreater(len(examples), 0, "no examples found in scripts/examples.json")

        failed = []
        for example in examples:
            example_name = example["name"]
            blocksize = str(example["block_size"])
            src = example_src_path(example_name)

            result_dir_name = f"{example_name}_{blocksize}"
            result_dir = os.path.join(RESULTS_V2_DIR, result_dir_name)
            os.makedirs(result_dir, exist_ok=True)

            trf = os.path.join(result_dir, example_name + ".out.bin")
            tbl = rdrop_tbl_path_v2(trf)
            restored = os.path.join(result_dir, example_name + ".restored.bin")

            count = str(example_count(example))

            # 1) split v2
            split_result = run_split_v2(src, tbl, trf, blocksize, count=count)
            split_output = split_result.stdout + split_result.stderr
            self.assertEqual(split_result.returncode, 0,
                             f"split failed for {example_name}\n{split_output}")
            self.assertTrue(os.path.isfile(tbl), f"missing table: {tbl}")

            # 2) проверка заголовка таблицы v2
            laycount_exp, bsize_exp = validate_v2_header(tbl)
            self.assertEqual(1 << bsize_exp, int(blocksize),
                             f"bsize_exp mismatch for {example_name}")

            # 3) merge v2
            merge_result = run_merge_v2(trf, tbl, restored, blocksize, count=count)
            merge_output = merge_result.stdout + merge_result.stderr
            self.assertEqual(merge_result.returncode, 0,
                             f"merge failed for {example_name}\n{merge_output}")
            self.assertTrue(os.path.isfile(restored), f"missing restored: {restored}")

            # 4) сверка MD5
            self.assertEqual(file_md5(restored), file_md5(src),
                             f"MD5 mismatch for {example_name}")

            print(f"OK v2 merge roundtrip: {example_name} "
                  f"(bsize=2^{bsize_exp}, layers=2^{laycount_exp})")

        print(f"\nProcessed: {len(examples)}, failed: {len(failed)}")


if __name__ == "__main__":
    unittest.main()
