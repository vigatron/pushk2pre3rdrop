"""Тесты merge для формата RDROP v1 (-fmtver 1).

Результаты пишутся в results_v1/. Аналог тестов test_merge.py, но для v1.
Проверяется полный круг split v1 -> merge v1 со сверкой MD5.
"""
import os
import unittest

from helper import (  # noqa: E402
    RESULTS_V1_DIR,
    build_merge_args_v1,
    ensure_results_v1_dir,
    example_count,
    example_src_path,
    file_md5,
    load_examples_v1,
    rdrop_tbl_path_v1,
    run_merge_v1,
    run_split_v1,
    validate_v1_header,
)


class TestMergeV1(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        ensure_results_v1_dir()

    def test_merge_all_v1(self):
        """Для каждого примера: split v1 -> merge v1, сверка MD5 восстановленного файла."""
        examples = load_examples_v1()
        self.assertGreater(len(examples), 0, "no examples found in scripts/examples.json")

        failed = []
        for example in examples:
            example_name = example["name"]
            blocksize = str(example["block_size"])
            src = example_src_path(example_name)

            result_dir_name = f"{example_name}_{blocksize}"
            result_dir = os.path.join(RESULTS_V1_DIR, result_dir_name)
            os.makedirs(result_dir, exist_ok=True)

            trf = os.path.join(result_dir, example_name + ".out.bin")
            tbl = rdrop_tbl_path_v1(trf)
            restored = os.path.join(result_dir, example_name + ".restored.bin")

            count = str(example_count(example))

            # 1) split v1
            split_result = run_split_v1(src, tbl, trf, blocksize, count=count)
            split_output = split_result.stdout + split_result.stderr
            self.assertEqual(split_result.returncode, 0,
                             f"split failed for {example_name}\n{split_output}")
            self.assertTrue(os.path.isfile(tbl), f"missing table: {tbl}")

            # 2) проверка заголовка таблицы v1 (1 байт laycount)
            laycount = validate_v1_header(tbl)
            self.assertGreaterEqual(laycount, 1)
            self.assertLessEqual(laycount, 32)

            # 3) merge v1
            merge_result = run_merge_v1(trf, tbl, restored, blocksize, count=count)
            merge_output = merge_result.stdout + merge_result.stderr
            self.assertEqual(merge_result.returncode, 0,
                             f"merge failed for {example_name}\n{merge_output}")
            self.assertTrue(os.path.isfile(restored), f"missing restored: {restored}")

            # 4) сверка MD5
            self.assertEqual(file_md5(restored), file_md5(src),
                             f"MD5 mismatch for {example_name}")

            print(f"OK v1 merge roundtrip: {example_name} "
                  f"(bsize={blocksize}, layers={laycount})")

        print(f"\nProcessed: {len(examples)}, failed: {len(failed)}")


if __name__ == "__main__":
    unittest.main()
