# AGENTS.md — yutovo-desktop

## Project
Qt5 C++ desktop app — math WYSIWYG editor + calculator for Linux/Windows.
License: GPL-3.0-only. Minimum Qt version: 5.14.

## Build (Linux)
```
export YUTOVO_DEPLOY=~/yutovo/deploy   # required; points to internal libs install
mkdir -p build/debug && cd build/debug
cmake -DCMAKE_BUILD_TYPE=Debug ../..
make -sj$(lscpu -p=Core,Socket | grep -v '^#' | sort -u | wc -l) && make install   # installs to $YUTOVO_DEPLOY/bin; -j uses physical cores, nproc counts hyperthreads
```
- Debug binary: `build/debug/src/yutovo-desktopd` (note the `d` suffix)
- C++17, CMake ≥ 3.17
- Clang builds enable `-fsanitize=undefined,address` automatically

## Build (Windows)
```
set VCPKG_ROOT=<path>   # or export on Git Bash
vcpkg install qt5-base qt5-widgets qt5-gui
mkdir build\debug && cd build\debug
cmake ../..
cmake --build . --config Debug
```
- Windows deps: vcpkg manages Qt5, Boost::property_tree, BZip2, RapidJSON, libharu, mpfr
- CMakeLists.txt applies `/utf-8 /bigobj /EHsc /MP` for MSVC
- **Debug builds require internal libs built in Debug** — otherwise MSVC LNK2038 `_ITERATOR_DEBUG_LEVEL` / `RuntimeLibrary` mismatches occur
- vcpkg cmake configs for internal libs must include a `*-debug.cmake` import file; if only Release is present, MSVC links the Release library even in Debug builds
- On Windows, Qt platform plugins (`qwindows.dll`/`qwindowsd.dll`) are copied next to the executable at build time via a post-build step

## Tests
```
# Tests build by default (BUILD_TESTS=ON); binary: build/debug/test/yutovo-desktop_test
./test/yutovo-desktop_test <testName>   # run single test
ctest -R <pattern>                       # run via CTest
```
- Tests are **GUI tests** — they create real `MainWindow` instances with `show()`. Requires a running display server (X11/Wayland). Headless CI will fail without xvfb.
- Test binary defines `TEST_APP` and compiles in most `src/*.cpp` files directly.
- Uses Qt5::Test; fixtures in `test/files.cpp`.
- **Test `.yut` fixtures in `test/tests/` are always stored uncompressed** — plain pretty-printed json (indent 4, UTF-8, `ensure_ascii=false`), readable and diffable, never gzip-compressed and never single-line compacted. The loader accepts gzip too, but a new fixture must be unrolled: `gunzip -c doc.yut | jq '.' > test/tests/name.yut` (or `python3 -m json.tool`); a `.yut` saved by a debug editor build is already plain pretty json. Same rule as in yutovo-editor/AGENTS.md.

## Dependencies (must be pre-built)
Internal libs from the yutovo monorepo — build these first:
- Linux: install into `$YUTOVO_DEPLOY`
- Windows: install into vcpkg (`$VCPKG_ROOT/installed/x64-windows`)
- **yutovo-logger**
- **yutovo-calculator**
- **yutovo-solver**
- **yutovo-editor**

External (Linux): Qt5 (Widgets, Network, PrintSupport), MathGL2, fontconfig, zlib.
External (Windows): via vcpkg — Boost, BZip2, RapidJSON, libharu, mpfr.

## Architecture
- `src/` — single flat executable target; all .cpp/.h at root level
- `test/` — single test binary (`files.cpp`), reuses src/ sources directly
- `setup/` — packaging: Flatpak, Snap, AppImage, Ubuntu/PPA, Arch AUR, Windows installer
- Entry point: `src/main.cpp` — single-instance app via `QLocalServer`/`QLocalSocket`
- Core windows: `mainwindow.cpp`, `document_widget.cpp`, `document_window.cpp`

## Agent Rules

