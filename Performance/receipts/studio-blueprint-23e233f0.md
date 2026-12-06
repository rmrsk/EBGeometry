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
base: cd1abdfc
base-fingerprint: 91c50c297d2d352dfe4f3ff45129da1a06298321
head: 17811ceb
head-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
cases: 36
rounds: 2
reps: 3
date: 2026-12-06
-->

## Host comparison: green

**Accepted:** -

`17811ceb` against `cd1abdfc` (cd1abdfc443f224750d6f15587577fc7aef8a536), 2026-12-06.

**VERDICT: no regression (0 major, 0 minor across 36 cases)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 36 cases

- base: cd1abdfc (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 17811ceb (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.4 ms | +1.2% | [+1.1%, +1.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.5 ms | 15.5 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 320 ms | +0.7% | [+0.5%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 231 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.1 ms | 90.2 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.4 ms | 81.5 ms | +0.0% | [-0.6%, +0.9%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.8 ms | 28.7 ms | -0.4% | [-1.3%, +0.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.2 ms | 16.9 ms | -1.5% | [-1.8%, -1.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 354 ms | 353 ms | -0.3% | [-1.2%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 244 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.6 ms | 98.7 ms | +2.2% | [+1.0%, +3.4%] | +0.0% | ~ | tape/fused 3.57x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.6 ms | 86.7 ms | -1.1% | [-2.2%, +0.0%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshTape/mesh/firstHit/float/host` | 48.5 ms | 48.3 ms | -0.4% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 52.0 ms | 48.4 ms | -6.9% | [-13.1%, +0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.5 ms | 19.5 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 79.9 ms | 80.4 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 49.7 ms | 49.8 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | mesh/tape 0.97x (was 1.05x) |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 25.0 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 83.2 ms | 83.8 ms | +0.7% | [+0.4%, +0.9%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.2 ms | 26.2 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ | mesh/view 0.74x |
| `MeshTape/mesh/firstHit/double/host` | 52.9 ms | 52.8 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 52.9 ms | 53.2 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.3 ms | 20.2 ms | -0.4% | [-0.8%, -0.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 87.3 ms | 86.7 ms | -0.7% | [-1.8%, +0.4%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 54.9 ms | 55.1 ms | +0.3% | [-0.8%, +1.5%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/double/host` | 27.0 ms | 27.0 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 90.6 ms | 89.8 ms | -0.8% | [-1.4%, -0.2%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.2 ms | 29.5 ms | +1.1% | [+0.5%, +1.6%] | +0.0% | ~ | mesh/view 0.69x |
| `Render/csg/frame/float/host` | 12.9 ms | 13.0 ms | +0.8% | [-1.1%, +2.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 12.9 ms | 12.8 ms | -0.5% | [-2.0%, +1.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.7 ms | 19.4 ms | -1.3% | [-2.2%, -0.4%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 13.8 ms | 13.8 ms | -0.6% | [-2.1%, +1.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.1 ms | 13.6 ms | -3.0% | [-6.1%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.4 ms | 20.7 ms | +1.6% | [-0.9%, +4.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 71.0 ms | 70.6 ms | -0.6% | [-1.2%, +0.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 74.5 ms | 73.2 ms | -1.7% | [-3.3%, -0.0%] | +0.0% | ~ |  |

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


Flagged after 2 rounds, and judged on 10 (1 cases): MeshCSG/smooth-fused/frame/float/host

These probes compiled to the same code on both sides and were not run (340 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: cd1abdfc
base-fingerprint: 91c50c297d2d352dfe4f3ff45129da1a06298321
head: 17811ceb
head-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
cases: 42
rounds: 2
reps: 3
date: 2026-12-06
-->

## Device comparison (CUDA): green

**Accepted:** -

`17811ceb` against `cd1abdfc` (cd1abdfc443f224750d6f15587577fc7aef8a536), 2026-12-06.

**VERDICT: no regression (0 major, 0 minor across 42 cases)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 42 cases

- base: cd1abdfc (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 17811ceb (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.05 ms | -0.3% | [-0.8%, +0.3%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.43 ms | -0.4% | [-0.9%, +0.0%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.32 ms | 6.30 ms | -0.4% | [-0.7%, +0.0%] | - | ~ | device 4.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.5 ms | 63.5 ms | -1.5% | [-1.9%, -1.1%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 95.2 ms | 93.0 ms | -2.3% | [-3.1%, -1.4%] | - | ~ | device 2.5x faster than the host (was 2.2x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 240 ms | 235 ms | -2.0% | [-2.9%, -1.1%] | - | ~ | device 3.6x faster than the host (was 3.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.8 ms | 24.6 ms | -0.9% | [-1.2%, -0.6%] | - | ~ | device 2.0x faster than the host; tape/fused 2.58x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 26.7 ms | -0.7% | [-2.3%, +1.0%] | - | ~ | device 2.2x faster than the host; tape/fused 3.48x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.9 ms | 65.4 ms | -0.7% | [-1.9%, +0.5%] | - | ~ | device 3.9x faster than the host; tape/fused 3.60x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.9 ms | 21.1 ms | +0.9% | [-0.9%, +2.8%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.1 ms | 38.3 ms | -2.1% | [-4.0%, -0.2%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.2 ms | 42.2 ms | -0.2% | [-4.5%, +4.3%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 538 ms | 524 ms | -2.7% | [-6.0%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 844 ms | 842 ms | -0.3% | [-3.3%, +2.7%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.95 s | 1.98 s | +1.1% | [+0.7%, +1.5%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 218 ms | 195 ms | -10.5% | [-12.1%, -8.9%] | - | faster | device 0.3x faster than the host (was 0.2x); tape/fused 2.69x (was 2.47x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 301 ms | 306 ms | +1.7% | [-0.9%, +4.4%] | - | ~ | device 0.2x faster than the host; tape/fused 2.75x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 535 ms | 534 ms | -0.1% | [-3.7%, +3.5%] | - | ~ | device 0.5x faster than the host; tape/fused 3.70x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.32 ms | +0.1% | [-0.6%, +0.8%] | - | ~ | device 15.6x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.32 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 15.6x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.15 ms | 2.13 ms | -0.6% | [-1.1%, -0.2%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 10.1x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.48x |
| `MeshTape/tape/frame/float/hostdevice` | 4.51 ms | 4.52 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.81 ms | 5.79 ms | -0.3% | [-0.9%, +0.2%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.2 ms | 30.4 ms | +0.7% | [+0.5%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.4 ms | 30.3 ms | -0.4% | [-0.8%, +0.0%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 26.0 ms | 25.9 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.5 ms | 43.3 ms | -0.4% | [-0.5%, -0.3%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.4 ms | 30.5 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 33.2 ms | 33.2 ms | -0.1% | [-1.1%, +1.0%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.4 ms | 43.4 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.3 ms | 36.1 ms | -0.5% | [-1.0%, +0.1%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Render/csg/frame/float/hostdevice` | 2.54 ms | 2.53 ms | -0.3% | [-0.5%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.52 ms | 2.52 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.14 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | device 7.8x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.68 ms | 5.69 ms | +0.2% | [-0.0%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.68 ms | 5.68 ms | -0.0% | [-0.5%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.7 ms | 25.9 ms | +0.8% | [-0.2%, +1.7%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.1 ms | 16.1 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.4x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.0 ms | 35.0 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 1.1x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5934.4 s → 5921.4 s (-0.2%), the largest peak 6141 MB → 6160 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.2 s | 13.9 s | -1.8% | 659 MB | 658 MB | -0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | -0.2% | 565 MB | 566 MB | +0.1% | ~ |
| `BVHUnion` | 26.9 s | 26.3 s | -2.3% | 1082 MB | 1082 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.9 s | 11.7 s | -1.6% | 676 MB | 677 MB | +0.0% | ~ |
| `ClosestPrimitive` | 113.7 s | 112.6 s | -1.0% | 1527 MB | 1527 MB | +0.0% | ~ |
| `ClosestSurface` | 146.1 s | 146.3 s | +0.1% | 1414 MB | 1415 MB | +0.0% | ~ |
| `ConnectedComponents` | 23.3 s | 22.9 s | -1.8% | 1084 MB | 1084 MB | +0.0% | ~ |
| `Domain` | 56.7 s | 56.5 s | -0.4% | 1131 MB | 1131 MB | +0.0% | ~ |
| `DomainObject` | 54.7 s | 54.6 s | -0.2% | 1092 MB | 1093 MB | +0.0% | ~ |
| `EBGrid` | 20.6 s | 20.7 s | +0.6% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 54.9 s | 55.7 s | +1.4% | 1312 MB | 1312 MB | +0.0% | ~ |
| `LaunchTuning` | 526.8 s | 525.9 s | -0.2% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.4 s | 22.7 s | +1.1% | 864 MB | 863 MB | -0.0% | ~ |
| `MeshCSG` | 409.0 s | 407.2 s | -0.5% | 5350 MB | 5368 MB | +0.4% | ~ |
| `MeshClosestPoint` | 19.9 s | 19.9 s | +0.0% | 816 MB | 816 MB | +0.0% | ~ |
| `MeshIngest` | 11.5 s | 11.4 s | -0.6% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.1 s | 11.0 s | -0.6% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshTape` | 779.6 s | 776.9 s | -0.3% | 6141 MB | 6160 MB | +0.3% | ~ |
| `PointCloud` | 13.2 s | 13.4 s | +1.6% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 7.9 s | -0.1% | 565 MB | 566 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.1 s | 7.1 s | -0.1% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.5 s | 11.7 s | +1.3% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.5 s | 16.2 s | -2.0% | 747 MB | 747 MB | +0.1% | ~ |
| `Ray` | 189.2 s | 188.7 s | -0.3% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 219.7 s | 218.1 s | -0.7% | 3641 MB | 3641 MB | -0.0% | ~ |
| `RayCrossing` | 453.1 s | 450.3 s | -0.6% | 3721 MB | 3722 MB | +0.0% | ~ |
| `RayParticles` | 521.6 s | 523.0 s | +0.3% | 5252 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 319.9 s | 319.6 s | -0.1% | 5014 MB | 5014 MB | +0.0% | ~ |
| `Regions` | 365.9 s | 365.2 s | -0.2% | 3852 MB | 3851 MB | -0.0% | ~ |
| `Render` | 267.3 s | 265.9 s | -0.5% | 5318 MB | 5175 MB | -2.7% | ~ |
| `RenderSection` | 286.3 s | 286.2 s | -0.0% | 5692 MB | 5709 MB | +0.3% | ~ |
| `ShapeFamilies` | 25.0 s | 25.0 s | -0.2% | 627 MB | 627 MB | +0.0% | ~ |
| `Shapes` | 24.7 s | 24.8 s | +0.4% | 640 MB | 641 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.6 s | 9.6 s | +0.2% | 566 MB | 566 MB | +0.0% | ~ |
| `SphereCloudRays` | 177.1 s | 177.5 s | +0.2% | 3695 MB | 3695 MB | -0.0% | ~ |
| `SphereContacts` | 8.9 s | 9.0 s | +0.5% | 565 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 374.6 s | 374.8 s | +0.1% | 3984 MB | 3985 MB | +0.0% | ~ |
| `Tape` | 61.8 s | 61.6 s | -0.3% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 44.5 s | 43.9 s | -1.3% | 1065 MB | 1066 MB | +0.0% | ~ |
| `Weld` | 218.0 s | 218.2 s | +0.1% | 3899 MB | 3898 MB | -0.0% | ~ |
| **all, in both** | 5934.4 s | 5921.4 s | -0.2% | 6141 MB | 6160 MB | +0.3% | ~ |

Device kernels: 246 in both, 5 changed (3 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 13872 | 1464/1216 → 1472/1216 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 13872 | 1464/1216 → 1472/1216 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 13808 → 13808 | 1464/1216 → 1472/1216 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20912 → 20912 | 2940/2372 → 2916/2372 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 20784 → 20784 | 2948/2412 → 2924/2412 | ~ |


These probes compiled to the same code on both sides and were not run (416 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
