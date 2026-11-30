<!--
SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>

SPDX-License-Identifier: BSD-3-Clause
-->

<!-- Written by Scripts/run-performance.sh compare --record and checked by CI (Performance/CheckReceipt.cmake).
     Commit it with the pull request. Do not edit it, except to accept a yellow or red verdict: replace the
     "-" after "Accepted:" under that section's heading with the reason; git history records who did.
     See Docs/Sphinx/source/PerformanceTesting.rst. -->

# Performance receipt

<!-- BEGIN receipt host -->
<!--receipt
version: 3
side: host
verdict: green
base: e097677d
base-fingerprint: 83b480370336449762626a63e3d1f236d503aaed
head: dd013180
head-fingerprint: 27a159e89829948c62aae0ff4d39ff78e0f79820
cases: 36
rounds: 2
reps: 3
date: 2026-11-30
-->

## Host comparison: green

**Accepted:** -

`dd013180` against `e097677d` (e097677dd07722860bea36a32ffeb9963f117d19), 2026-11-30.

**VERDICT: no regression (0 major, 0 minor across 36 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 36 cases

- base: e097677d (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: dd013180 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 26.3 ms | 26.3 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.7 ms | 15.6 ms | -1.0% | [-2.2%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 324 ms | 322 ms | -0.6% | [-2.2%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 238 ms | 238 ms | +0.2% | [-2.4%, +2.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 92.6 ms | 92.8 ms | +0.2% | [-4.0%, +4.7%] | +0.0% | ~ | tape/fused 3.47x |
| `MeshCSG/smooth-fused/frame/float/host` | 83.4 ms | 84.0 ms | +0.7% | [-3.4%, +5.1%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshCSG/union-tape/firstHit/double/host` | 31.6 ms | 30.0 ms | -5.1% | [-12.1%, +3.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.5 ms | 17.5 ms | -0.0% | [-3.8%, +3.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 374 ms | 373 ms | -0.2% | [-2.1%, +1.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 251 ms | 252 ms | +0.1% | [-3.3%, +3.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 99.8 ms | 99.9 ms | +0.1% | [-3.7%, +4.1%] | +0.0% | ~ | tape/fused 3.73x |
| `MeshCSG/smooth-fused/frame/double/host` | 90.2 ms | 88.9 ms | -1.5% | [-4.3%, +1.4%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 50.2 ms | 50.0 ms | -0.5% | [-3.4%, +2.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 49.7 ms | 49.7 ms | +0.0% | [-3.8%, +4.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 20.0 ms | 20.3 ms | +1.5% | [-1.5%, +4.5%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 82.4 ms | 83.6 ms | +1.5% | [-1.6%, +4.7%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 51.2 ms | 51.6 ms | +0.6% | [-2.5%, +3.8%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/float/host` | 25.6 ms | 25.5 ms | -0.2% | [-3.6%, +3.3%] | +0.0% | ~ | mesh/tape 0.79x |
| `MeshTape/view/firstHit/float/host` | 85.3 ms | 85.4 ms | +0.2% | [-3.6%, +4.2%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.9 ms | 26.9 ms | -0.2% | [-3.0%, +2.7%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 54.4 ms | 55.0 ms | +1.2% | [-2.6%, +5.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 54.9 ms | 55.5 ms | +1.1% | [-4.6%, +7.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 21.2 ms | 21.0 ms | -1.1% | [-3.7%, +1.5%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 90.0 ms | 89.4 ms | -0.7% | [-3.7%, +2.4%] | +0.0% | ~ | mesh/tape 0.62x |
| `MeshTape/tape/firstCrossing/double/host` | 56.2 ms | 56.8 ms | +1.1% | [+0.1%, +7.7%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/double/host` | 27.0 ms | 27.3 ms | +1.2% | [-0.1%, +2.6%] | +0.0% | ~ | mesh/tape 0.77x |
| `MeshTape/view/firstHit/double/host` | 91.2 ms | 91.6 ms | +0.5% | [-0.2%, +1.2%] | +0.0% | ~ | mesh/view 0.60x |
| `MeshTape/view/frame/double/host` | 30.3 ms | 29.9 ms | -1.2% | [-3.6%, +1.4%] | +0.0% | ~ | mesh/view 0.70x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.2 ms | +0.8% | [-0.3%, +1.9%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.0 ms | -0.3% | [-0.4%, -0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.6 ms | 19.8 ms | +0.7% | [-1.0%, +2.4%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.1 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.0 ms | 13.9 ms | -0.6% | [-1.4%, +0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.7 ms | 20.5 ms | -1.0% | [-2.8%, +0.7%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | - | - | - | - | - | new |  |
| `RenderSection/assembly/frame-section/double/host` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 847.6 s → 1419.4 s (+67.5%), the largest peak 1621 MB → 1620 MB; 38 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 16.6 s | +71.5% | 606 MB | 607 MB | +0.0% | **MAJOR** |
| `BVHRefit` | 4.4 s | 7.3 s | +67.6% | 518 MB | 518 MB | +0.1% | **MAJOR** |
| `BVHUnion` | 19.4 s | 32.4 s | +67.4% | 963 MB | 964 MB | +0.0% | **MAJOR** |
| `BVHUnionMixed` | 7.7 s | 13.0 s | +68.5% | 584 MB | 585 MB | +0.1% | **MAJOR** |
| `ClosestPrimitive` | 32.9 s | 54.4 s | +65.2% | 1314 MB | 1314 MB | -0.0% | **MAJOR** |
| `ClosestSurface` | 29.9 s | 49.8 s | +66.6% | 1340 MB | 1340 MB | -0.0% | **MAJOR** |
| `ConnectedComponents` | 16.6 s | 27.5 s | +65.4% | 878 MB | 878 MB | -0.0% | **MAJOR** |
| `Domain` | 19.5 s | 32.8 s | +68.3% | 1024 MB | 1024 MB | +0.0% | **MAJOR** |
| `DomainObject` | 17.3 s | 28.6 s | +65.4% | 914 MB | 913 MB | -0.1% | **MAJOR** |
| `EBGrid` | 15.1 s | 24.7 s | +63.1% | 824 MB | 823 MB | -0.1% | **MAJOR** |
| `Fused` | 26.2 s | 43.3 s | +64.9% | 1274 MB | 1274 MB | -0.0% | **MAJOR** |
| `LaunchTuning` | 39.9 s | 65.9 s | +65.0% | 1320 MB | 1319 MB | -0.0% | **MAJOR** |
| `Mesh` | 16.2 s | 26.6 s | +64.1% | 827 MB | 827 MB | -0.0% | **MAJOR** |
| `MeshCSG` | 42.8 s | 69.3 s | +62.0% | 1320 MB | 1320 MB | -0.0% | **MAJOR** |
| `MeshClosestPoint` | 14.6 s | 23.9 s | +63.1% | 825 MB | 825 MB | +0.0% | **MAJOR** |
| `MeshIngest` | 7.4 s | 12.1 s | +63.9% | 608 MB | 608 MB | +0.0% | **MAJOR** |
| `MeshReconcile` | 7.1 s | 11.5 s | +62.6% | 624 MB | 624 MB | -0.0% | **MAJOR** |
| `MeshTape` | 45.0 s | 73.6 s | +63.6% | 1350 MB | 1351 MB | +0.1% | **MAJOR** |
| `PointCloud` | 7.6 s | 12.3 s | +62.5% | 587 MB | 587 MB | +0.0% | **MAJOR** |
| `PointCloudBVHBuild` | 4.0 s | 6.5 s | +62.2% | 483 MB | 482 MB | -0.1% | **MAJOR** |
| `PointCloudHashGridBuild` | 3.3 s | 5.4 s | +62.3% | 457 MB | 457 MB | -0.1% | **MAJOR** |
| `QueryOrder` | 11.6 s | 19.3 s | +66.5% | 733 MB | 733 MB | -0.0% | **MAJOR** |
| `Ray` | 38.6 s | 63.6 s | +64.6% | 1327 MB | 1326 MB | -0.0% | **MAJOR** |
| `RayCSG` | 34.6 s | 58.2 s | +68.4% | 1259 MB | 1259 MB | -0.0% | **MAJOR** |
| `RayCrossing` | 48.5 s | 82.1 s | +69.4% | 1470 MB | 1470 MB | -0.0% | **MAJOR** |
| `RayParticles` | 53.0 s | 87.1 s | +64.4% | 1491 MB | 1490 MB | -0.1% | **MAJOR** |
| `RayShell` | 40.2 s | 67.4 s | +67.7% | 1316 MB | 1315 MB | -0.0% | **MAJOR** |
| `Regions` | 32.4 s | 54.3 s | +67.7% | 1263 MB | 1262 MB | -0.0% | **MAJOR** |
| `Render` | 38.8 s | 66.0 s | +70.1% | 1317 MB | 1318 MB | +0.1% | **MAJOR** |
| `RenderSection` | - | 53.2 s | | - | 1231 MB | | new |
| `ShapeFamilies` | 8.7 s | 14.6 s | +67.1% | 586 MB | 586 MB | +0.0% | **MAJOR** |
| `Shapes` | 9.0 s | 15.0 s | +66.9% | 586 MB | 585 MB | -0.1% | **MAJOR** |
| `SphereCloudBVH` | 5.0 s | 8.4 s | +69.9% | 535 MB | 535 MB | -0.1% | **MAJOR** |
| `SphereCloudRays` | 30.4 s | 52.4 s | +72.1% | 1229 MB | 1229 MB | -0.0% | **MAJOR** |
| `SphereContacts` | 4.4 s | 7.6 s | +75.0% | 501 MB | 501 MB | -0.0% | **MAJOR** |
| `SurfaceParts` | 43.7 s | 77.7 s | +77.7% | 1621 MB | 1620 MB | -0.0% | **MAJOR** |
| `Tape` | 17.9 s | 30.5 s | +70.8% | 962 MB | 962 MB | -0.1% | **MAJOR** |
| `TapeBVHUnion` | 15.9 s | 27.5 s | +72.6% | 850 MB | 850 MB | -0.0% | **MAJOR** |
| `Weld` | 28.4 s | 50.3 s | +76.9% | 1239 MB | 1238 MB | -0.0% | **MAJOR** |
| **all, in both** | 847.6 s | 1419.4 s | +67.5% | 1621 MB | 1620 MB | -0.0% | **MAJOR** |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (2 cases): MeshTape/tape/firstCrossing/double/host, Render/mesh/frame/float/host

These probes compiled to the same code on both sides and were not run (332 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

The probes differ between the sides (each side ran its own): Performance/RenderSection/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: e097677d
base-fingerprint: 83b480370336449762626a63e3d1f236d503aaed
head: dd013180
head-fingerprint: 27a159e89829948c62aae0ff4d39ff78e0f79820
cases: 42
rounds: 2
reps: 3
date: 2026-11-30
-->

## Device comparison (CUDA): green

**Accepted:** -

`dd013180` against `e097677d` (e097677dd07722860bea36a32ffeb9963f117d19), 2026-11-30.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 42 cases

- base: e097677d (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: dd013180 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.04 ms | -0.6% | [-1.3%, +0.2%] | - | ~ | device 5.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.48 ms | +0.8% | [+0.1%, +1.5%] | - | ~ | device 4.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.18 ms | 6.21 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 4.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.0 ms | 64.8 ms | +1.3% | [+0.3%, +2.2%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 95.0 ms | 95.0 ms | -0.0% | [-1.1%, +1.0%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 237 ms | -0.9% | [-3.9%, +2.2%] | - | ~ | device 3.5x faster than the host (was 3.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.5 ms | 24.8 ms | +1.0% | [+0.8%, +1.2%] | - | ~ | device 2.0x faster than the host; tape/fused 2.61x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 26.8 ms | -0.2% | [-1.7%, +1.2%] | - | ~ | device 2.2x faster than the host; tape/fused 3.55x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.7 ms | 65.5 ms | -0.4% | [-1.5%, +0.8%] | - | ~ | device 4.1x faster than the host (was 4.4x); tape/fused 3.63x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.3 ms | 21.6 ms | +1.2% | [-2.8%, +5.3%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.6 ms | 38.7 ms | -2.3% | [-5.1%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.3 ms | 41.3 ms | -2.3% | [-3.4%, -1.2%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 541 ms | 510 ms | -5.8% | [-11.9%, +0.6%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 838 ms | 848 ms | +1.1% | [-0.3%, +2.6%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.93 s | 1.92 s | -0.4% | [-1.2%, +0.4%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 205 ms | 204 ms | -0.3% | [-3.6%, +3.1%] | - | ~ | device 0.2x faster than the host; tape/fused 2.50x (was 2.64x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 306 ms | 299 ms | -2.3% | [-4.8%, +0.2%] | - | ~ | device 0.2x faster than the host; tape/fused 2.84x (was 2.74x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 558 ms | 555 ms | -0.5% | [-1.6%, +0.5%] | - | ~ | device 0.5x faster than the host; tape/fused 3.47x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.31 ms | -0.6% | [-1.4%, +0.3%] | - | ~ | device 15.8x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.31 ms | +0.7% | [-0.1%, +1.5%] | - | ~ | device 15.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.13 ms | -0.5% | [-0.8%, -0.2%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.52 ms | 3.52 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 7.7x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.45 ms | 4.47 ms | +0.5% | [-0.2%, +1.1%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.48x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.75 ms | 3.75 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 9.7x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.74 ms | 5.74 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.2 ms | 30.2 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.2 ms | 30.3 ms | +0.2% | [-0.3%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.9 ms | 25.9 ms | +0.0% | [-0.7%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.4 ms | 43.4 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.5 ms | 30.6 ms | +0.5% | [+0.1%, +0.8%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 33.2 ms | 33.1 ms | -0.4% | [-0.8%, -0.1%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.5 ms | 43.3 ms | -0.4% | [-1.1%, +0.2%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.1 ms | 35.8 ms | -0.8% | [-1.4%, -0.1%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.46 ms | 2.46 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.45 ms | 2.45 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.9x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.14 ms | 2.13 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 7.9x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.67 ms | 5.67 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.67 ms | 5.65 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.7 ms | 25.8 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | - | - | - | - | - | new |  |
| `RenderSection/assembly/frame-section/double/hostdevice` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5094.8 s → 6017.7 s (+18.1%), the largest peak 5377 MB → 5393 MB; 17 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 14.1 s | -0.6% | 636 MB | 637 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.4 s | -2.8% | 538 MB | 538 MB | +0.0% | ~ |
| `BVHUnion` | 26.9 s | 26.2 s | -2.6% | 1059 MB | 1060 MB | +0.0% | ~ |
| `BVHUnionMixed` | 12.0 s | 11.8 s | -1.8% | 654 MB | 654 MB | -0.0% | ~ |
| `ClosestPrimitive` | 115.2 s | 110.5 s | -4.1% | 1548 MB | 1548 MB | -0.0% | ~ |
| `ClosestSurface` | 146.2 s | 144.3 s | -1.3% | 1424 MB | 1425 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.8 s | 22.7 s | -0.2% | 1050 MB | 1050 MB | -0.0% | ~ |
| `Domain` | 57.1 s | 54.8 s | -4.0% | 1125 MB | 1125 MB | +0.0% | ~ |
| `DomainObject` | 54.0 s | 52.5 s | -2.7% | 1058 MB | 1058 MB | +0.0% | ~ |
| `EBGrid` | 20.6 s | 20.9 s | +1.3% | 784 MB | 784 MB | -0.0% | ~ |
| `Fused` | 54.5 s | 53.8 s | -1.1% | 1278 MB | 1278 MB | +0.0% | ~ |
| `LaunchTuning` | 465.8 s | 525.2 s | +12.8% | 3081 MB | 3082 MB | +0.0% | **minor** |
| `Mesh` | 22.9 s | 22.2 s | -3.2% | 842 MB | 841 MB | -0.0% | ~ |
| `MeshCSG` | 372.4 s | 415.5 s | +11.6% | 4936 MB | 4936 MB | -0.0% | **minor** |
| `MeshClosestPoint` | 20.3 s | 19.6 s | -3.3% | 794 MB | 794 MB | +0.0% | ~ |
| `MeshIngest` | 11.3 s | 11.3 s | -0.2% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshReconcile` | 10.9 s | 10.7 s | -1.6% | 545 MB | 545 MB | +0.0% | ~ |
| `MeshTape` | 683.3 s | 836.5 s | +22.4% | 5377 MB | 5393 MB | +0.3% | **minor** |
| `PointCloud` | 13.3 s | 13.5 s | +1.0% | 598 MB | 598 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.7 s | 7.6 s | -0.4% | 538 MB | 538 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 6.9 s | 6.9 s | +0.1% | 538 MB | 538 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.9 s | +0.4% | 725 MB | 725 MB | +0.0% | ~ |
| `Ray` | 171.6 s | 174.4 s | +1.6% | 3003 MB | 3003 MB | -0.0% | ~ |
| `RayCSG` | 202.0 s | 209.2 s | +3.5% | 3266 MB | 3266 MB | -0.0% | ~ |
| `RayCrossing` | 405.5 s | 461.0 s | +13.7% | 3256 MB | 3256 MB | -0.0% | **minor** |
| `RayParticles` | 430.4 s | 503.8 s | +17.1% | 4711 MB | 4710 MB | -0.0% | **minor** |
| `RayShell` | 251.5 s | 304.2 s | +21.0% | 4478 MB | 4478 MB | -0.0% | **minor** |
| `Regions` | 328.3 s | 400.8 s | +22.1% | 3344 MB | 3344 MB | -0.0% | **minor** |
| `Render` | 243.8 s | 308.1 s | +26.4% | 4746 MB | 4745 MB | -0.0% | **MAJOR** |
| `RenderSection` | - | 350.2 s | | - | 5155 MB | | new |
| `ShapeFamilies` | 25.0 s | 37.9 s | +51.3% | 605 MB | 605 MB | +0.0% | **MAJOR** |
| `Shapes` | 26.5 s | 35.0 s | +31.8% | 619 MB | 618 MB | -0.1% | **MAJOR** |
| `SphereCloudBVH` | 10.1 s | 13.7 s | +36.1% | 538 MB | 538 MB | +0.0% | **MAJOR** |
| `SphereCloudRays` | 161.8 s | 223.2 s | +37.9% | 3257 MB | 3256 MB | -0.0% | **MAJOR** |
| `SphereContacts` | 9.1 s | 13.1 s | +45.0% | 538 MB | 537 MB | -0.1% | **MAJOR** |
| `SurfaceParts` | 359.4 s | 496.1 s | +38.0% | 3400 MB | 3399 MB | -0.0% | **MAJOR** |
| `Tape` | 62.6 s | 82.2 s | +31.3% | 1091 MB | 1091 MB | -0.0% | **MAJOR** |
| `TapeBVHUnion` | 44.7 s | 60.8 s | +35.9% | 1032 MB | 1032 MB | +0.0% | **MAJOR** |
| `Weld` | 199.8 s | 289.4 s | +44.9% | 3409 MB | 3410 MB | +0.0% | **MAJOR** |
| **all, in both** | 5094.8 s | 6017.7 s | +18.1% | 5377 MB | 5393 MB | +0.3% | **minor** |

Device kernels: 240 in both, 2 changed (2 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 2 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20784 → 20784 | 2780/2308 → 2972/2404 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15024 → 15024 | 2860/2096 → 3316/2340 | **spills** |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (408 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

The probes differ between the sides (each side ran its own): Performance/RenderSection/main.cpp

<!-- END receipt cuda -->
