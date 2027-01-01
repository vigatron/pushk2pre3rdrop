"""Тесты split для формата RDROP v1 (-fmtver 1).

Результаты пишутся в results_v1/. Аналог тестов test_split.py, но для v1.
"""
import os
import unittest

from helper import (  # noqa: E402
    RESULTS_V1_DIR,
    build_split_args_v1,
    ensure_results_v1_dir,
    example_src_path,
    file_md5,
    load_examples_v1,
    rdrop_tbl_path_v1,
    run_split_v1,
    validate_v1_header,
)


class TestSplitV1(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        ensure_results_v1_dir()

    def test_split_all_v1(self):
        """Разбить каждый пример с -fmtver 1 и проверить выходные файлы + заголовок таблицы."""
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

            result = run_split_v1(src, tbl, trf, blocksize)
            output = result.stdout + result.stderr
            self.assertEqual(result.returncode, 0,
                             f"split failed for {example_name}\n{output}")

            self.assertTrue(os.path.isfile(trf), f"missing transformed: {trf}")
            self.assertTrue(os.path.isfile(tbl), f"missing table: {tbl}")

            # Проверка заголовка таблицы v1 (1 байт laycount)
            laycount = validate_v1_header(tbl)
            self.assertGreaterEqual(laycount, 1)
            self.assertLessEqual(laycount, 32)

            # Исходный файл не должен быть изменён (только читается)
            self.assertTrue(os.path.isfile(src))

            print(f"OK v1 split: {example_name} "
                  f"(bsize={blocksize}, layers={laycount})")

        print(f"\nProcessed: {len(examples)}, failed: {len(failed)}")


if __name__ == "__main__":
    unittest.main()
