# Скрипты проекта (`scripts/`)

Вспомогательные Python-скрипты для тестирования, генерации таблиц и бенчмарков.
Все скрипты определяют корень проекта относительно своего расположения
(`ROOT_DIR = parent(scripts/)`), поэтому запускать их можно из любого каталога:

```bash
python3 scripts/<script_name>.py
```

Основные каталоги: `examples/` — исходные файлы, `results/` — результаты,
`docs/` — Markdown-отчёты, `build/` — собранный бинарник `pushk2pre3rdrop`.

## Таблица файлов

| Файл | Назначение |
| --- | --- |
| `tests/test1.py` | Unit-тесты (`unittest`) CLI и основного функционала: `-v`/`--version`, `-h`/`--help`, вызов без аргументов, проверка размера/MD5 `example7b.bin` по `scripts/examples.json`, отклонение старого позиционного синтаксиса, обработка ошибок аргументов, авто-`count`, `-outlogfolder`, roundtrip split → merge, roundtrip с `-laysmax 32`. Запуск: `python3 tests/test1.py -v` |
| `tests/test_split.py` | Тест (`unittest`), запускающий `scripts/split/split_all.py` и проверяющий успешный код возврата и отсутствие ошибок (`failed: 0`). Запуск: `python3 tests/test_split.py -v` |
| `tests/test_merge.py` | Тест (`unittest`), запускающий `scripts/merge/merge_all.py` и проверяющий успешный код возврата, `failed: 0` и `MD5 OK`. Требует предварительного запуска `tests/test_split.py` (или `scripts/split/split_all.py`). Запуск: `python3 tests/test_merge.py -v` |
| `pack_src.py` | Полный конвейер бенчмарка: копирует `*.bin` из `examples/` в отдельные подпапки `results/`, выполняет `-split` и `-merge` (с проверкой восстановления), упаковывает исходные и преобразованные файлы всеми архиваторами и генерирует сводные Markdown-логи в `docs/` |
| `genstat_pack_results.py` | Упаковывает всеми архиваторами преобразованные файлы результатов `-split` (`-outfile`, `*d.*`) из `results/` и сохраняет отчёт с размерами архивов в `docs/generated/pack_results.md` |
| `genstat_pack_rdrop.py` | Упаковывает всеми архиваторами таблицы `-rdroptbl` (`*.rdrop.bin`) из `results/` и сохраняет отчёт с размерами архивов в `docs/generated/pack_rdrop.md` |
| `split/split_all.py` | Запускает split для всех примеров из `scripts/examples.json` (block size берётся из конфигурации; исходники проверяются по `size`/`md5` из метаданных): создаёт `results/<base>_<blocksize>/`, выполняет `-split` и проверяет наличие результата, таблицы `.rdrop.bin` и `.rdrop_log.txt`. При ошибке хотя бы одного файла возвращает ненулевой код |
| `merge/merge_all.py` | Запускает merge для всех результатов, подготовленных `split/split_all.py` (по `scripts/examples.json`): восстанавливает `<name>r` в ту же папку `results/`, `count` рассчитывается как `ceil(size / blocksize)`, проверяет размер и MD5 восстановленного файла по метаданным из `scripts/examples.json`. При ошибке хотя бы одного файла возвращает ненулевой код |
| `split/split_examples_example7.py` | Split `examples/example7b.bin` (blocksize 64) → `results/example7_64/example7bd.bin` + `.rdrop.bin` |
| `split/split_examples_example7_partial.py` | Частичный split `examples/example7b.bin`: `offset=1152`, `count=1`, `blocksize=64` → `results/example7_partial_64/example7bd_partial.bin` |
| `split/split_examples_example8.py` | Split `examples/example8.bin` (blocksize 2048) → `results/example8_2048/example8d.bin` |
| `split/split_examples_example9.py` | Split `examples/example9b.bin` (blocksize 64) → `results/example9_64/example9bd.bin` |
| `split/split_examples_example10.py` | Split `examples/example10b.bin` (blocksize 64) → `results/example10_64/example10bd.bin` |
| `merge/merge_results_example7.py` | Merge `results/example7_64/example7bd.bin` + `.rdrop.bin` → `example7bdr.bin` с проверкой MD5 с исходником |
| `merge/merge_results_example7_partial.py` | Merge частичного результата (`offset=1152`, `count=1`, `blocksize=64`) → `example7bd_partialr.bin` с проверкой MD5 |
| `merge/merge_results_example8.py` | Merge `results/example8_2048/example8d.bin` (`count=8`, `blocksize=2048`) → `example8dr.bin` с проверкой MD5 |
| `merge/merge_results_example9.py` | Merge `results/example9_64/example9bd.bin` (`count=256`, `blocksize=64`) → `example9bdr.bin` с проверкой MD5 |
| `merge/merge_results_example10.py` | Merge `results/example10_64/example10bd.bin` (`count=256`, `blocksize=64`) → `example10bdr.bin` с проверкой MD5 |
| `mod/mod_archs_params.py` | Генерирует `docs/generated/arch_params.md` — Markdown-таблицу «Archiver / Parameters» с параметрами максимального сжатия из `mod.mod_archs.ARCHS_MAX_PARAMS` |
| `mod/mod_archs_table.py` | Генерирует `docs/generated/arch_ver.md` — Markdown-таблицу «Archiver / Version / Info» по установленным в системе архиваторам |
| `mod/mod_archs.py` | Общий модуль: списки архиваторов и расширений, параметры сжатия, команды упаковки (`packcmds`), определение версий (`get_info_arch`, `get_arr_info`, `get_arr_filtered_version`). При прямом запуске печатает информацию об архиваторах |
| `mod/mod_cfgexamples.py` | Конфигурации split/merge (`CFGDROP_S`, `CFGDROP_M`), формируемые из `scripts/examples.json` (`size`/`block_size`/`laysmax`), и вспомогательные функции: поиск конфигурации, список `*.bin`, копирование и очистка каталога результатов |
| `mod/mod_examples.py` | Единый загрузчик метаданных `scripts/examples.json`: поиск примера, расчёт `count`, формирование имён результатов и проверка файла по `size`/`md5` |
| `mod/mod_exec.py` | Единый модуль параметров и запуска утилиты: путь к `pushk2pre3rdrop`, константы CLI-флагов, сборка аргументов (`build_split_args`, `build_merge_args`), обёртки запуска (`run_command`, `run_rdrop`, `run_split`, `run_merge`) |
| `mod/mod_fnames.py` | Формирование имён преобразованных (`*d`) и восстановленных (`*r`) файлов, подготовка подпапок в `results/`, поиск файлов результатов и таблиц `*.rdrop.bin` |
| `mod/mod_gen_md_tbl.py` | Общий модуль генерации Markdown-таблиц: валидация ячеек, сборка таблиц, атомарная запись, таблицы версий/параметров архиваторов и таблицы логов бенчмарка |
| `mod/mod_glbdefs.py` | Глобальные пути проекта (`ROOT_DIR`, `BUILD_DIR`, `EXMPLS_DIR`, `RESULTS_DIR`, `DOCS_DIR`) и список исходных примеров из `scripts/examples.json` |
| `mod/mod_logs.py` | Оркестрация записи Markdown-логов бенчмарка (`docs/generated/srcfiles.md`, `docs/generated/rtblfiles.md`, `docs/generated/transfiles.md`, `docs/generated/restored.md`, `docs/generated/origpacked.md`, `docs/generated/transbench.md`, `docs/generated/arch_ver.md`) с размерами и MD5 (формирование таблиц — в `mod/mod_gen_md_tbl.py`) |
| `mod/mod_md5.py` | Вычисление MD5-хэша файла (`file_md5`, потоковое чтение); используется логами, merge-скриптами и тестами |
| `mod/mod_pack.py` | Общая функция упаковки файлов всеми архиваторами (`pack_files`) с возвратом списка исходников и созданных архивов |
| `mod/mod_tmp.py` | Черновик/архив закомментированных старых тестов и фрагментов кода (логики не содержит) |
