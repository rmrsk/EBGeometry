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
base: 75c06f60
base-fingerprint: d24383d417fb088da6a899c43cac7eac3609de98
head: e480fa73
head-fingerprint: 91c50c297d2d352dfe4f3ff45129da1a06298321
cases: 36
rounds: 2
reps: 3
date: 2026-12-06
-->

## Host comparison: green

**Accepted:** -

`e480fa73` against `75c06f60` (75c06f6097c52dcef801fd89088aa41b4a4ab158), 2026-12-06.

**VERDICT: no regression (0 major, 0 minor across 36 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 36 cases

- base: 75c06f60 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: e480fa73 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.2 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.5 ms | 15.5 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 317 ms | 318 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 230 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.3 ms | 90.2 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.9 ms | 81.2 ms | +0.4% | [-0.0%, +0.7%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.7 ms | 28.8 ms | +0.3% | [-0.5%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.3 ms | 17.2 ms | -0.7% | [-2.0%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 355 ms | 352 ms | -0.7% | [-0.9%, -0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 244 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.8 ms | 96.5 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ | tape/fused 3.65x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.8 ms | 86.9 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | tape/fused 2.81x |
| `MeshTape/mesh/firstHit/float/host` | 48.3 ms | 48.3 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.4 ms | 48.5 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.6 ms | 19.5 ms | -0.8% | [-1.1%, -0.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.0 ms | 80.8 ms | +1.0% | [-0.5%, +2.5%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 49.6 ms | 49.6 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 25.3 ms | +1.1% | [+0.3%, +1.9%] | +0.0% | ~ | mesh/tape 0.77x |
| `MeshTape/view/firstHit/float/host` | 83.2 ms | 83.4 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.1 ms | 26.1 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 52.9 ms | 52.5 ms | -0.8% | [-1.3%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 52.7 ms | 52.5 ms | -0.5% | [-1.0%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.6 ms | 20.3 ms | -1.4% | [-2.9%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 86.6 ms | 86.5 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 54.8 ms | 54.7 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.7 ms | 26.8 ms | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 90.0 ms | 89.5 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.6 ms | 29.3 ms | -1.2% | [-2.2%, -0.1%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.0 ms | -0.7% | [-1.8%, +0.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.0 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.5 ms | 19.6 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 13.9 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.7 ms | -1.1% | [-1.6%, -0.6%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.5 ms | 20.4 ms | -0.6% | [-1.2%, +0.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 70.5 ms | 70.6 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 73.0 ms | 73.2 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 901.1 s → 902.5 s (+0.2%), the largest peak 1622 MB → 1634 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | +0.6% | 619 MB | 634 MB | +2.4% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | +0.4% | 521 MB | 532 MB | +2.0% | ~ |
| `BVHUnion` | 19.4 s | 19.3 s | -0.4% | 967 MB | 973 MB | +0.7% | ~ |
| `BVHUnionMixed` | 7.7 s | 7.8 s | +0.3% | 604 MB | 587 MB | -2.8% | ~ |
| `ClosestPrimitive` | 32.5 s | 32.5 s | -0.1% | 1316 MB | 1319 MB | +0.3% | ~ |
| `ClosestSurface` | 30.1 s | 30.1 s | -0.0% | 1322 MB | 1323 MB | +0.1% | ~ |
| `ConnectedComponents` | 16.6 s | 16.7 s | +0.7% | 907 MB | 914 MB | +0.8% | ~ |
| `Domain` | 19.4 s | 19.5 s | +0.4% | 1023 MB | 1040 MB | +1.7% | ~ |
| `DomainObject` | 17.3 s | 17.5 s | +0.8% | 931 MB | 944 MB | +1.4% | ~ |
| `EBGrid` | 14.7 s | 14.7 s | -0.3% | 827 MB | 829 MB | +0.3% | ~ |
| `Fused` | 26.2 s | 26.7 s | +1.8% | 1292 MB | 1291 MB | -0.1% | ~ |
| `LaunchTuning` | 41.1 s | 41.2 s | +0.2% | 1326 MB | 1329 MB | +0.2% | ~ |
| `Mesh` | 16.1 s | 15.9 s | -1.1% | 831 MB | 833 MB | +0.2% | ~ |
| `MeshCSG` | 43.5 s | 43.2 s | -0.8% | 1333 MB | 1350 MB | +1.3% | ~ |
| `MeshClosestPoint` | 14.4 s | 14.6 s | +1.5% | 830 MB | 831 MB | +0.2% | ~ |
| `MeshIngest` | 7.2 s | 7.1 s | -1.6% | 586 MB | 586 MB | -0.1% | ~ |
| `MeshReconcile` | 7.0 s | 6.9 s | -1.2% | 589 MB | 588 MB | -0.3% | ~ |
| `MeshTape` | 45.7 s | 46.1 s | +0.9% | 1365 MB | 1379 MB | +1.0% | ~ |
| `PointCloud` | 7.6 s | 7.5 s | -1.1% | 608 MB | 589 MB | -3.2% | ~ |
| `PointCloudBVHBuild` | 3.8 s | 3.9 s | +1.8% | 486 MB | 496 MB | +2.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.3 s | -0.5% | 460 MB | 470 MB | +2.3% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +1.9% | 513 MB | 524 MB | +2.0% | ~ |
| `QueryOrder` | 11.6 s | 11.5 s | -1.2% | 737 MB | 755 MB | +2.4% | ~ |
| `Ray` | 40.1 s | 40.6 s | +1.1% | 1336 MB | 1340 MB | +0.3% | ~ |
| `RayCSG` | 36.7 s | 36.4 s | -0.8% | 1267 MB | 1271 MB | +0.3% | ~ |
| `RayCrossing` | 50.0 s | 50.5 s | +0.8% | 1508 MB | 1525 MB | +1.1% | ~ |
| `RayParticles` | 53.8 s | 53.8 s | -0.1% | 1524 MB | 1541 MB | +1.1% | ~ |
| `RayShell` | 42.4 s | 42.0 s | -0.8% | 1318 MB | 1319 MB | +0.1% | ~ |
| `Regions` | 32.7 s | 33.1 s | +1.1% | 1286 MB | 1298 MB | +0.9% | ~ |
| `Render` | 40.0 s | 40.2 s | +0.3% | 1322 MB | 1322 MB | -0.0% | ~ |
| `RenderSection` | 32.5 s | 33.1 s | +1.6% | 1244 MB | 1270 MB | +2.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.7 s | -1.2% | 586 MB | 584 MB | -0.3% | ~ |
| `Shapes` | 9.0 s | 9.0 s | +0.8% | 587 MB | 586 MB | -0.1% | ~ |
| `SphereCloudBVH` | 4.9 s | 5.0 s | +0.5% | 538 MB | 549 MB | +1.9% | ~ |
| `SphereCloudRays` | 31.2 s | 31.1 s | -0.2% | 1280 MB | 1296 MB | +1.3% | ~ |
| `SphereContacts` | 4.5 s | 4.3 s | -2.7% | 504 MB | 515 MB | +2.0% | ~ |
| `SurfaceParts` | 45.4 s | 45.2 s | -0.5% | 1622 MB | 1634 MB | +0.8% | ~ |
| `Tape` | 18.4 s | 18.6 s | +1.3% | 986 MB | 1006 MB | +2.0% | ~ |
| `TapeBVHUnion` | 16.5 s | 16.3 s | -1.0% | 871 MB | 886 MB | +1.7% | ~ |
| `Weld` | 29.9 s | 29.7 s | -0.7% | 1258 MB | 1280 MB | +1.7% | ~ |
| **all, in both** | 901.1 s | 902.5 s | +0.2% | 1622 MB | 1634 MB | +0.8% | ~ |


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/union-tape/firstHit/float/host

These probes compiled to the same code on both sides and were not run (340 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 75c06f60
base-fingerprint: d24383d417fb088da6a899c43cac7eac3609de98
head: e480fa73
head-fingerprint: 91c50c297d2d352dfe4f3ff45129da1a06298321
cases: 42
rounds: 2
reps: 3
date: 2026-12-06
-->

## Device comparison (CUDA): green

**Accepted:** -

`e480fa73` against `75c06f60` (75c06f6097c52dcef801fd89088aa41b4a4ab158), 2026-12-06.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 42 cases

- base: 75c06f60 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: e480fa73 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.05 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.43 ms | 3.42 ms | -0.4% | [-1.1%, +0.3%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.30 ms | 6.29 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.3 ms | 64.1 ms | -0.3% | [-0.9%, +0.2%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.9 ms | 93.2 ms | -1.8% | [-3.8%, +0.3%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 238 ms | 240 ms | +0.8% | [-1.5%, +3.7%] | - | ~ | device 3.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.7 ms | 24.8 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | device 2.0x faster than the host; tape/fused 2.59x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.8 ms | 26.7 ms | -0.4% | [-1.4%, +0.7%] | - | ~ | device 2.2x faster than the host; tape/fused 3.50x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.3 ms | 65.7 ms | +0.6% | [-0.3%, +1.4%] | - | ~ | device 4.1x faster than the host; tape/fused 3.65x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 22.7 ms | 20.7 ms | -8.6% | [-14.2%, -2.7%] | - | faster | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.1 ms | 38.8 ms | -0.5% | [-1.7%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.0 ms | 41.2 ms | -2.0% | [-4.2%, +0.3%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 524 ms | 528 ms | +0.8% | [-0.7%, +2.3%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 832 ms | 835 ms | +0.5% | [-1.7%, +2.6%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 1.92 s | -2.8% | [-7.3%, +2.0%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 199 ms | 204 ms | +2.8% | [-3.4%, +7.3%] | - | ~ | device 0.2x faster than the host; tape/fused 2.59x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 306 ms | 300 ms | -2.0% | [-8.3%, +4.9%] | - | ~ | device 0.2x faster than the host; tape/fused 2.78x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 538 ms | 530 ms | -1.5% | [-3.7%, +0.8%] | - | ~ | device 0.5x faster than the host; tape/fused 3.62x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.31 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.31 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 15.6x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.14 ms | -0.1% | [-0.9%, +0.7%] | - | ~ | device 7.8x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.1x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.51 ms | 4.52 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.77 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.79 ms | 5.82 ms | +0.5% | [+0.1%, +0.8%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.1 ms | 30.5 ms | +1.3% | [+0.6%, +2.0%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.3 ms | 30.4 ms | +0.3% | [-0.2%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.9 ms | 25.9 ms | -0.1% | [-1.5%, +1.3%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.3 ms | 43.2 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 0.9x faster than the host; mesh/tape 0.71x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.5 ms | 30.5 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 0.7x faster than the host; mesh/tape 1.00x |
| `MeshTape/tape/frame/double/hostdevice` | 32.8 ms | 33.0 ms | +0.3% | [+0.0%, +0.7%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.3 ms | 43.4 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.2 ms | 35.8 ms | -1.1% | [-1.9%, -0.4%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.54 ms | 2.54 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.52 ms | 2.53 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.15 ms | 2.14 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 7.8x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.68 ms | 5.67 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.67 ms | 5.67 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 26.0 ms | 25.8 ms | -0.7% | [-1.5%, +0.0%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.2 ms | 16.1 ms | -0.5% | [-0.7%, -0.4%] | - | ~ | device 2.4x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.0 ms | 35.0 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 1.1x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5917.2 s → 5923.5 s (+0.1%), the largest peak 6142 MB → 6142 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.8 s | 13.9 s | +1.2% | 640 MB | 658 MB | +2.9% | ~ |
| `BVHRefit` | 7.4 s | 7.5 s | +1.3% | 544 MB | 565 MB | +3.9% | ~ |
| `BVHUnion` | 25.8 s | 26.0 s | +0.7% | 1064 MB | 1080 MB | +1.5% | ~ |
| `BVHUnionMixed` | 11.6 s | 11.7 s | +1.1% | 659 MB | 676 MB | +2.6% | ~ |
| `ClosestPrimitive` | 112.4 s | 112.8 s | +0.4% | 1510 MB | 1525 MB | +1.0% | ~ |
| `ClosestSurface` | 147.3 s | 146.1 s | -0.8% | 1399 MB | 1415 MB | +1.1% | ~ |
| `ConnectedComponents` | 22.5 s | 22.8 s | +1.6% | 1068 MB | 1084 MB | +1.5% | ~ |
| `Domain` | 56.2 s | 56.8 s | +1.1% | 1115 MB | 1131 MB | +1.4% | ~ |
| `DomainObject` | 54.8 s | 54.4 s | -0.8% | 1076 MB | 1092 MB | +1.5% | ~ |
| `EBGrid` | 20.7 s | 20.9 s | +1.0% | 789 MB | 806 MB | +2.2% | ~ |
| `Fused` | 54.8 s | 54.7 s | -0.0% | 1296 MB | 1312 MB | +1.2% | ~ |
| `LaunchTuning` | 521.8 s | 523.2 s | +0.3% | 3543 MB | 3543 MB | -0.0% | ~ |
| `Mesh` | 22.2 s | 22.6 s | +2.0% | 846 MB | 863 MB | +2.0% | ~ |
| `MeshCSG` | 408.0 s | 409.2 s | +0.3% | 5350 MB | 5350 MB | +0.0% | ~ |
| `MeshClosestPoint` | 19.4 s | 20.1 s | +3.6% | 799 MB | 816 MB | +2.1% | ~ |
| `MeshIngest` | 11.1 s | 11.4 s | +3.1% | 573 MB | 590 MB | +3.1% | ~ |
| `MeshReconcile` | 11.1 s | 11.0 s | -0.9% | 550 MB | 567 MB | +3.1% | ~ |
| `MeshTape` | 778.3 s | 777.0 s | -0.2% | 6142 MB | 6142 MB | +0.0% | ~ |
| `PointCloud` | 12.8 s | 13.5 s | +5.6% | 602 MB | 620 MB | +2.9% | ~ |
| `PointCloudBVHBuild` | 7.5 s | 7.9 s | +6.4% | 544 MB | 566 MB | +3.9% | ~ |
| `PointCloudHashGridBuild` | 7.0 s | 7.1 s | +2.0% | 544 MB | 566 MB | +3.9% | ~ |
| `Profiles` | 11.3 s | 11.7 s | +3.9% | 544 MB | 566 MB | +3.9% | ~ |
| `QueryOrder` | 16.4 s | 16.3 s | -0.7% | 728 MB | 747 MB | +2.6% | ~ |
| `Ray` | 189.2 s | 189.5 s | +0.2% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 220.1 s | 219.7 s | -0.2% | 3641 MB | 3641 MB | +0.0% | ~ |
| `RayCrossing` | 452.5 s | 452.2 s | -0.1% | 3721 MB | 3722 MB | +0.0% | ~ |
| `RayParticles` | 521.8 s | 520.5 s | -0.2% | 5252 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 319.6 s | 321.2 s | +0.5% | 5014 MB | 5014 MB | +0.0% | ~ |
| `Regions` | 366.8 s | 364.0 s | -0.8% | 3852 MB | 3852 MB | -0.0% | ~ |
| `Render` | 267.4 s | 266.1 s | -0.5% | 5318 MB | 5318 MB | -0.0% | ~ |
| `RenderSection` | 282.9 s | 286.4 s | +1.2% | 5693 MB | 5692 MB | -0.0% | ~ |
| `ShapeFamilies` | 25.0 s | 25.3 s | +0.9% | 610 MB | 627 MB | +2.8% | ~ |
| `Shapes` | 24.6 s | 24.8 s | +1.1% | 624 MB | 641 MB | +2.8% | ~ |
| `SphereCloudBVH` | 9.4 s | 9.7 s | +2.3% | 544 MB | 566 MB | +3.9% | ~ |
| `SphereCloudRays` | 178.2 s | 176.4 s | -1.0% | 3695 MB | 3695 MB | +0.0% | ~ |
| `SphereContacts` | 8.6 s | 9.1 s | +6.8% | 544 MB | 565 MB | +4.0% | ~ |
| `SurfaceParts` | 374.9 s | 375.3 s | +0.1% | 3984 MB | 3985 MB | +0.0% | ~ |
| `Tape` | 61.1 s | 61.7 s | +1.0% | 1109 MB | 1126 MB | +1.5% | ~ |
| `TapeBVHUnion` | 43.5 s | 44.4 s | +2.1% | 1050 MB | 1065 MB | +1.5% | ~ |
| `Weld` | 218.0 s | 218.3 s | +0.2% | 3898 MB | 3898 MB | -0.0% | ~ |
| **all, in both** | 5917.2 s | 5923.5 s | +0.1% | 6142 MB | 6142 MB | +0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


Flagged after 2 rounds, and judged on 10 (2 cases): MeshCSG/smooth-tape/frame/float/hostdevice, MeshCSG/smooth-fused/firstHit-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (416 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
