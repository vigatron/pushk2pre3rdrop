import os

from mod.mod_examples import load_examples

MOD_DIR = os.path.dirname(os.path.abspath(__file__))
LOCAL_DIR = os.path.dirname(MOD_DIR)
ROOT_DIR = os.path.dirname(LOCAL_DIR)
BUILD_DIR = os.path.join(ROOT_DIR, "build")
EXMPLS_DIR = os.path.join(ROOT_DIR, "examples")
RESULTS_DIR = os.path.join(ROOT_DIR, "results")
DOCS_DIR = os.path.join(ROOT_DIR, "docs")

SRC_FILES = [example["name"] for example in load_examples()]
EXAMPLES_FILES = [f"{EXMPLS_DIR}/{fname}" for fname in SRC_FILES]
