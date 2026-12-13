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
base: e45e447b
base-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
head: 93d66a4a
head-fingerprint: 63a2928be219065f5085d7ee161a574ed03414ee
cases: 36
rounds: 2
reps: 3
date: 2026-12-12
-->

## Host comparison: green

**Accepted:** -

`93d66a4a` against `e45e447b` (e45e447b56121f5a776d12d4d86cdbabfb655860), 2026-12-12.

**VERDICT: no regression (0 major, 0 minor across 36 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 36 cases

- base: e45e447b (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 93d66a4a (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 26.3 ms | 26.3 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.5 ms | 15.6 ms | +0.5% | [+0.2%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 319 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 232 ms | 232 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.2 ms | 90.1 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 80.9 ms | 81.0 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.8 ms | 28.8 ms | -0.2% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.0 ms | 17.1 ms | +0.6% | [-0.2%, +1.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 352 ms | 352 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 244 ms | 244 ms | +0.2% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.6 ms | 96.7 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ | tape/fused 3.64x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.8 ms | 86.7 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshTape/mesh/firstHit/float/host` | 48.6 ms | 48.4 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.9 ms | 48.5 ms | -0.9% | [-1.7%, -0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.5 ms | 19.6 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.4 ms | 80.3 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 49.9 ms | 49.7 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 25.0 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 83.5 ms | 83.1 ms | -0.5% | [-0.9%, -0.2%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.2 ms | 26.2 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 53.0 ms | 53.0 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 52.9 ms | 53.2 ms | +0.5% | [-0.5%, +1.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.2 ms | 20.4 ms | +0.8% | [+0.4%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 87.2 ms | 87.1 ms | -0.0% | [-0.6%, +0.5%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 54.9 ms | 55.4 ms | +0.9% | [-0.3%, +2.1%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.9 ms | 27.7 ms | +2.9% | [+1.5%, +4.4%] | +0.0% | ~ | mesh/tape 0.74x |
| `MeshTape/view/firstHit/double/host` | 90.2 ms | 89.7 ms | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.4 ms | 29.4 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 13.1 ms | 13.1 ms | +0.1% | [-1.2%, +1.4%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.2 ms | +1.4% | [+0.6%, +2.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.4 ms | 19.5 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 13.7 ms | 14.0 ms | +2.3% | [+1.8%, +2.9%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.8 ms | 13.8 ms | -0.4% | [-2.0%, +1.2%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.3 ms | 20.5 ms | +1.0% | [+0.7%, +1.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 70.9 ms | 70.8 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 72.9 ms | 73.0 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 906.6 s → 904.4 s (-0.2%), the largest peak 1634 MB → 1635 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | -0.4% | 634 MB | 635 MB | +0.1% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.0% | 531 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.8 s | 19.3 s | -2.2% | 973 MB | 974 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | -0.3% | 587 MB | 587 MB | +0.1% | ~ |
| `ClosestPrimitive` | 32.3 s | 32.6 s | +1.0% | 1318 MB | 1318 MB | +0.0% | ~ |
| `ClosestSurface` | 30.8 s | 30.1 s | -2.3% | 1323 MB | 1324 MB | +0.1% | ~ |
| `ConnectedComponents` | 16.8 s | 16.8 s | -0.3% | 915 MB | 914 MB | -0.1% | ~ |
| `Domain` | 19.6 s | 19.5 s | -0.6% | 1040 MB | 1040 MB | -0.0% | ~ |
| `DomainObject` | 17.6 s | 17.4 s | -1.3% | 944 MB | 944 MB | +0.0% | ~ |
| `EBGrid` | 14.8 s | 15.0 s | +1.5% | 830 MB | 830 MB | -0.0% | ~ |
| `Fused` | 26.7 s | 26.4 s | -0.9% | 1292 MB | 1292 MB | +0.0% | ~ |
| `LaunchTuning` | 41.6 s | 41.1 s | -1.3% | 1330 MB | 1330 MB | -0.0% | ~ |
| `Mesh` | 16.1 s | 16.2 s | +1.0% | 833 MB | 833 MB | +0.0% | ~ |
| `MeshCSG` | 44.0 s | 43.4 s | -1.5% | 1351 MB | 1352 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.7 s | 14.3 s | -3.0% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.2 s | 7.3 s | +1.5% | 586 MB | 586 MB | +0.1% | ~ |
| `MeshReconcile` | 7.1 s | 6.9 s | -2.0% | 588 MB | 588 MB | +0.1% | ~ |
| `MeshTape` | 46.0 s | 46.7 s | +1.4% | 1381 MB | 1382 MB | +0.1% | ~ |
| `PointCloud` | 7.7 s | 7.5 s | -2.0% | 588 MB | 587 MB | -0.1% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -2.3% | 495 MB | 496 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.3 s | -2.4% | 469 MB | 470 MB | +0.3% | ~ |
| `Profiles` | 4.8 s | 4.8 s | -1.7% | 523 MB | 523 MB | +0.1% | ~ |
| `QueryOrder` | 11.5 s | 11.4 s | -0.7% | 754 MB | 755 MB | +0.0% | ~ |
| `Ray` | 40.7 s | 39.9 s | -2.0% | 1339 MB | 1338 MB | -0.0% | ~ |
| `RayCSG` | 36.6 s | 36.5 s | -0.5% | 1271 MB | 1267 MB | -0.3% | ~ |
| `RayCrossing` | 49.6 s | 50.4 s | +1.7% | 1525 MB | 1525 MB | +0.0% | ~ |
| `RayParticles` | 54.2 s | 53.9 s | -0.5% | 1540 MB | 1541 MB | +0.0% | ~ |
| `RayShell` | 41.6 s | 41.9 s | +0.6% | 1320 MB | 1320 MB | -0.0% | ~ |
| `Regions` | 32.9 s | 33.2 s | +0.8% | 1298 MB | 1298 MB | -0.0% | ~ |
| `Render` | 40.4 s | 40.1 s | -0.8% | 1321 MB | 1321 MB | -0.0% | ~ |
| `RenderSection` | 32.7 s | 33.1 s | +1.2% | 1270 MB | 1270 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.8 s | +1.0% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 9.0 s | 8.8 s | -2.7% | 587 MB | 586 MB | -0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +2.4% | 549 MB | 549 MB | +0.0% | ~ |
| `SphereCloudRays` | 31.2 s | 31.4 s | +0.8% | 1297 MB | 1297 MB | +0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -0.0% | 515 MB | 515 MB | +0.0% | ~ |
| `SurfaceParts` | 45.4 s | 45.5 s | +0.2% | 1634 MB | 1635 MB | +0.0% | ~ |
| `Tape` | 18.6 s | 18.8 s | +0.9% | 1006 MB | 1006 MB | -0.1% | ~ |
| `TapeBVHUnion` | 16.6 s | 16.5 s | -0.4% | 885 MB | 886 MB | +0.1% | ~ |
| `Weld` | 30.1 s | 30.0 s | -0.4% | 1280 MB | 1280 MB | +0.0% | ~ |
| **all, in both** | 906.6 s | 904.4 s | -0.2% | 1634 MB | 1635 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (340 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: e45e447b
base-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
head: 93d66a4a
head-fingerprint: 63a2928be219065f5085d7ee161a574ed03414ee
cases: 42
rounds: 2
reps: 3
date: 2026-12-12
-->

## Device comparison (CUDA): green

**Accepted:** -

`93d66a4a` against `e45e447b` (e45e447b56121f5a776d12d4d86cdbabfb655860), 2026-12-12.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 42 cases

- base: e45e447b (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 93d66a4a (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.06 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.43 ms | 3.44 ms | +0.3% | [-0.6%, +1.3%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.29 ms | 6.33 ms | +0.7% | [+0.0%, +1.4%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.7 ms | 64.6 ms | +1.4% | [-0.6%, +3.5%] | - | ~ | device 3.6x faster than the host (was 3.1x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 95.2 ms | 93.8 ms | -1.5% | [-2.4%, -0.5%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 236 ms | 237 ms | +0.6% | [-2.4%, +3.6%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.8 ms | 24.8 ms | -0.3% | [-1.0%, +0.5%] | - | ~ | device 2.0x faster than the host; tape/fused 2.61x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 26.6 ms | -1.1% | [-1.6%, -0.6%] | - | ~ | device 2.2x faster than the host; tape/fused 3.53x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.7 ms | 64.8 ms | -1.4% | [-3.1%, +0.3%] | - | ~ | device 3.9x faster than the host; tape/fused 3.66x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 22.4 ms | 21.1 ms | -5.8% | [-8.3%, -3.3%] | - | faster | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.1 ms | 39.6 ms | +1.3% | [-1.4%, +4.0%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.5 ms | 42.0 ms | -1.3% | [-3.8%, +1.2%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 547 ms | 538 ms | -1.6% | [-2.4%, -0.9%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 840 ms | 843 ms | +0.4% | [-0.2%, +1.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.93 s | 1.94 s | +0.8% | [+0.6%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 200 ms | 197 ms | -1.6% | [-7.6%, +4.6%] | - | ~ | device 0.2x faster than the host; tape/fused 2.73x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 297 ms | 307 ms | +3.2% | [-0.4%, +4.5%] | - | ~ | device 0.2x faster than the host; tape/fused 2.75x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 552 ms | 546 ms | -1.0% | [-3.9%, +2.0%] | - | ~ | device 0.5x faster than the host; tape/fused 3.55x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.31 ms | 1.31 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.32 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.12 ms | 2.15 ms | +1.3% | [+0.2%, +2.5%] | - | ~ | device 7.8x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.48x |
| `MeshTape/tape/frame/float/hostdevice` | 4.52 ms | 4.52 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.48x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.81 ms | 5.81 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.1 ms | 30.3 ms | +0.6% | [+0.2%, +1.1%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.2 ms | 30.3 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.8 ms | 26.0 ms | +0.7% | [+0.1%, +1.3%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.5 ms | 43.4 ms | -0.0% | [-1.1%, +1.0%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.5 ms | 30.5 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 33.1 ms | 33.2 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.3 ms | 43.4 ms | +0.2% | [-0.3%, +0.6%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.4 ms | 36.0 ms | -1.2% | [-2.5%, +0.2%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.54 ms | 2.56 ms | +0.9% | [+0.7%, +1.2%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.53 ms | 2.55 ms | +0.9% | [+0.8%, +1.1%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.15 ms | +1.0% | [+0.9%, +1.1%] | - | ~ | device 7.8x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.68 ms | 5.71 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.67 ms | 5.69 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.9 ms | 26.0 ms | +0.2% | [-0.7%, +1.1%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.4 ms | +0.8% | [+0.6%, +0.9%] | - | ~ | device 2.4x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.0 ms | 35.1 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 1.1x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5924.9 s → 5923.6 s (-0.0%), the largest peak 6160 MB → 6171 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 14.0 s | +0.3% | 658 MB | 658 MB | +0.0% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | +0.1% | 566 MB | 566 MB | +0.0% | ~ |
| `BVHUnion` | 26.2 s | 26.2 s | -0.0% | 1082 MB | 1082 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.6 s | -1.4% | 676 MB | 677 MB | +0.1% | ~ |
| `ClosestPrimitive` | 112.9 s | 112.8 s | -0.1% | 1526 MB | 1527 MB | +0.0% | ~ |
| `ClosestSurface` | 145.5 s | 145.4 s | -0.0% | 1415 MB | 1415 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.7 s | 23.0 s | +1.7% | 1084 MB | 1084 MB | +0.0% | ~ |
| `Domain` | 56.8 s | 56.5 s | -0.5% | 1131 MB | 1131 MB | -0.0% | ~ |
| `DomainObject` | 55.3 s | 54.9 s | -0.7% | 1092 MB | 1092 MB | +0.0% | ~ |
| `EBGrid` | 21.0 s | 20.6 s | -1.8% | 806 MB | 806 MB | +0.0% | ~ |
| `Fused` | 55.0 s | 55.6 s | +1.0% | 1312 MB | 1311 MB | -0.1% | ~ |
| `LaunchTuning` | 525.4 s | 525.6 s | +0.0% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.9 s | 22.4 s | -2.3% | 863 MB | 864 MB | +0.1% | ~ |
| `MeshCSG` | 408.2 s | 409.3 s | +0.3% | 5368 MB | 5374 MB | +0.1% | ~ |
| `MeshClosestPoint` | 20.0 s | 19.9 s | -0.7% | 816 MB | 815 MB | -0.1% | ~ |
| `MeshIngest` | 11.1 s | 11.3 s | +1.6% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.4 s | 11.0 s | -2.9% | 568 MB | 567 MB | -0.0% | ~ |
| `MeshTape` | 775.1 s | 778.7 s | +0.5% | 6160 MB | 6171 MB | +0.2% | ~ |
| `PointCloud` | 13.3 s | 13.3 s | +0.3% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 8.0 s | +1.5% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.3 s | 6.9 s | -5.6% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.7 s | 11.6 s | -1.1% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.7 s | -1.0% | 747 MB | 747 MB | -0.0% | ~ |
| `Ray` | 189.7 s | 189.8 s | +0.1% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 219.4 s | 217.2 s | -1.0% | 3641 MB | 3641 MB | +0.0% | ~ |
| `RayCrossing` | 455.0 s | 452.5 s | -0.6% | 3722 MB | 3722 MB | -0.0% | ~ |
| `RayParticles` | 520.4 s | 519.9 s | -0.1% | 5252 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 321.1 s | 318.6 s | -0.8% | 5014 MB | 5014 MB | -0.0% | ~ |
| `Regions` | 364.6 s | 365.4 s | +0.2% | 3852 MB | 3852 MB | +0.0% | ~ |
| `Render` | 265.3 s | 267.6 s | +0.9% | 5175 MB | 5346 MB | +3.3% | ~ |
| `RenderSection` | 286.1 s | 285.7 s | -0.1% | 5708 MB | 5700 MB | -0.1% | ~ |
| `ShapeFamilies` | 25.9 s | 25.2 s | -2.9% | 627 MB | 627 MB | +0.0% | ~ |
| `Shapes` | 24.7 s | 24.3 s | -1.5% | 641 MB | 641 MB | -0.0% | ~ |
| `SphereCloudBVH` | 9.6 s | 9.4 s | -1.7% | 566 MB | 566 MB | +0.1% | ~ |
| `SphereCloudRays` | 176.9 s | 177.2 s | +0.2% | 3694 MB | 3695 MB | +0.0% | ~ |
| `SphereContacts` | 8.9 s | 9.0 s | +1.1% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 373.6 s | 375.2 s | +0.4% | 3984 MB | 3985 MB | +0.0% | ~ |
| `Tape` | 61.5 s | 61.7 s | +0.4% | 1126 MB | 1126 MB | -0.0% | ~ |
| `TapeBVHUnion` | 44.5 s | 43.9 s | -1.5% | 1065 MB | 1066 MB | +0.0% | ~ |
| `Weld` | 217.8 s | 218.1 s | +0.2% | 3898 MB | 3899 MB | +0.0% | ~ |
| **all, in both** | 5924.9 s | 5923.6 s | -0.0% | 6160 MB | 6171 MB | +0.2% | ~ |

Device kernels: 246 in both, 16 changed (16 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Fused::Node<Fused::SmoothCombineOp<…` | 168 → 168 | 5360 → 5360 | 1212/996 → 1236/1020 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19696 → 19952 | 1556/1476 → 1724/1440 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Fused::Node<Fused::SmoothCombineOp<f…` | 168 → 168 | 3248 → 3248 | 656/644 → 624/764 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 14000 | 1472/1216 → 1488/1256 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20912 → 20912 | 2916/2372 → 2972/2556 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19696 → 19952 | 1556/1476 → 1724/1440 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, TriMeshSDF<double, 4ul, 4ul> >, uns…` | 168 → 168 | 2160 → 2160 | 980/884 → 1004/908 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15152 → 15152 | 3352/2332 → 3400/2376 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 14000 | 1472/1216 → 1488/1256 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1392 | 112/120 → 116/124 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 19504 → 19824 | 1500/1412 → 1596/1384 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, TriMeshSDF<double, 4ul, 4ul> >, uns…` | 168 → 168 | 2160 → 2160 | 980/884 → 1004/908 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 13808 → 13936 | 1472/1216 → 1488/1256 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, TriMeshSDF<float, 4ul, 4ul> >, unsig…` | 168 → 168 | 1392 → 1392 | 112/120 → 116/124 | **spills** |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 20784 → 20848 | 2924/2412 → 2980/2596 | **spills** |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15088 → 15088 | 3392/2380 → 3416/2416 | **spills** |


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/firstHit-random/double/hostdevice

These probes compiled to the same code on both sides and were not run (416 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
