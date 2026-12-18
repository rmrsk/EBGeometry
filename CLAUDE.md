# CLAUDE.md

Guidance for Claude Code (or any agent) working in this repository.

## This file and the skills

The rules are here; the step-by-step procedures are project skills in `.claude/skills/` (`receipt`, `hand-over`,
`docs-audit`, `tape-change-check`, `new-csg-operation`, `new-example`, `device-crash-triage`), each loaded when its
task comes up. A rule is stated here even when a skill carries it out; a skill holds the how, never a rule of its own.

Both go stale as the code and the workflow change, so they are maintained like the docs:
- **Checked with every change they describe.** A PR that renames a file, a script, a probe, a preset or a function
  that this file or a skill cites updates it in the same PR (the `docs-audit` skill greps them too). A rule that the
  code no longer follows, two places that disagree (this file and a skill, a skill and a script's `--help`), or a
  procedure that no longer works is reported to the maintainer when found, with the fix proposed.
- **Trouble from a rule is reported.** When following a rule or a skill led to trouble (a wasted run, a step that
  could not be done as written, a rule that contradicted another or the maintainer's instruction, the same
  correction needed twice), Claude tells the maintainer what happened and proposes how to amend the rule. It does
  not quietly work around it, and it changes this file or a skill only with the maintainer's agreement.

## What this is

EBGeometry is a **header-only C++17 library** for:

1. Turning watertight, orientable surface meshes into signed distance functions (SDFs), via a
   half-edge (DCEL) mesh or raw triangle representation.
2. Fast SDF evaluation using bounding volume hierarchies (BVHs) — both a pointer-based `TreeBVH`
   and a flattened, SIMD-friendly `PackedBVH`.
3. BVH-accelerated constructive solid geometry (CSG) unions of many objects.
4. Analytic SDFs/implicit functions (spheres, boxes, etc.) and transforms (union, intersection,
   rounding, blending, rotation/translation/scaling).

It has zero external dependencies at use-time: consumers just need `EBGeometry.hpp` (which
`#include`s everything under `Source/`) on their include path and a C++17 compiler. It was written
for embedded-boundary (EB) codes, but is general-purpose.

Single-word orientation: `Source/` is the library (all headers, no `.cpp`), `Tests/` is the Catch2
unit-test suite (fetched via CMake `FetchContent`, not vendored), `Examples/` holds small
standalone programs with no third-party dependencies (each independently buildable — see below),
`Performance/` holds the performance probes and the comparison that every PR is vetted with (see
"Vetting every pull request for performance" below), `Integrations/` holds illustrative (not
CI-tested) examples coupling EBGeometry to a third-party application code, and
`Docs/Sphinx/` + `Docs/doxygen.conf` are the two documentation systems.

## Cloning

```bash
git clone --recurse-submodules git@github.com:EBGeometry/EBGeometry.git
```

The `common-3d-test-models` submodule provides mesh files (`armadillo.obj`, `cow.obj`, ...) used
by the `MeshSDF` example and the mesh integrations. If cloned without
`--recurse-submodules`, run `git submodule update --init` afterward. It is **not** needed to build
or test the library itself — only to run those with their default (no-argument) input.

## Compiling

Three independent, equally-supported ways to build any `Examples/<something>` program
(see `Examples/README.md` and each example's own `README.md`); all three now place the resulting
binary in the same location: `<Example>.ex` (`<Example>.exe` on Windows, which runs programs only by that name),
directly in that example's own folder.

```bash
# 1. Direct compiler invocation
cd Examples/Shapes
g++ -std=c++17 -O3 -march=native -I../.. main.cpp -o Shapes.ex

# 2. GNU make
cd Examples/Shapes
make                                    # override with PRECISION=float, EBGEOMETRY_HOME=...

# 3. CMake (standalone, this example only)
cd Examples/Shapes
cmake -S . -B build && cmake --build build
```

Every example except `BuildBVH` and `HostTuning` also takes a GPU switch (`make GPU=HIP|CUDA`, CMake
`-DEBGEOMETRY_EXAMPLE_GPU=HIP|CUDA`, or the project's `EBGEOMETRY_ENABLE_HIP`/`CUDA`; CUDA defaults to the
local GPU's architecture): the same source then renders its window on the device (`Render::view(shape,
pool, argc, argv)` mirrors the pool) and, in the examples that have one, runs its last section's query
functor on the device through `GPU::transform()` (in a plain C++ build, the same section runs as a host
loop). A GPU build with no visible GPU skips the device part and exits 0. Examples check nothing themselves; device correctness is the `[gpu]` unit tests' job. In a GPU build of the
project these examples are collected in `EBGeometry_GPUDeviceExamples` (CI compiles it, without
running it); their tests keep the `example` label.

All three accept an `EBGEOMETRY_PRECISION`/`PRECISION` override (`float` or `double`, default
`double`), an `EBGEOMETRY_HOME` override (default `../..`, the path to the directory containing
`EBGeometry.hpp`), and an `EBGEOMETRY_ENABLE_ASSERTIONS`/`ASSERTIONS` toggle (`ON`/`OFF`, default
`OFF`) for `EBGEOMETRY_EXPECT()` runtime assertions, so an example folder can be copied out as a
standalone project template.

### Building the whole project (library target + all tests + all examples)

Use the CMake presets (CMake ≥ 3.22 required; each preset gets its own isolated
`build/<preset-name>/` directory):

```bash
cmake --preset debug            # Debug, assertions ON, no SIMD -- use this for development
cmake --build --preset debug --parallel $(nproc)

ctest --preset debug            # unit tests only, ~15 s
ctest --preset examples         # run every example via ctest, several minutes in Debug mode
```

| Preset          | Build type | Assertions | SIMD | Tests/examples built |
|-----------------|------------|------------|------|-----------------------|
| `debug`         | Debug      | ON         | none | ON |
| `debug-san`     | Debug      | ON         | none | ON, + ASan/UBSan |
| `release`       | Release    | OFF        | target's (avx; neon on aarch64) | OFF |
| `release-test`  | Release    | OFF        | target's (avx; neon on aarch64) | ON |
| `perf`          | Release    | OFF        | target's + `-march=native` | `Performance/` probes only |

`EBGEOMETRY_SIMD` (`none|sse41|avx|avx512` on x86-64, `none|neon` on aarch64) and `EBGEOMETRY_ENABLE_ASSERTIONS` are ordinary CMake
cache variables if you need a combination not covered by a preset.

## Testing

```bash
ctest --preset debug                 # ~430 unit tests (Catch2), ~15 s
ctest --preset debug-san             # same, under AddressSanitizer + UBSan
ctest --preset examples              # every Examples/* program, run to completion
ctest --preset release-test          # unit tests + examples, optimized build
```

Test sources live in `Tests/Test*.cpp` (one file per component: `TestVec`, `TestBoundingVolumes`,
`TestDCEL`, `TestBVH`, `TestPolygonSoup`, `TestParser`, ...); fixture files are in
`Tests/data/`. `Tests/InstantiateAll.cpp` is a compile-only target (never run) that explicitly
instantiates every public class template for both `float` and `double` — it exists purely so
clang-tidy and `-Wdouble-promotion`/friends analyze both precisions; add new public classes there
when you add them to the library.

Most test files are written with `TEMPLATE_TEST_CASE(..., EBGEOMETRY_TEST_PRECISIONS)` (see
`Tests/TestFloatingPointUtils.hpp`) rather than a hardcoded `double`, so they can run under both
precisions -- but locally, by default, only `double` actually runs (fast iteration, matching
whatever the CMake preset otherwise builds). CI configures with
`-DEBGEOMETRY_TEST_BOTH_PRECISIONS=ON` (`Tests/CMakeLists.txt`'s
`EBGEOMETRY_TEST_BOTH_PRECISIONS` option) to additionally verify `float` *behaviorally* on every
push, not just that it compiles via `InstantiateAll.cpp`. When adding a new test, prefer
`TEMPLATE_TEST_CASE` and `EBGEOMETRY_TEST_PRECISIONS` over a hardcoded `double`; use
`tightMargin<T>()`/`looseMargin<T>()`/`withinAbsT<T>(...)` from `TestFloatingPointUtils.hpp` for
`WithinAbs` comparisons, since (unlike `WithinRel`) it has no type-specific default margin.

To run a single test file or a specific Catch2 test case, build the individual binary and invoke
it directly (each test binary supports the full Catch2 CLI, e.g. `-l` to list, name filters, `-s`
for successful-assertion output):

```bash
cmake --build --preset debug --target TestBVH
./build/debug/Tests/TestBVH
```

## Documentation

Two independent systems; both are also pre-commit hooks (see below) and CI jobs.

```bash
# Doxygen API reference (warnings treated as errors)
cd Docs && doxygen doxygen.conf

# Sphinx user guide -- HTML and PDF
cd Docs/Sphinx
make html      # output: Docs/Sphinx/build/html/index.html
make latexpdf   # requires a LaTeX toolchain
```

Sphinx is pinned to `sphinx==9.1.1` (see `.pre-commit-config.yaml` and
`.github/workflows/{CI,docs}.yml`), with the `shibuya` theme (pinned) and `sphinxcontrib-bibtex`; the
HTML and the PDF build with it without warnings. Build locally with the same version (a virtualenv with
`pip install sphinx==9.1.1 shibuya==2026.7.12 sphinxcontrib-bibtex`): another version can warn where CI does
not, or the other way round, and a build directory left by another version can hold incompatible doctree
caches (`rm -rf Docs/Sphinx/build` clears them). Avoid `sphinx==5.0.0`, which crashes on a `:ref:` with no
link text. **If a Sphinx build throws an internal error in
`sphinx.environment.collectors.toctree`, or `rm -rf Docs/Sphinx/build` fails with "Directory not
empty," check for a stray `sphinx-autobuild` (or other long-running `sphinx-build`) process first
(`pgrep -fa sphinx`) — a forgotten one rebuilding into the same output directory in the background
has caused exactly this before.**

## What goes in the Sphinx pages, and what goes in the headers

The two documentation systems have different readers, and each kind of content has one home. When text is
in the wrong one, move it (never just delete it): a trimmed Sphinx passage's substance goes into the header
comment at the code it describes, unless it is already there.

**The Sphinx pages (`Docs/Sphinx/source/`) are a user guide.**
- They explain concepts (what something is and why it exists, e.g. that the tape compiles an expression
  into separate programs and why), how to use the API, and how to choose between options.
- The `Implem*.rst` pages are an API guide per component: which classes and functions to call for what,
  linked to their Doxygen pages, with the choices a user makes (which mesh SDF, which BVH build). Short,
  hand-written usage snippets (`.. code-block::`) are fine; anything longer is an `Examples/` program and
  its page (`literalinclude` stays banned).
- No implementation details or finer algorithmic points: no internal classes or namespaces (`*Detail`),
  clause layouts, flag bits, stack or register budgets, inlining history, step-by-step algorithms.
- No measured numbers: no timings, speed-ups, register counts or sizes of internals. A choice is explained
  in words (which is faster, and why), with a pointer to measuring the user's own case (the `Performance/`
  probes, or an example such as `HostTuning` or `DeviceTuning`). Specified limits and constants of the API
  (a maximum call depth, a stack size whose overflow the constructor rejects, the largest exact face id in
  single precision) are facts a user's choices depend on, not measurements, and stay.
- The contributor pages (`ContributionGuidelines`, `TestingLocally`, `PerformanceTesting`,
  `ContinuousIntegration`) follow the same rules: they state the contributor's rules and procedures; the reasons
  behind a rule go, in words, in the header comment at the code the rule protects.

**The Doxygen and in-file comments serve users on top and maintainers below.**
- `@brief`, `@param`, `@tparam`, `@return` state the contract a user relies on: what it does, what it needs,
  what it returns, which side it runs on, which pool must outlive it.
- `@details` carries what a maintainer needs: the algorithm, invariants, device and performance constraints,
  and the reasons for the design in words (what was tried and why it was ruled out). Measured figures (timings,
  percentages, register counts, compile times, before and after) are history: they belong in the pull request and
  its receipt, not in comments.
- Plain `//` comments inside a function explain the code next to them.

**American English everywhere.** Documentation, comments, examples, commit messages and pull requests are
written in American English: color, center, behavior, neighbor, gray, optimize, vectorize, analyze, labeled,
modeling.

**No history anywhere in the documentation** (the History page, `History.rst`, excepted). No PR or issue
numbers (open or closed) in source comments or Sphinx pages, and no "formerly", "used to", "since #...", "replaces the old ...": a comment states what is
true now, and why. A known gap is stated in words ("no SYCL memory resource"). History lives in git, the
pull requests and the issues. (This file, `CLAUDE.md`, is a working guide for agents and may cite them.)

## When you change code, check whether the docs still agree with it

Sphinx docs and Doxygen comments describe the code but aren't checked by the compiler, so they
silently drift out of sync with it. This repository used to embed source excerpts directly into
the Sphinx docs via `.. literalinclude::`, and a line-number shift in the source (e.g. adding a
field to a constructor) could silently make a `:lines:` range cite the wrong span -- nothing
failed to compile, no test failed, and the only reason it was ever caught was a manual full Sphinx
rebuild and a careful read of the rendered excerpt.

**`literalinclude` is banned in `Docs/Sphinx/source/*.rst`.** Every occurrence has been removed;
never add a new one. Where a reader needs the exact C++ signature of a class or function, link to
its Doxygen-generated page instead (e.g.
`` `TreeBVH <doxygen/html/classEBGeometry_1_1BVH_1_1TreeBVH.html>`__ ``) rather than showing source
inline -- Doxygen is regenerated from the header itself on every build, so it cannot drift the way
a hand-maintained line range could. Before adding a Doxygen link, verify the target actually
exists: build Doxygen locally (`cd Docs && doxygen doxygen.conf`) and check the generated `.html`
filename/anchor under `Docs/doxygen/html/`, since a wrong mangled class name or a stale
member-function anchor produces a silently-broken link.

**The Sphinx docs must be updated before a PR is merged, not left for later.** If a change alters
a documented class/function's behavior, signature, or existence, the corresponding
`Docs/Sphinx/source/*.rst` page(s) must be updated in the same PR -- an undocumented behavior
change is not a finished change.

**Never point users to tests (`Tests/*`) to see a functionality demonstrated.** The unit tests
exist to verify behavior, not to teach it. When the docs (`.rst` files) or a public header comment
want to show a user how to *use* something, they must point to an `Examples/` program instead --
and only to one that actually exists as a page in the Sphinx Examples section (a group page's
toctree, `Docs/Sphinx/source/Examples<Group>.rst`, e.g. `ExampleShapes.rst` in `ExamplesStart.rst`). If no
such example exists yet, either add one (with its `Example*.rst` page wired into a group page) or describe
the capability inline
without citing any file -- do not fall back to citing a test. (Pointing to `Tests/` is fine only
in genuinely contribution/testing-oriented docs like `ContributionGuidelines.rst`/
`TestingLocally.rst`, which are about the tests themselves, not about demonstrating a feature.)

**Claude audits the `.rst` docs of every PR before promoting it out of draft (see "Promote once"
below), not only when explicitly asked.** Treat a documentation audit of the PR's changes as part of
finishing the work, following the `docs-audit` skill, even if the user hasn't separately requested a docs
pass; a PR that is already out of draft (`gh pr view <number> --json isDraft`) and changes again is
audited again.

The audit itself (renamed identifiers, new public classes, changed signatures, Doxygen links, the Sphinx
rebuild) is the `docs-audit` skill (`.claude/skills/docs-audit/SKILL.md`).

The `check-docs` pre-commit hook (`Scripts/CheckDocs.py`, default stage: it runs on every commit
that changes a `Docs/Sphinx/source/*.rst` file, and CI's Doxygen-check job runs it too) enforces the
ban mechanically: it fails if any `.. literalinclude::` directive exists anywhere under
`Docs/Sphinx/source/`. Treat it as a floor, not a replacement for the steps above -- it only
catches the banned directive itself, never "this page no longer describes what the code does,"
which needs the manual read-through above.

## Reproducing CI locally / before pushing

```bash
Scripts/run-all-checks.sh
```

Runs every pre-commit hook (default and manual stage — formatting, REUSE/license headers,
codespell, Doxygen, the `check-docs` literalinclude ban, the `check-device-math` device toolchain
contract, clang-tidy, a debug-preset compile check, the documentation figures, Sphinx HTML/PDF)
followed by all four CMake presets' test suites. This is nearly the check set
`.github/workflows/CI.yml` runs, just local and in one command; CI's `CMake-consumer` job is not
included (run `Scripts/check-cmake-consumer.sh` for that). Expect it to take several
minutes. `pre-commit install` is only needed if you want the default-stage hooks
(formatting, license, codespell, Doxygen, check-docs, check-device-math) to run automatically on `git commit`; the
manual-stage hooks (clang-tidy, the debug build, the documentation figures, Sphinx) only run via
this script or explicit `pre-commit run --hook-stage manual`. The Doxygen hook runs whenever a
header, `EBGeometry.hpp`, `Docs/mainpage.md` or `Docs/doxygen.conf` changes; codespell covers
`Source/`, `Docs/`, `Examples/` (except `Examples/data/`), `Tests/` (except `Tests/data/`), `Integrations/`, `Scripts/`,
`.github/`, `.claude/` and the top-level text files.

`.clang-tidy` and `.pre-commit-config.yaml` define the static-analysis/formatting rules; CI
(`.github/workflows/CI.yml`) runs the same hooks plus a much larger build/test matrix (multiple
compilers, SIMD levels, precisions, sanitizers, both Debug and Release) that isn't practical to
reproduce byte-for-byte locally. CI runs on pull requests and on pushes to `main`, in two
tiers: a draft PR runs a fast tier (one or two cells of each matrix; no Linux-Intel, GNUmake, float
examples, clang-tidy, CUDA or Windows; HIP's Release+AVX build only; about 8 minutes), while a PR that is ready
for review (marking it ready re-runs CI) and every push to `main` run the full matrix, except a push whose tree is
that of a merged pull request's head with a passing full run (an up-to-date pull request's merge): its
`Tested-merge` job skips the rest, and `CI-passed` succeeds. Every build
uses all the runner's cores. Its
`CI-passed` job, the one to require for merging, fails whenever any job it depends on fails, is
canceled or is skipped (a draft's skipped full-tier jobs excepted); `GPU-HIP` (a device compile) is one of those required jobs, while
`GPU-CUDA` and `Static-analysis` (clang-tidy, split into three shards on runners of their own) are advisory
(`continue-on-error`). The CUDA compile is the one build that does not use every core: it builds two files at
a time, since more side by side run the runner out of memory.

## Whitespace conventions clang-format does not enforce

clang-format handles indentation, brace placement, and line wrapping, but it cannot insert blank
lines to group statements, so a few readability conventions are maintained by hand:

- **A blank line both before and after every loop** (`for`/`while`), not just after it, so the loop
  reads as its own block separated from the surrounding statements. Do not stack the blank line
  directly against an enclosing closing brace (a loop that is the last statement in its block needs
  no blank line between it and that closing brace).

## Adding unit tests, examples and performance cases

Three folders hold executables, each with one job: `Tests/` **verifies** (it fails when the library is
wrong), `Examples/` **teaches** (it shows a user the calls to write and checks nothing), and
`Performance/` **measures** (it times and compares, and checks only that answers did not change). Put
a new program in the folder whose job it does; never make one do another's job (an example that
asserts, a test that times, a probe that teaches).

**What a change needs.** A new public class or function: unit tests, an entry in
`Tests/InstantiateAll.cpp`, and Sphinx docs (see the docs section above). If it is a structure with a
build or a query users call in bulk: performance cases. If it is something users need shown how to
use (a new capability, not a new overload): an example. A new device path for existing code: a
`[gpu]` test and a `hostdevice` performance pair. A bug fix: a test that fails without the fix.

### Unit tests (`Tests/`)
- One file per component, `Tests/Test<Component>.cpp`, registered with `ebgeometry_add_test(...)` in
  `Tests/CMakeLists.txt`. Add to the existing file when the component exists; a new file only for a
  new component, with a row in the coverage table of `TestingLocally.rst`.
- `TEMPLATE_TEST_CASE("<Class>: <behavior in words>", "[<Class>]", EBGEOMETRY_TEST_PRECISIONS)`, not a
  hardcoded `double`; `WithinAbs` through `tightMargin<T>()`/`looseMargin<T>()`/`withinAbsT<T>()`
  (`TestFloatingPointUtils.hpp`). Name the behavior, not the method ("rejects an empty cloud", not
  "test constructor").
- Check against an independent reference (brute force, a closed form, a hand-computed value), never
  against the code under test run a second way.
- A device-callable function gets a `[gpu]`-tagged case that runs it through `GPU::transform`
  (`TestGPU.hpp`) and compares with the host; add the file to `EBGEOMETRY_GPU_TESTS` if it is new
  there. It runs in emulation on host builds and as a real kernel in GPU builds. A GPU build compiles every
  file in that list with the device compiler, so a component with many host tests keeps its device cases in
  `Test<Component>Device.cpp` (`TestBVHDevice.cpp` beside `TestBVH.cpp`), with the helpers both use in a
  header, and only that file is listed; a host test that runs or compiles kernels in a GPU build (a build
  through `GPU::parallelFor()`, which a cloud's constructor instantiates) goes there too.
- An `EBGEOMETRY_REQUIRE` gets a death test with `abortsWith()` (`TestDeath.hpp`), matching the message.
- Inputs: small files in `Tests/data/` (never the `common-3d-test-models` submodule, which tests must
  not need), or meshes built in code (`TestConstructions.hpp`). Shared helpers go in a `Tests/*.hpp`.
- Fast: the whole `ctest --preset debug` stays around 15 s in Debug. A slow case is a probe, not a test.

### Examples (`Examples/`)
- Only for something a user needs shown. One folder per topic: `main.cpp`, `CMakeLists.txt`,
  `GNUmakefile`, `README.md`, copied from the nearest existing example so all three build routes,
  `PRECISION`, `ASSERTIONS`, `EBGEOMETRY_HOME` and the GPU switch keep working. The folder is picked up
  by CMake and CI automatically.
- It also needs a page, `Docs/Sphinx/source/Example<Name>.rst`, listed (a line and a toctree entry) on the
  group page of its topic, `Examples<Group>.rst`, and a line in `Examples/README.md`'s reading order, in the
  same group. Docs and headers cite examples, never tests.
- Written to be read: the calls in the order a user writes them, with comments saying why, and printed
  results a reader can follow. It checks nothing (that is the tests' job) and exits 0.
- An example about device queries has the four parts in order (the query functor, the construction, host
  use, the same query through `GPU::transform`) and skips the device part without a GPU.
- An example that builds a shape ends with `Render::view(shape, pool, argc, argv)` (the pool the shape
  lives in, so that a GPU build renders on the device; `view(shape, argc, argv)` for a shape in no pool),
  and its page shows the first frame: `Scripts/render-example-figures.sh <Name>` writes `_static/example_<Name>.jpg` (tracked).
- Terse: one topic per example, about a hundred lines of `main.cpp`; split a second topic into its own.
- No third-party dependencies (they go in `Integrations/`); the default input is `Examples/data/` or
  the submodule; it runs in seconds in a Release build and within the 300 s ctest limit in Debug.

### Performance cases (`Performance/`)
The coverage rules are in "Vetting every pull request for performance" below. Mechanically:
- New cases go in the component's probe (`Performance/<Component>/main.cpp`); a new component gets a
  new folder with a `main.cpp` (picked up automatically) and a row in `Performance/README.md` and
  `PerformanceTesting.rst`.
- Each case: `suite.add("<component>/<input>/<operation>/<precision>/<host|device|hostdevice>", ...)`;
  set up untimed, time it with the helpers in `Performance/Common/Probe.hpp` (`measureHostQuery()`,
  `measureBuild()`) or `Case::measure()`, and record `checksum()` (`checksumOf()`), `param()` for every
  code-selecting parameter, and `poolBytes()`. A query that runs on a device gets, beside its `host`
  case, a `hostdevice` pair: a trivially copyable functor timed on both sides with
  `measureHostAndDevice()` (`Common/Device.hpp`) over `Perf::Orders`, judged by `agreeDistance()`,
  `agreeHit()` or the probe's own rule. A host build keeps only `host` cases and a GPU build only pairs
  (`Suite::add` decides). Sizes and code-selecting parameters are named constants at the top of the
  probe, random inputs use `Perf::pointsInBox()` with a seed from `Perf::Seed` (never the standard
  library's distributions), and every case has a `--smoke` size.
- Run `ctest --preset perf` and `Scripts/run-performance.sh compare origin/<base>` before committing;
  the new cases show as *new*.

## Vetting every pull request for performance

**Claude vets every pull request for performance without being asked, in two steps.** While the PR is
a draft, after a change to the library or the probes, it runs a quick look: one round, only the probes
the change can affect (picked by glob), no receipt, reported in a line or two; for example
`Scripts/run-performance.sh compare origin/<base> 'PointCloud*' --rounds 1` (a few minutes; one round
shows times and judges none). Once the code is final, while the PR is still a draft and before it is promoted
(see "Promote once" below), and again after any later push that changes the library or the probes, it runs
the full comparison and records the receipt, as below. The code is final only once the `@claude review`
rounds have converged (see "Human review" below): the receipt is recorded after them, never before or
alongside them, since a fix from a round would make it stale. No hardening in between: no extra rounds, no repeated full runs while the code still
moves. How to run both, read the verdicts and fill the PR's *Performance* section is the `receipt` skill
(`.claude/skills/receipt/SKILL.md`); the tooling is described in `Docs/Sphinx/source/PerformanceTesting.rst`.
The rules it carries out:

- **Timed runs need a quiet machine**: the maintainer's go, and no other agent's run going.
- **The receipt** (`Performance/receipts/<branch>-<fingerprint>.md`, one per PR) is written by
  `Scripts/run-performance.sh compare $(git merge-base HEAD origin/<base>) --record` on the committed branch: against
  the commit the branch starts from, since once another PR has merged, `origin/<base>` holds code the branch does
  not. It also deletes the receipts of earlier PRs there, and gets a device section when the PR touches code a
  device runs. It is committed to the PR
  branch; pushing it needs the user's go-ahead. The PR body's *Performance* section summarizes its verdicts and
  points to it; the full report is not pasted there. A PR that changes neither the library nor the probes keeps
  the receipt it inherited.
- **Verdicts.** A **minor** regression (3% to 10% slower, or 3% to 10% more pool bytes): tell the user and ask
  whether to investigate before going on. A **MAJOR** one (10% or more) is red-flagged: the PR is not merged until
  it is fixed or the user explicitly accepts it. A differing checksum, a host/device disagreement or a lost case is
  flagged whatever the timing says. Build costs are reported, not judged. A flagged case is already confirmed; do
  not rerun until a result passes.
- **A receipt stands on the PR's own base**: the base it is built on, its merge-base with `main`. `main` moving on
  without the PR leaves the receipt valid; a rebase (for a conflict, or by choice) onto a `main` whose library or
  probes changed moves the base, and the receipt is recorded again.
- **CI checks the receipt, not the timings** (`Performance-receipt`, required by `CI-passed`), on a PR that is
  ready for review. A reason goes on a receipt's `**Accepted:**` line only when the user explicitly accepts that
  verdict, and in the user's words: CI cannot tell who wrote it.

**Coverage: how wide the probes are, and when to add to them.** The probes cover each public
structure where its cost lives: its build, its queries, and any in-place update (a refit), in both
precisions, on the host and, where the operation runs on a device, as a `hostdevice` pair. When a PR adds a public structure or query, or a device path for an existing
one, **it adds the cases in the same PR** (a new folder under `Performance/` with a `main.cpp`, or
cases in its component's probe), and the PR's comparison then lists them as *new*. Rules:
- One operation on one input per case, at the sizes users meet (one repetition takes at least a few
  milliseconds), with a `--smoke` size that runs in well under a second.
- Spell out every parameter that selects code (`K`, `W`, precision, construction method) instead of
  using the `Default*` functions, and record it with `param()`; record a `checksum()` that depends on
  every result, and `poolBytes()` where there is a pool. A case computing the same answers as another
  by other means (fused and through a tape) names it with `relativeTo()`, and the comparison notes the
  ratio of their times (`tape/fused 2.78x`).
- Add a case rather than change an existing one: a changed case cannot be compared with its past.
- Keep the whole set to about eight minutes of a comparison with its defaults on a desktop, builds
  included; a case
  that repeats another's code path (the same kernel at another size) must have shown different
  behavior to earn its place.
- Cross-library comparisons (fcpw, nanoflann, ...) do not belong here; they live in the
  EBGeometry-benchmarks repository.

## Branching, pull requests, and other spin-offs

**You are never allowed to automatically create new branches, submit pull requests, create git
worktrees, or take any similar spin-off action without first asking the user and obtaining explicit
approval.** Any spin-off must obtain explicit user approval. This holds even when it looks like the
obvious next step — for example, isolating an unrelated change onto its own branch, or opening a PR
once work is done: surface the option and let the user decide, do not just do it. Committing to the
branch you are *already on* (once the user has asked for that work) is fine; it is the creation of
new refs and the outward submission of PRs that always needs a green light first.

**Who branches where.** Maintainers (and Claude, with the maintainer's approval as above) make branches in this
repository; everyone else works in a fork and opens the pull request from it. `main` changes only through pull
requests. A pull request from a fork gets its `@claude review` on the fork, from its author with their own Claude
account (`Contributing.rst`): Claude never posts `@claude review` on one here, and the workflows ignore it if anyone
does, so that this repository's account is not spent on it and its code does not run with this repository's
secrets.

**Claude develops in a git worktree, never directly in the repository root.** Each branch Claude works on
gets its own worktree, a sibling of the repository named after the branch
(`../EBGeometry.worktrees/<branch>`, created with `git worktree add` and `git submodule update --init` in
it, since the mesh probes and examples need the submodule). Creating the branch and its worktree is one
spin-off, so it needs the user's agreement like any other. All edits, builds, tests and performance runs
for that branch happen in its worktree; the repository root is left as the user has it. After the branch's
pull request is merged, Claude asks whether the worktree should be removed, and **never removes a worktree
without the user's explicit permission**. A session that starts in a checkout of the branch (a `@claude`
run in CI, which checks out the pull request's branch) works in that checkout.

**Claude never merges a pull request, never force-pushes to `main`, and never deletes a branch** (local
or remote), under any circumstances, whatever it is asked or however obvious the next step looks: merging
and deleting branches are for a human only. Force-pushing to a feature branch is permitted,
with `--force-with-lease`, and never over commits that were already reviewed (see "Human review" below).

When the user *does* ask you to open a PR, **always open it as a draft** (`gh pr create --draft`) —
never open a PR ready for review. It leaves draft only as "Human review" below says; this is also
what gates the `.rst` documentation audit described above (which begins once the PR is no longer a
draft). If a non-draft PR was already opened, convert it back with
`gh pr ready --undo <number>`.

**Labels from the start.** Claude labels a PR when it opens it, from the repository's existing set (`gh label list`;
never a new label), by what the PR changes (`bug`, `performance`, `gpu`, `ray tracing`, `documentation`, ...), and
gives the issues it closes the same labels. When the PR is marked ready for human review, Claude checks the labels
against what the PR changes by then, adding and removing as needed, on the PR and on the issues it closes.

When opening a PR, **always use the repository's pull-request template**
(`.github/pull_request_template.md`) — its `# Summary` sections (`Background`, `Solution`,
`Side-effects`, `Alternative solutions`, `Performance`, `Where to look`) followed by the
`Reviewer checklist`. The
`Performance` section carries the comparison report (see "Vetting every pull request for
performance" above). Fill in the prose
sections (this is the "PR note") but **leave every checklist item unchecked** (`- [ ]`) — the
checklist is for a human reviewer to complete, not you. If a PR was already opened with a body that
does not follow this template, edit the PR body to conform to it.

## Implementing a feature

How Claude goes from a feature request ("add X", "implement #N") to a pull request ready for human
review. The rules elsewhere in this file (branching, tests, examples, performance, documentation) still
apply; this section sets the order and the points where Claude stops for the user.

1. **The first reply is a plan, not code.** Claude restates the feature in a sentence or two, and:
   - **looks for earlier attempts first**: closed issues and closed, unmerged pull requests on the same idea
     (`gh issue list --state closed --search "<keywords>"`, `gh pr list --state closed --search "<keywords>"`,
     and the `wontfix` label). When one exists, the plan starts from its findings (what was tried, what it
     measured, why it was dropped) and says what is different this time; without a new reason, Claude
     recommends against redoing it.
   - **proposes a branch name**: short, kebab-case, saying what the feature is (`exact-annulus`,
     `receipt-semicolons`), off `main`. The branch, and the worktree it is developed in, are created only
     once the user agrees.
   - **asks how involved the user wants to be**:
     - *hands-off*: Claude decides (except the API, step 2), and reports at the hand-over;
     - *checkpoints*: Claude stops for the API design and before the hand-over, and decides the rest;
     - *close*: Claude brings every design decision, with options and a recommendation.
   - **interviews the user where a choice changes the design** (scope, semantics, the shape of the API, a
     trade-off), with options and a recommendation, up to four questions at a time. Anything with a
     conventional default, or that the code answers, Claude decides and states.
   - **proposes a split** when the feature spans several components or would make a very large pull
     request: a sequence of pull requests, each mergeable on its own (the API and the core, then the tape,
     then the rays, say). The user chooses.
   - **proposes parallel agents** only where they would help (independent parts, a wide review), with the
     split and a rough cost; by default Claude does the work itself.
2. **The API comes first.** For a new or changed public class or function, Claude first writes the API, its
   declarations with their Doxygen contracts and a short snippet of how a user would call it, and has it
   approved before implementing it, at every level of involvement. Changes to internals skip this step.
3. **The draft pull request opens early.** Once the branch has its first meaningful commit (the approved
   API, say), Claude asks to open the draft pull request, so that CI's fast tier runs on every push. No
   issue is created for a feature request: the pull request, filled from the template, links to the relevant
   existing issues rather than repeating them. Claude asks whether it closes an issue, and if so writes
   `Closes #N` in its body, which closes the issue when the pull request merges into `main`.
4. **Implementing.**
   - A test that fails without the feature is written before it, or with it.
   - Code a device runs is built and its `[gpu]` tests run with CUDA on the local GPU, with the register
     and compile-time checks this file asks for. Without a GPU, the pull request's *Where to look* says so.
   - While the pull request is a draft, the quick performance look (one round, the probes the change can
     affect) runs after each change to the library or the probes.
   - The documentation, examples and performance cases the feature needs are part of the same pull request.
5. **Before the hand-over**, Claude reviews its own diff (correctness, simplicity, this file's conventions)
   before requesting `@claude review`, and then follows "Human review" below.

## Human review

A pull request is handed to the maintainer for review when all of these hold:
- **CI's full matrix passes on the final head**, `CI-passed` included (so the receipt check passes too).
  The draft tier is not enough: marking a PR ready starts the full run, so a hand-over waits for it.
- **The last `@claude review` on the final head has no blocking finding**, and each finding was fixed or
  answered.
- **The docs agree with the code** (the audit and the rules above), and **the PR body describes the final
  state**, with the performance summary and the *Where to look* section.

**Promote once.** A PR's full CI matrix runs when it leaves draft, and again on every push after that, so
a push after promotion costs a whole run. Claude therefore finishes everything while the PR is a draft
(where each push runs only the fast tier): the code, the docs audit, the `@claude review` rounds with their
fixes until they converge, and then the receipt. It promotes the PR once, at the end, and the full matrix
runs once. A fix that is
still needed after promotion (a CI failure, a reviewer's comment) goes in one push, never several.

**Marking it ready.** Claude marks a PR ready for review (`gh pr ready`) only when the maintainer asks for
it ("get it ready for human review"). Otherwise the PR stays a draft, and Claude reports that the other
conditions hold. Getting it ready always takes, in this order: the `@claude review` rounds until one has no
blocking finding (at most five; a fifth with a blocking finding goes to the maintainer), the receipt on the code
they converged on, promotion with its labels checked against the final state (see "Labels from the start"), and a
fully green full CI. A PR that is still a draft, or whose full CI run has not passed, has not been
handed over. The procedure, with the hand-over summary and the handling of a reviewer's comments, is the
`hand-over` skill (`.claude/skills/hand-over/SKILL.md`).

**The reviewer's comments.** Fix each in a new commit (never force-push over commits that were reviewed),
reply on its thread with what changed, and leave resolving the thread to the reviewer.

**Dropping an investigated feature.** When a prototype or a pull request is abandoned, its issue is closed as
*not planned*, with the `wontfix` label and a findings comment: what was tried, the measurements, why it was
dropped, and where the prototype lives (a branch, or "not kept"). A closed pull request gets the same comment, or
points to the issue's. The comment is written for someone who has not read the thread, so that a later request can
be judged against it instead of rediscovering it.

**Merging.** `main` requires linear history but not that a branch be up to date, so a PR whose full CI and receipt
passed on its own base merges without waiting for the others, and without rebasing, unless it conflicts with
`main`. Each receipt measures one PR against its own base, never two PRs together, which leaves two rules:
- **Combinations are compared once.** When code PRs built on the same base have merged without either being
  measured with the other (neither rebased onto the other), Claude asks for the quiet-machine go and runs
  `Scripts/run-performance.sh compare <their shared base> origin/main` once, and reports the verdict to the user
  like a PR's. Otherwise a slowdown of the two together becomes the base every later receipt starts from.
- **A red `main` stops the merges.** When CI on a push to `main` fails, or a combined comparison is red, nothing
  else merges until it is fixed or the user decides otherwise. GitHub does not enforce this; Claude does, and says
  so before advising a merge order.

**After the merge.** Claude takes no action on its own once a PR merges: the roadmap, the issues and the
branches are the maintainer's. It asks whether the branch's worktree should be removed (and removes it only
with explicit permission), and may ask whether to act on follow-ups.

## Releases

Not every pull request is released. The criteria, the versioning and the steps are in `ContributionGuidelines.rst`
("Releases"); the rules:
- **Claude proposes, the maintainer decides.** After a merge, Claude weighs the changes since the last tag
  (`git log $(git describe --tags --abbrev=0)..origin/main`) against the criteria and, when one is met, proposes a
  release with its version and why: a fix of a wrong result or a crash (patch, soon), a change `ebgstudio`'s users
  see, or a few library features gathered (minor). Docs, CI, tests, probes and internals alone never call for one.
- **Semantic versioning**, against the public C++ API and the `.ebg` files that already read: MAJOR for a break of
  either, MINOR for features, PATCH for fixes. A breaking change is named as such in its pull request's
  *Side-effects*, so that the release can be versioned from the pull requests.
- **Tagging and publishing are outward actions**: Claude tags, or publishes a draft, only when the maintainer asks
  for that release. The version is set in `CMakeLists.txt` by a pull request of its own (the release workflow
  refuses a tag that does not match); the tag goes on that pull request's merge commit, on a green `main`.
- **The notes** are drafted by Claude from the pull requests merged since the last tag (`gh pr list --state merged
  --search "merged:>DATE"`), grouped as *Breaking*, *New*, *Fixed* and *ebgstudio*, and put on the draft release
  (`gh release edit vX.Y.Z --notes-file ...`) for the maintainer to edit before publishing. No changelog file is kept.

## A few non-obvious things worth knowing

- **Precision is a compile-time parameter, not a runtime one.** Nearly everything is templated on
  a floating-point type `T`; the library itself has no notion of a "current" precision. Examples
  read `EBGEOMETRY_PRECISION` as a preprocessor define to pick `T` via `using T =
  EBGEOMETRY_PRECISION`. `float` support is real but was, until recently, completely untested —
  `Tests/InstantiateAll.cpp` and the `Examples-FloatPrecision` CI job now cover it.
- **Two runtime checks, one per job.** `EBGEOMETRY_REQUIRE(cond, "Class: format", args...)` is always
  on and guards what a caller controls, once per object built (constructor arguments, sizes, memory
  resources); `EBGEOMETRY_EXPECT(cond)` guards internal invariants and hot paths and is opt-in (below).
  The file readers never abort on a bad file: they throw `Parser::ParseError` (file, line, reason),
  including for meshes that cannot form a half-edge surface or that fold back onto themselves
  (`Soup::findTopologyDefect`/`findFoldedFeature`); holes are still allowed. A trailing
  `Parser::OnDefect::Warn` argument on every mesh-building `readInto*` and on
  `PolygonSoup::convertToDCEL`/`convertToTriangles` loads such a mesh with a
  warning instead (a face that visits a vertex twice still throws). Death tests for
  `REQUIRE` checks use `abortsWith()` from `Tests/TestDeath.hpp` and run in every build.
- **Device code needs no special compiler flags, and must stay that way.** Under `Source/`, never use
  `std::min`/`std::max`/`std::clamp`/`std::numeric_limits`/`std::array`; use `Math::min`/`max`/`clamp`/
  `Limits<T>` (`EBGeometry_Math.hpp`) and `Array<T, N>` (`EBGeometry_Array.hpp`). Inside an
  `EBGEOMETRY_HOST_DEVICE` function, call no `std::` function except device math (`std::sqrt`,
  `std::abs`, `std::isfinite`, ...). nvcc rejects the others without `--expt-relaxed-constexpr`, which
  users are not required to pass, and HIP accepts them, so only `Scripts/CheckDeviceMath.py` (a
  pre-commit hook and CI step) and the advisory CUDA lane catch a violation. A struct with default
  member initializers and no declared constructor gets an implicit default constructor that nvcc makes a
  constexpr host function, so a device-visible one (`PoolLocation`, `PODVector`) declares
  `EBGEOMETRY_HOST_DEVICE constexpr Name() noexcept {}` (not `= default`: nvcc ignores the annotation on a
  function defaulted where it is declared); the CUDA tests build with `-Werror all-warnings` to catch any
  such call. A host-device template calls a caller-supplied callable (a traversal callback, a visitor, a
  function to sample) only through `CallableDetail::call()` (`EBGeometry_GPU.hpp`), the one function nvcc's
  execution-space check is off for, so that a host lambda passed from host code does not warn.
- **Default K and W are 4, with one build-level exception.** `BVH::DefaultBranchingRatio<T>()`,
  `TriangleSoA::DefaultWidth<T>()` and `PointSoA::DefaultWidth<T>()` never read ISA macros, so a type
  spelled with them is identical in every translation unit and GPU compile pass. The exception is
  `EBGEOMETRY_HOST_TUNED_DEFAULTS`: in a host-only build that defines it for every translation unit,
  `TriangleSoA::DefaultWidth` returns `TriangleSoA::HostWidth` (K and the point width stay 4; widening
  them measured no faster). The headers `#error` on it in a CUDA/HIP translation unit (keyed on
  `EBGEOMETRY_CUDA`/`EBGEOMETRY_HIP`, never `EBGEOMETRY_DEVICE_COMPILE`), and the CMake option of the
  same name is ON for a top-level non-GPU build, so the `release`/`release-test` presets test with
  W = 8 for `float`. The ISA-tuned values (`BVH::HostBranchingRatio`, `TriangleSoA::HostWidth`,
  `PointSoA::HostWidth`) must never be used for a type device code also sees. See "Branching factor
  and SIMD width" in `ConfigurationOptions.rst` and `Examples/HostTuning`.
- **`EBGEOMETRY_EXPECT()` assertions are opt-in** (`EBGEOMETRY_ENABLE_ASSERTIONS`, ON in `debug`/
  `debug-san`, OFF in `release`/`release-test`) and are the primary way internal invariant
  violations (e.g. a dangling half-edge, a malformed mesh) surface during development; they compile
  to nothing in Release.
- **DCEL topology is index-based, not pointer-based.** Every cross-reference (edge→pair edge,
  edge→face, vertex→outgoing edge, face→half-edge, etc.) is a plain `uint32_t` index into the
  owning `DCEL::MeshT`'s own vertex/edge/face arrays, sentinel `UINT32_MAX` for "unset" — never a
  `weak_ptr`/`shared_ptr`. This is what makes `VertexT`/`EdgeT`/`FaceT` trivially copyable
  (`static_assert`-checked in their headers), a prerequisite for the GPU port's `memcpy`-based
  mirroring. Any member function that needs to resolve one of these indices back into an actual
  vertex/edge/face therefore takes the owning `MeshT` as an explicit parameter (e.g.
  `edge.getVertex(mesh)`, `face.signedDistance(point, mesh)`) — introducing a *new* back-reference
  field should follow the same pattern (an index member, resolved via an explicit mesh parameter),
  not a cached pointer, which would only be valid in the address space it was set in and would
  need re-patching after every host-to-device mirror.
- **`MeshSDF` holds its source `DCEL::MeshT` descriptor as well as the packed BVH, and owns no
  memory; the `Pool` is what must stay alive.** `MeshSDF` is a trivially copyable value type: its
  `MeshT` and its `PackedBVH` (of `uint32_t` face ids) are both descriptors resolving against the
  one `Pool` passed to the constructor. Every leaf test reads the face from the mesh, so the mesh is
  the only copy of the geometry (a flip or a reconcile-and-refit after the build is seen). Copying a `MeshSDF` copies descriptors, not data (use `deepCopy(Pool&)`
  for independent storage), and nothing is reference-counted, so the caller must keep the `Pool`
  alive for as long as the `MeshSDF` or any copy or `rebasedView()` of it is used (and, on a device,
  the mirrored pool too). The same holds for `FlatMeshSDF` (mesh only), `TriMeshSDF` (BVH only; its
  `TriangleAoSoA` leaves are self-contained), `PointCloudBVH`, `PointCloudHashGrid` and the BVH
  unions. Each of these is a handle: it derives from `PoolHandle` (the one `PoolLocation`), and
  its `Layout` (offsets only) is what nested storage holds, so a union stores a `TriMeshSDF` as
  `TriMeshSDF::Layout` and rebuilds it with its own location as it evaluates it. A similar wrapper
  should follow the same pattern: derive from `PoolHandle`, hold the layouts of its parts (never a
  second handle, which would carry a second location), offer `rebasedView()`/`deepCopy()`,
  `layout()` and a `(Layout, PoolLocation)` constructor, and document that its pool must outlive it.
- **Mesh elements and points carry no user metadata; an element's id is its index.** The DCEL
  classes, `Triangle`, the mesh SDFs, the parsers, `PointAoSoA` and the point clouds have no `Meta`
  template parameter. The readers number faces in file order (minus removed degenerate faces):
  `readSTL`/`readPLY`/`readOBJ`/`readVTK`/`readIntoPolygonSoup` return one cleaned `PolygonSoup`
  whose face i and vertex i are face i and vertex i of the mesh, with PLY/VTK properties remapped to
  match. `getClosestFace()` on all three mesh SDFs returns that id (device-callable), and
  `Triangle`/`TriangleAoSoA` carry the id of the face a triangle was cut from. A point's cloud index
  is its position in the positions array; `PointCloudBVH` and `PointCloudHashGrid` report it in one
  `PointCloud::Hit` (`EBGeometry_PointCloud.hpp`, with the shared `KBest` set and the brute-force
  references). Per-element user data lives in the caller's own array.
- **Header layout.** `EBGeometry_PackedBVH.hpp` is the only BVH header device code needs;
  `EBGeometry_TreeBVH.hpp` (`TreeBVH`, partitioners, `pack()`) and `EBGeometry_BVHBuild.hpp`
  (`PackedBVH`'s static builds: `build()`, `buildTopDown()`, `buildBottomUp()`,
  `buildClusterSAH()`, and the constructors behind `pack()`) are host-only and include each other;
  `EBGeometry_BVHRefit.hpp` holds `BVH::refit()` (a refit where the pool is, level by level on a
  device) and its opt-in `RefitSchedule`, and `EBGeometry_DCEL_Reconcile.hpp` holds `DCEL::reconcile()` (a
  reconcile of a moved mesh where the pool is) and its opt-in `ReconcileSchedule`. The blend operators and
  BVH unions are in `EBGeometry_Blend.hpp`/`EBGeometry_BVHUnion.hpp`, the host-only expression builder
  (`Expr`, `Union`, `Translate`, ...) in `EBGeometry_Expr.hpp`, the `Tape` that compiles and evaluates
  an expression in `EBGeometry_Tape.hpp` (with `Affine3T` in `EBGeometry_Affine.hpp`), the fused
  operations (`Fused::Union`, ...) in `EBGeometry_Fused.hpp`, `LeafRef` (the deciding leaf
  `closestLeaf()` returns) in `EBGeometry_LeafRef.hpp`, `SurfaceRef` (the drilled surface `closestSurface()`
  returns), the container and part protocols (`hasSurfaces`, `hasParts`) and `SurfaceHitT` in
  `EBGeometry_SurfaceRef.hpp` and `EBGeometry_Ray.hpp`, `FaceGroups` (a mesh file's named face groups) in
  `EBGeometry_FaceGroups.hpp`, each operation's arithmetic, shared by
  the tape and the fused operations, in `EBGeometry_CSGOps.hpp`, `EBGeometry_CSG.hpp` including all of
  them, and `operator<<` for `Vec3T`/`AABBT` in `EBGeometry_StreamOperators.hpp`. `EBGeometry_BVH.hpp`, `EBGeometry_CSG.hpp` and `EBGeometry.hpp`
  include the split headers, so older includes keep working.
- **Composition goes through the tape or the fused operations, and both must stay device-safe.**
  There is no `ImplicitFunction` or virtual CSG layer: shapes (`isShape<S>`: trivially copyable, with
  `signedDistance()` and `computeBoundingVolume()`) are composed into an `Expr` and compiled into a
  `Tape<T, UserPrimitives...>`, which stores one pool array per primitive type and dispatches on a
  type index; or, when the structure is fixed at compile time, with the `Fused::` functions into a
  `Fused::Node<Op, Operands...>`, itself a shape (a pool handle, following the wrapper rule below,
  when an operand lives in a pool). Both take each operation's arithmetic from `CSGOps`, so they give
  the same values (to rounding: the compiler may fuse multiply-adds differently in the two, so a
  Release build differs in the last bit): change an operation there, never in one of the two alone,
  and keep `TestFused`'s comparison with the tape passing. `CSGOps` works on a plain value or on a
  `CSGOps::Tagged` one (for the tape's `closestLeaf()`; a fused composition is one shape with one
  surface, a single leaf of a tape, and has none); keep each function's plain-`T` code written as it is,
  with the tagged handling in `if constexpr` branches or a `Tagged<T>` overload. An equivalent rewrite
  costs on both sides: of the plain Blur loop, a 16-evaluation float tape kernel went from 168 to 255
  registers; of `pairInsert()`/`pairBlend()` alone, GCC stopped inlining the float tape's primitive
  dispatch, and host tapes without a smooth union became up to 37% slower. After any change on the
  tape's path, compile a float kernel calling `signedDistance()` once and one calling it 16 times in a
  loop and check `ptxas -v` still reports the same registers as the base, and compare the sizes of the host
  evaluator's out-of-line functions (`nm -C -S` on `Performance/Tape/main.cpp` built `-O3
  -march=native`) with the base's: a function that newly appears or changes size there moves the
  receipt. If `Tape<T>::evaluateBody<0u, T>` itself changed size, the evaluator was laid out afresh, and
  the Tape cases move by several percent either way for that reason alone ("Reading the verdicts" in
  `PerformanceTesting.rst`): report such a move as a layout draw, not as the change's cost, and do not
  rearrange the evaluator to win the draw back. The verdict rules still apply. A shape type that is not
  built in (a BVH union, a mesh SDF with a non-default K, another tape, a user type) must be listed in
  `UserPrimitives`. The evaluator has no recursion: a
  sub-program call (Blur, Mollify, FiniteRepetition, BVH union operands) goes through the `evaluate<D>` call-depth
  template, bounded by `Tape::MaxCallDepth`, and the value/point stacks are fixed arrays; keep it
  that way (no recursion, function pointers or virtual calls), since the device evaluator builds on
  it. `evaluate<D>` and the pool-resident primitive dispatch (`evaluateHandle`) are
  `EBGEOMETRY_DEVICE_NOINLINE`: HIP inlines every device function, and `evaluate<D>` calls the level
  below from many places, so fully inlined the copies multiply with the depth (an optimized device
  compile of `TestTape` did not finish). Keep them out of line, and mark any new function called that
  way the same. What multiplies nothing is inlined, for speed on a device (#221): the body
  `evaluateBody<D>` into `evaluate<D>`, and into `signedDistance()` for a tape of call depth 0; and an
  analytic primitive into the level that reads it, except a built-in shape's heavy part. Every built-in shape
  is compiled into every level of every tape kernel, whatever shapes the tape holds, so a heavy part (an
  iterative root finding, a loop over faces or edges, a window search, heavy trigonometry: the ellipsoid's,
  the polygon prism's, the convex polyhedron's, the frame's, the quadric's, the superellipsoid's, the helix's
  and the lattice's) is `EBGEOMETRY_DEVICE_NOINLINE`, inlined on the host. Inlined, they made the GPU build of
  ebgstudio 852 s instead of 123 s (#361). A new built-in shape keeps its inline part cheap and puts its heavy
  part out of line the same way, and the `tape-change-check` skill's compile-cost step measures it; moving
  every shape out of line was measured slower (#361: a traced double mesh shell in a tape +8-11%). On the
  host, the primitive dispatch is split at `Tape::DispatchSplit` (`dispatchRest()`, `EBGEOMETRY_HOST_NOINLINE`),
  and the ray program's two leaf dispatches at the same index (`rayLeafRest()`, `leafHitRest()`): without the
  split, unrelated code added to the tape's headers (the ray program compiler, #237) made GCC keep double's
  whole dispatch out of `evaluateBody<0>`, and double tapes ran up to 28% slower, and #361's new ray forms
  made GCC lay the ray leaf chain out afresh in the renderer's loop. A new operation needs an `ExprDetail::Kind`,
  its box and distance-quality rule in the builder, its arithmetic in `CSGOps`, clauses in
  `TapeDetail::Op` and a case in `Tape::evaluateBody`, and a `Fused::` operation and function; a ray
  marches it unless it is also given span arithmetic (`EBGeometry_RaySpans.hpp`), a `RayOp` in the
  tape's ray program and a fused ray form (`EBGeometry_CSGRayForms.hpp`).
- **Tape code that only some expressions need is a tape feature, compiled out of every other tape.** On a
  device, ptxas allocates registers over all the code a kernel can reach, run or not: exact offsets (#248),
  reached from the tape's ray code behind a flag no plain tape sets, slowed plain float `firstHit` kernels by
  10-16%. So such code is a `TapeFeature::` tag (derived from `TapeFeature::Tag`) that a tape compiles only
  when listed, `Tape<T, TapeFeature::ExactOffsets, MyShape>`. The rules (the `TapeFeature` comment in
  `EBGeometry_Tape.hpp`):
  without the feature the compiler emits what it did before (the general path, e.g. a `Marched` clause), so
  the object is the same; a feature may change which region a point near an interface belongs to
  (`TapeFeature::Weld` gives a gap thinner than the interface tolerance to one of the two regions), never the
  object's value or solid (`signedDistance()` is the same with or without it); every place the evaluator
  reaches the feature's code is inside `if constexpr
  (hasFeature<F>)`, never only a run-time flag test; a plain `Tape<T>` must compile exactly the base's code
  (ptxas registers/stack of the float tape kernels including `firstHit`, host `nm -C -S`, no change in the
  receipt's tape cases); tests and probes use a tape that lists it, plus one test of a tape without it. A
  new exact ray form for an operation (a smooth union, an offset of a composition) is a feature.
- **Ray code reaches a shape through a few out-of-line helpers on a device.** `RayDetail::valueAt()`,
  `primitiveOf()`, `gradientNormal()`, `march()` and `shapeHit()` (`EBGeometry_RayImplem.hpp`,
  `EBGeometry_RaySpans.hpp`), and in the renderer `Shader::trace()` and `Sectioned::shapeHit()`/
  `shapeDistance()`, are `EBGEOMETRY_DEVICE_NOINLINE` (nothing on the host); `valueAt()` only for a shape
  in a pool or a fused node (`RayDetail::CalledOutOfLine`), inlining an analytic leaf's value, which made
  the tape's span tracing twice as fast on a device (inlining a leaf's trace too slowed a fused scene by
  up to 35%: measure both kinds of composition). Inlined, every call site
  copied a shape's whole distance or trace: one `march()` held about thirty copies of a mesh's distance,
  ptxas took 8 minutes and 13 GB on `TestRay` (75 s and 2.9 GB out of line), and a Debug CUDA
  `TestRender` did not finish in 6 hours. New ray code calls a shape through these helpers, never
  `signedDistance()` or `firstHit()` directly at several sites, and marks any new helper called that way
  the same. Span-list code takes a shape's first crossing from `RayDetail::spanHit()`, which marches a shape without
  a ray form with `march()`'s `a_resolve` false (a span end keeps no normal or primitive, so they are not
  computed); keep that a run-time flag: as a template parameter it made a second copy of the march per shape
  type, and marched tapes holding a mesh ran 13-54% slower on a device. A shape with a ray form goes through
  `shapeHit()` only: a second call into the march for it made traced double mesh shells 8% slower on a device. After a change to device ray or render code, time ptxas on the changed target (Debug, so
  with assertions, which multiply its cost), not only the run.
- **Sign convention: negative inside, positive outside, everywhere in EBGeometry.** Every shape, mesh
  SDF, union and tape keeps it. Code that needs the opposite sign (an EB code that reads negative as
  fluid) flips it itself, in its own adapter (`return -tape.signedDistance(p);`); never put a
  `Complement` into an EBGeometry expression to suit the consumer.
- **Windows (MSVC and MinGW-w64) is built and tested in CI** (`Windows-MSVC`, `Windows-MinGW`, full tier; see
  "Windows" in `Building.rst`). Never name an identifier `near` or `far` (nor `min` or `max`) in `Source/` or
  `Studio/`: `<windows.h>`, which the studio's file dialogs include, defines them as macros. Open a file the library or
  the studio writes in binary mode, so it has LF line endings everywhere, and keep test names ASCII (ctest's filter on
  Windows does not match other characters). A test reaches the operating system (the process id, stderr's
  descriptor) through `Tests/TestPlatform.hpp`; on Windows, `TestDeath.hpp` runs a death test in the test's own
  process (no `fork()`), and `exitsCleanly()` does not exist there. With MSVC, `EBGEOMETRY_SIMD=sse41` is a configure
  error (no MSVC level defines `__SSE4_1__`).
- **Every CMake preset gets its own `build/<preset-name>/` directory** (see `CMakePresets.json`'s
  `binaryDir`) specifically so switching presets can't silently reuse a stale `CMakeCache.txt` from
  a different configuration.
- **`TriMeshSDF` fan-triangulates polygon faces**; `MeshSDF`/`FlatMeshSDF` use the (planar, convex)
  polygon faces directly. Fan triangulation of a planar convex face gives the same signed distance.
  The file readers remove zero-area faces and repair the T-junctions they fill
  (`Soup::removeDegeneratePolygons`); `Tests/data/tetrahedron_sliver.stl` and `cube_quads.obj` cover
  both.