- **Never delete files without explicit user permission.** Do not remove source files, test files, core dumps, logs, build artifacts, or any other files unless the user explicitly asks for it. When in doubt, leave the file in place and ask. This also applies to Docker objects: never run `docker rm`, `docker ps -aq | xargs docker rm`, `docker system prune`, or similar cleanup — do not pass `--rm` to `docker run`; containers must stay visible in `docker ps -a`.
- **Never create separate namespaces (such as `namespace detail` or anonymous namespaces) without explicit user permission.** Helper functions should be placed in the common `yutovo_calculator` namespace, for example in `utils.h/utils.cpp` or `giac_utils.h/giac_utils.cpp`, or as `static` methods of the appropriate class.
- **Never commit without explicit user permission.** Do not run `git commit`, `git push`, `git reset`, `git rebase`, or any other git mutations unless explicitly asked to do so. Ask for confirmation each time when git mutations are needed.
- **Never delete existing tests.** When fixing regressions or refactoring, update test expectations to match the new correct behavior, but do not remove tests. If `git checkout` or similar commands are used to revert a file, verify that no user-added tests were lost.
- **Never change test logic without explicit user permission.** Do not modify test sequences, assertions, fixtures, helpers, or expected values. When making tests pass, fix application code or test environment setup only. If a test itself must be changed, ask the user first.
- **Run the full editor test suite (`yutovo-editor_tests`) only on explicit user request.** Running all editor tests takes a long time; do not launch the whole suite on your own initiative.
- **On "Network connection failed for the provider request." errors, reconnect automatically.** Retry the connection/request on your own (with reasonable backoff between attempts) instead of stopping or asking the user. Only report the failure if repeated retries over a meaningful period do not restore the connection.

## ALT Linux packaging (branch `alt`)

The `alt` branch is a **gear repository** carrying only the desktop sources plus the packaging specs. Dependency sources are not vendored: the spec `Source` tags pin the exact release tags (URLs) and rpmbuild downloads the tarballs at build time. `modules/` and `third-party/` on disk are local working copies of those sources and are ignored by git — never `git add` them. Specs: `setup/AltLinux/yutovo-desktop-sisyphus.spec` (Sisyphus via gear, system giac/boost) and `setup/AltLinux/yutovo-desktop-p11.spec` (plain rpmbuild for p11; bundles giac 2.0 + boost 1.92 from source, static yutovo libraries). `setup/AltLinux/mathgl.spec` is for a separate Sisyphus gear repo in `~/programs/yutovo/mathgl-sisyphus/`.

- The `Source` tags must match the upstream release set: take the exact component tags from `setup/Flatpak/com.yutovo.yutovo.yaml` of the desktop release tag (not the newest release-* branches), then update the spec Source URLs and the module directory names in `%build` together on each release.
- `gear --commit` resets the git index to HEAD after every run — on failure and even when the process is killed mid-run (an orphaned gear restores the index later). Commit the spec/`.gear-rules` changes (or re-stage them) before every gear build, and verify `git status` afterwards.
- Build commands (max 4 jobs, per user preference; builds need network access to fetch the pinned source tarballs):
  - Sisyphus gear build: `gear --commit --rpmbuild -- rpmbuild -bb --define "_smp_mflags -j4"` (needs `--commit` so gear sees uncommitted spec/rules — it makes a temporary commit, not a permanent one);
  - p11 build: `rpmbuild -bb setup/AltLinux/yutovo-desktop-p11.spec --define "_smp_mflags -j4"` (sources land in `~/RPM/SOURCES`);
  - hasher build (Sisyphus): `gear --commit --hasher -- hsh --packager="Name <email>" --lazy-cleanup --apt-config=... --img-apt-config=... <workdir>`;
  - in Docker: `registry.altlinux.org/alt/alt:sisyphus`, flags `--privileged` (hasher needs cgroups) and `--cpus=4`; run without `--rm` (see Agent Rules).
