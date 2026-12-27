import json
import os

from mod.mod_md5 import file_md5


MOD_DIR = os.path.dirname(os.path.abspath(__file__))
SCRIPTS_DIR = os.path.dirname(MOD_DIR)
EXAMPLES_JSON = os.path.join(SCRIPTS_DIR, "examples.json")


def load_examples():
    with open(EXAMPLES_JSON, "r", encoding="utf-8") as f:
        return json.load(f)


def get_example(name, examples=None):
    if examples is None:
        examples = load_examples()
    for example in examples:
        if example["name"] == name:
            return example
    raise KeyError(f"example not found in {EXAMPLES_JSON}: {name}")


def example_base_name(example_name):
    stem, _ = os.path.splitext(example_name)
    return stem[:-1] if stem.endswith("b") else stem


def result_names(example_name, blocksize):
    stem, ext = os.path.splitext(example_name)
    base = example_base_name(example_name)
    result_dir_name = f"{base}_{blocksize}"
    transformed_name = f"{stem}d{ext}"
    return result_dir_name, transformed_name


def example_count(example) -> int:
    size = int(example["size"])
    blocksize = int(example["block_size"])
    return (size + blocksize - 1) // blocksize


def validate_file(path, example) -> list[str]:
    if not os.path.isfile(path):
        return [f"Missing file: {path}"]

    errors = []
    actual_size = os.path.getsize(path)
    expected_size = int(example["size"])
    if actual_size != expected_size:
        errors.append(
            f"Size mismatch for {path}: expected {expected_size}, got {actual_size}"
        )

    actual_md5 = file_md5(path)
    expected_md5 = example["md5"]
    if actual_md5 != expected_md5:
        errors.append(
            f"MD5 mismatch for {path}: expected {expected_md5}, got {actual_md5}"
        )

    return errors
