# RSUTILS — agent quick start

## Env
- `source to_source` from repo root (test runners do this). Sets `RSUTILS_SRC_ROOT` (→ `~/RSUTILS/`), `LUA_PATH`, `LUA_CPATH`, `QCFLAGS`.
- Note the typo'd alias `RSLUTILS_SRC_ROOT` → `~/RSLUTILS/` (sibling); `binding/src/Makefile` reads it.

## Build
- `cd src && make` → `librsutils.so`, `cli_asc_to_bin`, `ut_task_cpu_time`; regenerates `lua/{csv_meta_t,csv_spec_t,qtypes_def}.lua`. Works without sourcing (defaults root to repo). Needs: gcc, luajit, libcurl dev, OpenMP, valgrind.
- `make gen_inc_files` (in src/) regenerates `inc/*.h`.
- `make strict` (= `WERROR=1`) or `make sanitize` (= `SAN=1 WERROR=1`; ASan + UBSan).
- `cd binding/src && make` → `libcutils.so`. Needs the sourced env + the sibling `~/RSLUTILS` checkout (supplies `src/get_tbl_of_key_vals.c`; absent from this repo).

## Tests
- Root `./run_all.sh`: binding/test/test_cutils.lua → test/Lua/test_tbl_to_C_2d.lua → test/C/run_all.sh.
- Single C: `cd test/C && bash test_<name>.sh` (env must be sourced; runs valgrind; expect `0 errors from 0 contexts` + `SUCCESS`).
- Single Lua: `cd binding/test && luajit test_cutils.lua` or `cd test/Lua && luajit <file>.lua`.
- `test/C/run_all.sh` and `test/Lua/run_all.sh` are short hardcoded lists, not the full suite.

## Generated code — don't hand-edit
- Generated: `src/{txt_to_I*,txt_to_F*,txt_to_UI*,I*_to_txt,F*_to_txt}.c`, `src/txt_to_I.tmpl`, `src/txt_to_F.tmpl`, many `inc/*.h`, `lua/{qtypes_def,csv_meta_t,csv_spec_t}.lua`.
- Generators: `src/gen_code_I.lua`, `src/gen_code_F.lua`, `src/cli_extract_func_decl.lua`, `lua/cli_for_cdef.lua`.
- `make hardclean` (in src/) deletes generated sources — avoid unless necessary.

## Tooling & config
- clang-format registered for `.c`/`.h` (opencode.json).
- Coding standard: SEI CERT C (auto-loaded: `CONTRIBUTING.md`, `docs/c-style-guide.md`). CONTRIBUTING.md's CMake/ctest workflow is stale — use the Makefiles.
- Point out deviations from requirements in misra_guidelines.md but 
do not enforce these requirements.
- opencode.json provider "Basalt Remote Node"; model key `Qwen3.8-Flash-Next UD-IQ2_XS`.
