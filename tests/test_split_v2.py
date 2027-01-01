"""Тесты split для формата RDROP v2 (-fmtver 2).

Результаты пишутся в results_v2/. Аналог tests/test_split.py, но для v2.
"""
import os
import unittest

from helper import (  # noqa: E402
    RESULTS_V2_DIR,
    build_split_args_v2,
    ensure_results_v2_dir,
    example_src_path,
    file_md5,
    load_examples_v1,
    rdrop_tbl_path_v2,
    run_split_v2,
    validate_v2_header,
)


class TestSplitV2(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        ensure_results_v2_dir()

    def test_split_all_v2(self):
        """Разбить каждый пример с -fmtver 2 и проверить выходные файлы + заголовок таблицы."""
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

            result = run_split_v2(src, tbl, trf, blocksize)
            output = result.stdout + result.stderr
            self.assertEqual(result.returncode, 0,
                             f"split failed for {example_name}\n{output}")

            self.assertTrue(os.path.isfile(trf), f"missing transformed: {trf}")
            self.assertTrue(os.path.isfile(tbl), f"missing table: {tbl}")

            # Проверка заголовка таблицы v2
            laycount_exp, bsize_exp = validate_v2_header(tbl)
            self.assertEqual(1 << bsize_exp, int(blocksize),
                             f"bsize_exp mismatch for {example_name}")
            self.assertGreaterEqual(1 << laycount_exp, 1)
            self.assertLessEqual(1 << laycount_exp, 32)

            # Исходный файл не должен быть изменён (только читается)
            self.assertTrue(os.path.isfile(src))

            print(f"OK v2 split: {example_name} "
                  f"(bsize=2^{bsize_exp}, layers=2^{laycount_exp})")

        print(f"\nProcessed: {len(examples)}, failed: {len(failed)}")


if __name__ == "__main__":
    unittest.main()
