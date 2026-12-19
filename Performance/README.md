<!--
SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>

SPDX-License-Identifier: BSD-3-Clause
-->

Performance
===========

Programs that measure what EBGeometry costs, so that every change can be compared with its base on the
same machine: `Examples/` shows how to use the library, `Tests/` checks that it is correct, and this
folder measures it. The full description is the *Performance testing* page of the user documentation
(`Docs/Sphinx/source/PerformanceTesting.rst`).

| Folder        | What it measures                                                |
|---------------|-----------------------------------------------------------------|
| `PointCloud/` | `PointCloudBVH` and `PointCloudHashGrid`: builds, k-NN, queries |
| `PointCloudBVHBuild/` | `PointCloudBVH`'s `build()` and `rebuild()` where its pool is: in place on the host, and in device memory |
| `PointCloudHashGridBuild/` | `PointCloudHashGrid`'s `build()` and `rebuild()` where its pool is: in place on the host, and in device memory |
| `SphereCloudBVH/` | `SphereCloudBVH`: its build and rebuild (in place on the host, and in device memory), and the closest sphere |
| `SphereContacts/` | `SphereCloudBVH::forEachContact()`: every particle's contacts and contact force, on the host and on a device |
| `SphereCloudRays/` | `SphereCloudBVH`'s ray form: rays through the cloud, and through a box with the cloud cut out of it, fused and in a tape, on the host and on a device |
| `Mesh/`       | `TriMeshSDF` and `MeshSDF`: builds, refits, signed distances    |
| `MeshIngest/` | Reading a mesh file: the armadillo read into a cleaned `PolygonSoup`, a DCEL mesh and triangles, and cleaning a soup alone |
| `MeshReconcile/` | Reconciling a moved DCEL mesh: `MeshT::reconcile()`, and `DCEL::reconcile()` where its pool is, in host loops and in device memory |
| `BVH/`        | `PackedBVH::traverse()` itself: rays and points through a BVH of the mesh's triangle boxes |
| `BVHRefit/`   | `BVH::refit()` where its pool is: the host's sweep, and a launch per tree level in device memory |
| `BVHUnion/`   | `BVHUnion` of spheres, diagonal capsules, random cylinders      |
| `BVHUnionMixed/` | `BVHUnion` of the three types at once, interleaved          |
| `Shapes/`     | The analytic shapes `EllipsoidSDF` to `WedgeSDF`: each one's signed distance, and rays through a fused union of the six with closed-form ray forms, on the host and on a device |
| `Profiles/` | Profiles turned and extruded (`ProfileSDF`): a nozzle of straight edges, an arc and Bezier curves, its signed distance and its rays' first crossings, on the host and on a device |
| `ShapeFamilies/` | The shape families: a regular solid and a pyramid, the box frame, the quadrics, the superellipsoid, solid angle, vesica, helix and a lattice, each one's signed distance, and rays through a fused union of those with closed-form ray forms, on the host and on a device |
| `TapeBVHUnion/` | A `Tape`'s union of 64 shapes under maps, through a BVH (`Accelerate::BVH`) and as written |
| `Tape/`       | `Tape` signed distance (CSG, smooth, BVH union) against a hand-written solid |
| `Fused/`      | Fused CSG compositions (the Tape probe's solids, a drilled mesh fused and through a tape) |
| `Ray/`        | Ray queries: a `TriMeshSDF` (`firstHit()`, a hand-written walk, `intersects()`), a `MeshSDF`, and the CSG solid traced, fused and through a tape |
| `RayCSG/`     | Ray tracing a composition from its parts' spans: a scene of 50 solids less 10, fused and through a tape, traced and marched; a crowd of 4,096 balls through a tape |
| `RayShell/`   | Ray tracing a difference of a shell and a box: a shell around the armadillo with a corner cut away, through a tape (traced and marched) and fused |
| `RayParticles/` | Particles colliding with a boundary, one short step each: the armadillo's shell through a tape (traced and marched) and fused, the solid armadillo, and a box's shell |
| `Render/`     | One frame of the renderer (shadows, ambient occlusion) of the CSG solid through a tape (also with an orthographic camera) and of the armadillo as a `TriMeshSDF` |
| `RenderSection/` | One frame of the renderer of an assembly of 48 regions as a view of regions, cut by the section plane (contours, fill, shadows, ambient occlusion) |
| `MeshCSG/`    | A mesh standing on a table, joined by a plain union through a tape and by a smooth union through a tape and fused: rays and renderer frames |
| `RayCrossing/` | `firstCrossing()`, the first crossing without its normal, against `firstHit()`: a mesh, a CSG tape, and tapes holding a mesh (drilled, traced; smoothly joined to a ball, marched) |
| `MeshClosestPoint/` | The mesh SDFs' `closestPoint()` and `gradient()` (TriMeshSDF, MeshSDF), against `signedDistance()` |
| `ClosestPrimitive/` | A tape's `closestLeaf()`, the deciding leaf (CSG, a scene of fused parts, a drilled mesh) |
| `ClosestSurface/` | A tape's `closestSurface()` at a cloud of spheres: the sphere as a `SphereCloudBVH`'s part or as a `BVHUnion`'s member, against `closestLeaf()` |
| `SurfaceParts/` | A tape's surfaces with their parts and labels: `closestSurface()` on a union of boxes and on a mesh labeled by face groups, and `firstSurface()` at that mesh, against `closestLeaf()` and `firstHit()` |
| `Regions/`    | A tape's regions: `region()`, every region's function in one pass (`regionDistances()`, against asking region by region) and a domain's label functions, for a matrix holding 32 two-layer particles; rays at a one-region assembly, `firstRegionChange()` against `firstHit()` |
| `Weld/`       | A tape that welds its regions (`TapeFeature::Weld`): `region()` and `regionDistances()` at random points of the Regions probe's particles (the feature's cost where it does nothing), and `region()`, `closestSurface()` and the region changes along rays through a stack of blocks with hair-thin gaps (where every query reaches a weld) |
| `WeldedUnion/` | Welded unions (`WeldedUnion()`, `Fused::WeldedUnion()`) of a stack of blocks whose hair-thin gaps the weld closes: values near the gaps (where every query welds) and at random points (where almost none does), in a tape through a BVH, as written and fused, and first crossings along rays across the closed gaps (marched) |
| `Domain/`     | A domain with many subdomains and surface groups (a matrix and 32 shells each its own subdomain, 33 selectors in 8 surface groups): every label's function at a point, a point's label, and a surface's group |
| `DomainObject/` | A domain compiled on its own (`regionNeighborhood()`) against the whole object: an assembly of 216 balls in air, a domain in one ball; its functions and a point's label on both tapes |
| `ConnectedComponents/` | `connectedComponents()` of every region of a box of air holding 27 hollow shells, at two resolutions (1/64 and 1/128 of the box) |
| `MeshTape/`   | A mesh in a tape against the mesh alone: the armadillo as a `TriMeshSDF`, as a `Tape` holding only it, and as a `RegionView` of that tape; `firstHit()`, `firstCrossing()` and a renderer frame on each |
| `QueryOrder/` | Queries in Morton order: `GPU::mortonOrder()` where its pool is, and a mesh's distances at random points as drawn and in their Morton order (the ordered `GPU::transform()`), on the host and on a device |
| `EBGrid/`    | An embedded-boundary workload: a mesh's distances (`TriMeshSDF`, `MeshSDF`) at the cell centers of a grid of boxes around it, box by box and cell by cell, in Morton order and shuffled, on the host and on a device |
| `LaunchTuning/` | `GPU::transform()`'s launch settings (block size, minimum resident threads) on a mesh distance, a tape's rays and a point cloud; device only |
| `Common/`     | the harness every probe includes (`PerfHarness.hpp` includes it all) |
| `Tools/`      | `PerfCompare`, which compares two sets of results; `BuildCost`, the compiler launcher that records what each compile costs, and `BuildCompare`, which compares two builds' costs |