- Sisyphus specifics: boost is split into per-component packages (`boost-asio-devel`, `boost-locale-devel`, `boost-process-devel`, `boost-context-devel`, `boost-filesystem-devel`); ALT rpm has no `Recommends:` tag; changelog line format is `* Day Mon DD YYYY Name <email> version-release` (no dash before version); hasher injects "Automated package hasher" unless `--packager` is passed; verify-elf and lib.req require every NEEDED soname to be installed on the build host — build against Sisyphus userspace (Docker image or hasher chroot), not against the local p11 host.
- Release-import config quirk: yutovo-logger/calculator/solver/editor hand-generate `*-release.cmake` with a hardcoded `lib<name>.a` path; for shared builds the spec seds them to `.so`. The solver POST_BUILD copies `keys/` files that are absent in release snapshots — the spec creates empty placeholders.
- hasher on the local host: `hasher-useradd <user>` (satellite users + `hashman` group), the daemon `hasher-privd` must be running; the workdir must exist and be owned by the user; `/etc/hasher-priv/user.d/` configs are named by UID.

## Key conventions
- `REMOTE_SOLVER` define (commented out in root CMakeLists.txt) switches from local yutovo-solver to remote
- Translations: 7 locales (en, ru, es, pt_BR, de, fr, it); `.ts` → `.qm` via `lrelease` at build time — `lrelease` must be on PATH
- Windows uses vcpkg; Linux uses `$YUTOVO_DEPLOY` for all deps
- No CI, no pre-commit, no linting/formatting config in repo

## Code style

### Definition order
Function definitions in a .cpp file must follow exactly the same order as their declarations in the corresponding header.

### Naming
Follow the naming rules of the yutovo-editor sources. Local variables, class data members, and lambdas use `snake_case` (`caret_moving_task_id`, `is_ident_start`, `count_list_items`); methods and free functions use `PascalCase` (`MoveCaret`, `FindCurrentParentByType`). Test slots in `test/` keep the existing `testCamelCase` form (`testCopyPasteGraph`).

- Opening braces always on a new line (`K&R/Allman` style):
  ```cpp
  if (condition)
  {
      ...
  }
  ```
- `return` statements always on their own line:
  ```cpp
  if (condition)
      return;
  ```
  not `if (condition) return;`

Always place braces on their own line for control structures.

### Parenthesized expressions
Never leave two blank lines in a row — use at most one blank line between definitions or statements. This rule only collapses runs of two or more blank lines: do not remove blank lines down to zero where the code separates definitions or statement blocks with a single blank line — that blank line stays.

Comments that precede a function, method, or class (header/descriptive comments above the definition) start with a capital letter; comments inside a function body start with a lowercase letter.

Keep the contents of parentheses (function argument lists, conditions, initializers, etc.) on a single line when it fits. Only wrap to a new line if the expression would exceed **150 columns**.
When a parenthesized expression is wrapped, each continuation line uses the normal **4-space indent**; do not align arguments with the opening parenthesis.
```cpp
// CORRECT
void ShortFunction(int a, int b, int c);

void LongFunctionName(const std::u32string& first_argument, const std::u32string& second_argument,
    int third_argument);

auto result = SomeFunction(first_argument, second_argument,
    third_argument, fourth_argument);

if (condition_a && condition_b)
{
    // ...
}

// WRONG
void LongFunctionName(
    const std::u32string& first_argument,
    const std::u32string& second_argument,
    int third_argument);

void LongFunctionName(const std::u32string& first_argument,
                      const std::u32string& second_argument,
                      int third_argument);

try {
    // ...
} catch (...) {
    // ...
}
```

### Lambdas
Place the capture clause on a new line, indented by 4 spaces. Parameters, the `->` return type, and the opening brace follow the normal rules: parameters and return type stay on the same line as the capture clause, and the opening brace goes on its own line.
```cpp
// CORRECT
auto callback =
    [](int value) -> bool
    {
        return value > 0;
    };

auto reference =
    [&]() -> void
    {
        DoWork();
    };

// WRONG
auto callback = [](int value) -> bool {
    return value > 0;
};

auto callback =
    [](int value) -> bool {
    return value > 0;
};
```

