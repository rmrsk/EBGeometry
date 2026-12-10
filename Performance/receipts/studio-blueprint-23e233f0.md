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
base: 9aeca301
base-fingerprint: 91c50c297d2d352dfe4f3ff45129da1a06298321
head: 8eb95344
head-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
cases: 36
rounds: 2
reps: 3
date: 2026-12-10
-->

## Host comparison: green

**Accepted:** -

`8eb95344` against `9aeca301` (9aeca301dfb2e50867acecc927253244e5254521), 2026-12-10.

**VERDICT: no regression (0 major, 0 minor across 36 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 36 cases

- base: 9aeca301 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 8eb95344 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 26.4 ms | 26.3 ms | -0.2% | [-1.3%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.8 ms | 15.6 ms | -1.5% | [-3.1%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 319 ms | 318 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 234 ms | +1.2% | [+0.1%, +2.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.3 ms | 90.4 ms | +0.2% | [-0.4%, +1.1%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.1 ms | 81.2 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | tape/fused 2.88x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.9 ms | 28.6 ms | -1.2% | [-2.3%, -0.2%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.2 ms | 17.1 ms | -0.6% | [-1.2%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 352 ms | 353 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 244 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.6 ms | 97.0 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | tape/fused 3.63x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.3 ms | 87.0 ms | -0.4% | [-0.8%, +0.0%] | +0.0% | ~ | tape/fused 2.81x |
| `MeshTape/mesh/firstHit/float/host` | 48.6 ms | 49.2 ms | +1.3% | [-0.7%, +3.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.6 ms | 48.5 ms | -0.1% | [-0.5%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.5 ms | 19.7 ms | +1.1% | [-0.1%, +2.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.5 ms | 80.7 ms | +0.2% | [-0.7%, +1.1%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/float/host` | 49.7 ms | 50.1 ms | +0.7% | [+0.6%, +0.7%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 25.1 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | mesh/tape 0.79x |
| `MeshTape/view/firstHit/float/host` | 83.7 ms | 83.6 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/float/host` | 26.0 ms | 26.1 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ | mesh/view 0.76x |
| `MeshTape/mesh/firstHit/double/host` | 52.8 ms | 53.0 ms | +0.5% | [-0.1%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 52.8 ms | 53.0 ms | +0.4% | [-0.3%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.9 ms | 20.3 ms | -2.8% | [-3.4%, -2.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 86.5 ms | 87.3 ms | +0.9% | [+0.2%, +1.7%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 55.0 ms | 55.2 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.8 ms | 27.0 ms | +0.7% | [-0.0%, +1.4%] | +0.0% | ~ | mesh/tape 0.75x (was 0.78x) |
| `MeshTape/view/firstHit/double/host` | 90.2 ms | 89.6 ms | -0.7% | [-0.9%, -0.5%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.3 ms | 29.6 ms | +0.9% | [-0.4%, +2.1%] | +0.0% | ~ | mesh/view 0.69x (was 0.71x) |
| `Render/csg/frame/float/host` | 13.0 ms | 13.0 ms | +0.2% | [-0.7%, +1.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 12.9 ms | -0.6% | [-1.2%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.5 ms | 19.5 ms | -0.2% | [-0.8%, +0.4%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 13.9 ms | 14.0 ms | +0.5% | [-0.0%, +1.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.8 ms | 20.4 ms | -1.6% | [-3.5%, +0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 70.5 ms | 70.9 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 73.2 ms | 72.8 ms | -0.5% | [-0.6%, -0.3%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 905.3 s → 905.4 s (+0.0%), the largest peak 1635 MB → 1634 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | -0.1% | 635 MB | 635 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.3% | 531 MB | 531 MB | -0.0% | ~ |
| `BVHUnion` | 19.3 s | 19.3 s | -0.0% | 973 MB | 974 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | -0.0% | 587 MB | 587 MB | +0.0% | ~ |
| `ClosestPrimitive` | 32.1 s | 32.5 s | +1.2% | 1318 MB | 1318 MB | +0.0% | ~ |
| `ClosestSurface` | 30.0 s | 30.0 s | -0.0% | 1324 MB | 1324 MB | -0.0% | ~ |
| `ConnectedComponents` | 16.7 s | 16.8 s | +0.7% | 914 MB | 915 MB | +0.1% | ~ |
| `Domain` | 19.8 s | 19.6 s | -0.8% | 1041 MB | 1040 MB | -0.0% | ~ |
| `DomainObject` | 17.7 s | 17.6 s | -0.5% | 944 MB | 944 MB | -0.0% | ~ |
| `EBGrid` | 14.7 s | 14.7 s | -0.2% | 829 MB | 830 MB | +0.0% | ~ |
| `Fused` | 26.3 s | 26.4 s | +0.5% | 1291 MB | 1292 MB | +0.0% | ~ |
| `LaunchTuning` | 41.4 s | 42.0 s | +1.6% | 1329 MB | 1330 MB | +0.1% | ~ |
| `Mesh` | 16.0 s | 15.8 s | -1.2% | 833 MB | 833 MB | -0.0% | ~ |
| `MeshCSG` | 44.2 s | 44.0 s | -0.4% | 1349 MB | 1352 MB | +0.2% | ~ |
| `MeshClosestPoint` | 14.8 s | 14.3 s | -3.3% | 832 MB | 831 MB | -0.1% | ~ |
| `MeshIngest` | 7.3 s | 7.3 s | -0.5% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshReconcile` | 7.0 s | 7.0 s | -0.9% | 588 MB | 588 MB | -0.0% | ~ |
| `MeshTape` | 45.6 s | 45.9 s | +0.4% | 1379 MB | 1382 MB | +0.2% | ~ |
| `PointCloud` | 7.6 s | 7.6 s | -1.0% | 586 MB | 586 MB | -0.2% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -0.3% | 496 MB | 497 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.5 s | +2.4% | 470 MB | 470 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.8 s | +0.1% | 523 MB | 523 MB | +0.0% | ~ |
| `QueryOrder` | 11.8 s | 11.6 s | -1.6% | 755 MB | 755 MB | +0.0% | ~ |
| `Ray` | 40.1 s | 40.1 s | -0.1% | 1338 MB | 1338 MB | -0.0% | ~ |
| `RayCSG` | 36.6 s | 37.0 s | +1.2% | 1267 MB | 1267 MB | +0.0% | ~ |
| `RayCrossing` | 50.1 s | 50.2 s | +0.2% | 1525 MB | 1525 MB | +0.0% | ~ |
| `RayParticles` | 53.9 s | 54.0 s | +0.0% | 1541 MB | 1540 MB | -0.0% | ~ |
| `RayShell` | 42.9 s | 42.6 s | -0.7% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 33.5 s | 33.5 s | +0.1% | 1298 MB | 1298 MB | +0.1% | ~ |
| `Render` | 40.6 s | 40.2 s | -0.8% | 1322 MB | 1322 MB | +0.0% | ~ |
| `RenderSection` | 32.7 s | 32.6 s | -0.3% | 1270 MB | 1270 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.8 s | +1.0% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.9 s | 8.8 s | -1.3% | 586 MB | 587 MB | +0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | +1.1% | 549 MB | 549 MB | -0.0% | ~ |
| `SphereCloudRays` | 31.3 s | 31.4 s | +0.3% | 1297 MB | 1297 MB | +0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.5 s | +1.5% | 515 MB | 515 MB | -0.0% | ~ |
| `SurfaceParts` | 45.4 s | 45.6 s | +0.3% | 1635 MB | 1634 MB | -0.0% | ~ |
| `Tape` | 18.4 s | 18.5 s | +0.6% | 1006 MB | 1006 MB | +0.0% | ~ |
| `TapeBVHUnion` | 16.7 s | 16.6 s | -0.7% | 886 MB | 886 MB | -0.0% | ~ |
| `Weld` | 29.9 s | 29.9 s | -0.1% | 1280 MB | 1280 MB | -0.0% | ~ |
| **all, in both** | 905.3 s | 905.4 s | +0.0% | 1635 MB | 1634 MB | -0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (2 cases): MeshCSG/smooth-fused/firstHit/float/host, MeshTape/mesh/firstCrossing/float/host

These probes compiled to the same code on both sides and were not run (340 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 9aeca301
base-fingerprint: 91c50c297d2d352dfe4f3ff45129da1a06298321
head: 8eb95344
head-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
cases: 42
rounds: 2
reps: 3
date: 2026-12-10
-->

## Device comparison (CUDA): green

**Accepted:** -

`8eb95344` against `9aeca301` (9aeca301dfb2e50867acecc927253244e5254521), 2026-12-10.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 42 cases

- base: 9aeca301 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 8eb95344 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.05 ms | -0.5% | [-1.2%, +0.3%] | - | ~ | device 5.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.42 ms | 3.44 ms | +0.4% | [+0.2%, +0.7%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.26 ms | 6.28 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 4.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.5 ms | 64.1 ms | -0.6% | [-1.0%, -0.3%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 93.7 ms | 95.3 ms | +1.7% | [+0.5%, +3.0%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 241 ms | 238 ms | -1.4% | [-3.0%, +0.3%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.8 ms | 24.8 ms | +0.1% | [-0.5%, +0.6%] | - | ~ | device 2.0x faster than the host; tape/fused 2.58x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 27.0 ms | +0.3% | [-1.0%, +1.6%] | - | ~ | device 2.2x faster than the host; tape/fused 3.53x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.4 ms | 65.3 ms | -0.1% | [-1.8%, +1.6%] | - | ~ | device 3.9x faster than the host; tape/fused 3.65x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.9 ms | 20.7 ms | -0.9% | [-6.6%, +4.9%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.7 ms | 38.8 ms | +0.1% | [-2.7%, +3.1%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 43.1 ms | 41.5 ms | -3.7% | [-5.4%, -2.0%] | - | faster | device 0.7x faster than the host (was 0.7x) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 524 ms | 525 ms | +0.2% | [-0.7%, +1.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 857 ms | 852 ms | -0.6% | [-1.1%, -0.0%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 2.01 s | 1.94 s | -3.8% | [-7.7%, +0.4%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 197 ms | 192 ms | -2.3% | [-6.2%, +1.7%] | - | ~ | device 0.3x faster than the host; tape/fused 2.73x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 300 ms | 309 ms | +2.8% | [-1.5%, +4.7%] | - | ~ | device 0.2x faster than the host; tape/fused 2.76x (was 2.85x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 568 ms | 551 ms | -3.1% | [-7.4%, +1.5%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 3.52x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.31 ms | -0.6% | [-1.3%, +0.1%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.32 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 15.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.15 ms | 2.14 ms | -0.7% | [-1.4%, -0.1%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.54 ms | 3.53 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 10.1x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.48x |
| `MeshTape/tape/frame/float/hostdevice` | 4.52 ms | 4.52 ms | +0.1% | [-0.5%, +0.6%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.79 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.81 ms | 5.79 ms | -0.4% | [-0.6%, -0.1%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.3 ms | 30.2 ms | -0.3% | [-0.8%, +0.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.3 ms | 30.3 ms | +0.2% | [-0.6%, +0.9%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 26.1 ms | 25.8 ms | -1.0% | [-1.6%, -0.3%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.3 ms | 43.3 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 0.9x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.5 ms | 30.5 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 32.9 ms | 33.2 ms | +0.8% | [+0.2%, +1.3%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.6 ms | 43.4 ms | -0.3% | [-1.2%, +0.5%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.0 ms | 36.5 ms | +1.2% | [+0.3%, +2.1%] | - | ~ | device 0.7x faster than the host; mesh/view 0.71x |
| `Render/csg/frame/float/hostdevice` | 2.54 ms | 2.53 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.53 ms | 2.53 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.16 ms | 2.13 ms | -1.3% | [-1.6%, -1.0%] | - | ~ | device 7.9x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.68 ms | 5.69 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.68 ms | 5.69 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.8 ms | 25.9 ms | +0.0% | [-0.7%, +0.9%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.0 ms | 35.1 ms | +0.3% | [-0.2%, +0.9%] | - | ~ | device 1.1x faster than the host (was 1.2x) |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6410.9 s → 6093.0 s (-5.0%), the largest peak 6141 MB → 6159 MB; 6 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 16.3 s | +16.4% | 658 MB | 658 MB | +0.0% | **minor** |
| `BVHRefit` | 7.6 s | 9.2 s | +22.2% | 566 MB | 566 MB | +0.0% | ~ |
| `BVHUnion` | 25.6 s | 29.5 s | +15.1% | 1082 MB | 1082 MB | +0.0% | **minor** |
| `BVHUnionMixed` | 11.7 s | 13.9 s | +19.0% | 676 MB | 676 MB | +0.0% | **minor** |
| `ClosestPrimitive` | 111.5 s | 119.1 s | +6.9% | 1527 MB | 1526 MB | -0.0% | ~ |
| `ClosestSurface` | 145.3 s | 155.6 s | +7.1% | 1414 MB | 1414 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.4 s | 25.9 s | +15.6% | 1084 MB | 1084 MB | +0.0% | **minor** |
| `Domain` | 56.6 s | 60.9 s | +7.6% | 1131 MB | 1131 MB | -0.0% | ~ |
| `DomainObject` | 54.5 s | 60.1 s | +10.3% | 1092 MB | 1092 MB | +0.1% | **minor** |
| `EBGrid` | 20.1 s | 21.8 s | +8.4% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 54.7 s | 55.7 s | +1.9% | 1312 MB | 1312 MB | +0.0% | ~ |
| `LaunchTuning` | 571.3 s | 541.1 s | -5.3% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.2 s | 23.2 s | +4.5% | 863 MB | 864 MB | +0.1% | ~ |
| `MeshCSG` | 436.8 s | 419.5 s | -4.0% | 5350 MB | 5368 MB | +0.3% | ~ |
| `MeshClosestPoint` | 19.9 s | 23.6 s | +18.7% | 816 MB | 816 MB | -0.0% | **minor** |
| `MeshIngest` | 11.2 s | 11.8 s | +5.1% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.1 s | 12.1 s | +8.3% | 567 MB | 567 MB | -0.1% | ~ |
| `MeshTape` | 835.7 s | 790.6 s | -5.4% | 6141 MB | 6159 MB | +0.3% | ~ |
| `PointCloud` | 13.3 s | 14.5 s | +9.1% | 620 MB | 619 MB | -0.0% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 8.0 s | +1.4% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.0 s | 7.6 s | +7.6% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.7 s | 12.0 s | +2.7% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.7 s | 17.7 s | +5.9% | 747 MB | 747 MB | +0.1% | ~ |
| `Ray` | 191.1 s | 194.7 s | +1.9% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 219.7 s | 233.7 s | +6.4% | 3641 MB | 3640 MB | -0.0% | ~ |
| `RayCrossing` | 497.6 s | 476.0 s | -4.3% | 3721 MB | 3721 MB | -0.0% | ~ |
| `RayParticles` | 589.8 s | 529.8 s | -10.2% | 5252 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 344.1 s | 335.4 s | -2.5% | 5014 MB | 5014 MB | -0.0% | ~ |
| `Regions` | 423.4 s | 374.9 s | -11.4% | 3852 MB | 3852 MB | +0.0% | ~ |
| `Render` | 324.7 s | 268.4 s | -17.3% | 5318 MB | 5175 MB | -2.7% | ~ |
| `RenderSection` | 317.3 s | 289.1 s | -8.9% | 5691 MB | 5708 MB | +0.3% | ~ |
| `ShapeFamilies` | 31.9 s | 24.6 s | -23.0% | 627 MB | 628 MB | +0.1% | ~ |
| `Shapes` | 28.9 s | 24.4 s | -15.8% | 641 MB | 641 MB | +0.0% | ~ |
| `SphereCloudBVH` | 11.0 s | 9.7 s | -11.5% | 566 MB | 566 MB | +0.0% | ~ |
| `SphereCloudRays` | 189.7 s | 176.3 s | -7.0% | 3694 MB | 3695 MB | +0.0% | ~ |
| `SphereContacts` | 11.1 s | 8.8 s | -20.3% | 565 MB | 566 MB | +0.1% | ~ |
| `SurfaceParts` | 399.5 s | 374.5 s | -6.3% | 3984 MB | 3985 MB | +0.0% | ~ |
| `Tape` | 67.2 s | 61.9 s | -7.8% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 50.2 s | 44.8 s | -10.8% | 1066 MB | 1065 MB | -0.0% | ~ |
| `Weld` | 225.1 s | 216.4 s | -3.9% | 3898 MB | 3899 MB | +0.0% | ~ |
| **all, in both** | 6410.9 s | 6093.0 s | -5.0% | 6141 MB | 6159 MB | +0.3% | ~ |

Device kernels: 246 in both, 5 changed (3 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 13872 | 1464/1216 → 1472/1216 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 13872 | 1464/1216 → 1472/1216 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 13808 → 13808 | 1464/1216 → 1472/1216 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20912 → 20912 | 2940/2372 → 2916/2372 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 20784 → 20784 | 2948/2412 → 2924/2412 | ~ |


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/firstHit-random/double/hostdevice

These probes compiled to the same code on both sides and were not run (416 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