Each probe holds many cases, named `component/input/operation/precision/side`. A host build runs the
`host` cases, on one core; a CUDA or HIP build runs only the `hostdevice` pairs: every device query with
the same inputs on both sides, the host side on every hardware thread but one (OpenMP), giving each side's time, the
device's speedup and whether the answers agree. A case that names another computing the same answers
(`Case::relativeTo()`: each `Fused` case names its tape counterpart) gets the ratio of their times in its
note, e.g. `tape/fused 2.78x`. The *Performance testing* page lists every case family with its
input and size; `--list` prints the exact names.

Run them
--------

From the repository root, through one script (needs only CMake, git and a compiler; `--help` lists
every option):

```bash
Scripts/run-performance.sh                          # build if needed, run every host case
Scripts/run-performance.sh 'PointCloudBVH/*'        # a subset: one or more globs
Scripts/run-performance.sh list                     # the case names
Scripts/run-performance.sh --gpu cuda --gpu-arch 86 --cuda-compiler /path/to/nvcc   # the host/device pairs
Scripts/run-performance.sh compare origin/<base>    # this tree against the base (about 8 minutes)
Scripts/run-performance.sh compare origin/<base> 'PointCloud*' --rounds 1   # times only, while developing
Scripts/run-performance.sh compare origin/<base> --smoke   # a quick check: both build, every case runs
Scripts/run-performance.sh compare origin/<base> --record  # a pull request's receipt, for CI (commit it)
```

`<base>` is the branch the pull request targets.

A run prints a table per probe and saves the results to `build/performance/results/`. A comparison
builds both sides from their own `Performance/`, runs every case in a fresh process, alternating between
the sides, and prints the comparison (also written to `build/performance/compare/report.md`) with the
command to repeat it. A probe that compiled to the same code on both sides is not run (`--no-skip` runs
it), and a side built before with the same code and settings is taken from `build/performance/cache`
(`--no-cache` builds it again). A case is **minor** at 3% slower and **MAJOR** at 10% slower, in both cases only
outside the 95% confidence interval over the runs (fresh processes; at least two per side). The defaults,
2 rounds of 3 repetitions, are the least that gives a verdict; a flagged case then runs 8 more rounds
(`--confirm-rounds`) and is judged on all of them, and `--rounds 1` shows times without a verdict.

CI times nothing. It checks the pull request's performance receipt, `receipts/<branch>-<fingerprint>.md`:
the result of the comparison above with `--record` (a host section, and a device section with `--gpu`),
committed with the pull request, once the pull request is ready for review (a draft is not checked). Every
section must have measured the pull request's code, against the base it is built on, and be green or
accepted (`CheckReceipt.cmake`, `Receipt.cmake`).

CUDA 12.0's nvcc cannot compile the library; name a newer one with `--cuda-compiler`. `ctest --preset
perf` runs every case at its `--smoke` size (checks that they run, times nothing).
