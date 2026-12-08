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
base: 4777681e
base-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
head: 61da346f
head-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
cases: 0
rounds: 2
reps: 3
date: 2026-12-08
-->

## Host comparison: green

**Accepted:** -

`61da346f` against `4777681e` (4777681eaa4673b29fceb1a6b6eb65706cd9936e), 2026-12-08.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 921.4 s → 896.7 s (-2.7%), the largest peak 1635 MB → 1635 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.8 s | -1.3% | 634 MB | 634 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -1.6% | 531 MB | 531 MB | +0.0% | ~ |
| `BVHUnion` | 19.8 s | 19.2 s | -3.3% | 973 MB | 973 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.2 s | 7.8 s | -5.0% | 586 MB | 586 MB | +0.0% | ~ |
| `ClosestPrimitive` | 32.7 s | 31.6 s | -3.3% | 1319 MB | 1319 MB | -0.0% | ~ |
| `ClosestSurface` | 30.6 s | 29.8 s | -2.6% | 1323 MB | 1323 MB | +0.0% | ~ |
| `ConnectedComponents` | 17.2 s | 16.6 s | -3.8% | 915 MB | 914 MB | -0.1% | ~ |
| `Domain` | 20.0 s | 19.4 s | -3.0% | 1040 MB | 1040 MB | -0.1% | ~ |
| `DomainObject` | 17.8 s | 17.1 s | -4.0% | 944 MB | 944 MB | +0.1% | ~ |
| `EBGrid` | 15.3 s | 14.4 s | -6.0% | 829 MB | 829 MB | +0.0% | ~ |
| `Fused` | 26.8 s | 25.8 s | -3.6% | 1292 MB | 1291 MB | -0.0% | ~ |
| `LaunchTuning` | 42.1 s | 40.7 s | -3.3% | 1330 MB | 1330 MB | -0.0% | ~ |
| `Mesh` | 16.6 s | 15.6 s | -6.2% | 833 MB | 833 MB | -0.0% | ~ |
| `MeshCSG` | 44.9 s | 43.1 s | -4.2% | 1351 MB | 1352 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.1 s | -3.7% | 831 MB | 831 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 6.9 s | -6.0% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshReconcile` | 7.4 s | 6.9 s | -6.5% | 588 MB | 587 MB | -0.1% | ~ |
| `MeshTape` | 46.8 s | 46.0 s | -1.8% | 1381 MB | 1382 MB | +0.0% | ~ |
| `PointCloud` | 7.5 s | 7.4 s | -1.5% | 587 MB | 588 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.0 s | +4.0% | 496 MB | 496 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | +0.7% | 470 MB | 470 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.8 s | +0.0% | 523 MB | 523 MB | -0.0% | ~ |
| `QueryOrder` | 11.8 s | 11.3 s | -4.6% | 755 MB | 755 MB | +0.0% | ~ |
| `Ray` | 40.6 s | 40.6 s | +0.1% | 1339 MB | 1338 MB | -0.0% | ~ |
| `RayCSG` | 37.4 s | 35.8 s | -4.1% | 1271 MB | 1271 MB | +0.0% | ~ |
| `RayCrossing` | 51.1 s | 49.5 s | -3.0% | 1525 MB | 1525 MB | +0.0% | ~ |
| `RayParticles` | 54.8 s | 53.8 s | -1.7% | 1540 MB | 1541 MB | +0.0% | ~ |
| `RayShell` | 43.0 s | 41.6 s | -3.2% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 34.3 s | 33.0 s | -3.9% | 1298 MB | 1298 MB | -0.0% | ~ |
| `Render` | 40.7 s | 40.4 s | -0.7% | 1321 MB | 1322 MB | +0.0% | ~ |
| `RenderSection` | 33.0 s | 32.6 s | -1.1% | 1270 MB | 1270 MB | -0.0% | ~ |
| `ShapeFamilies` | 9.1 s | 8.8 s | -2.9% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 9.0 s | 9.1 s | +1.6% | 587 MB | 587 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.3 s | 5.0 s | -4.9% | 549 MB | 549 MB | +0.0% | ~ |
| `SphereCloudRays` | 32.1 s | 31.5 s | -1.8% | 1296 MB | 1297 MB | +0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -2.8% | 515 MB | 515 MB | +0.1% | ~ |
| `SurfaceParts` | 46.4 s | 45.5 s | -2.0% | 1635 MB | 1635 MB | +0.0% | ~ |
| `Tape` | 18.8 s | 18.6 s | -1.1% | 1006 MB | 1007 MB | +0.1% | ~ |
| `TapeBVHUnion` | 16.9 s | 16.4 s | -3.2% | 886 MB | 886 MB | +0.0% | ~ |
| `Weld` | 30.7 s | 30.1 s | -2.0% | 1280 MB | 1280 MB | +0.0% | ~ |
| **all, in both** | 921.4 s | 896.7 s | -2.7% | 1635 MB | 1635 MB | +0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 4777681e
base-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
head: 61da346f
head-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
cases: 0
rounds: 2
reps: 3
date: 2026-12-08
-->

## Device comparison (CUDA): green

**Accepted:** -

`61da346f` against `4777681e` (4777681eaa4673b29fceb1a6b6eb65706cd9936e), 2026-12-08.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5938.5 s → 5948.7 s (+0.2%), the largest peak 6160 MB → 6160 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.9 s | 14.1 s | +1.5% | 659 MB | 658 MB | -0.0% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | +0.6% | 566 MB | 566 MB | +0.0% | ~ |
| `BVHUnion` | 26.0 s | 26.2 s | +1.0% | 1082 MB | 1082 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.8 s | +1.0% | 676 MB | 676 MB | +0.0% | ~ |
| `ClosestPrimitive` | 112.9 s | 113.2 s | +0.2% | 1527 MB | 1527 MB | +0.0% | ~ |
| `ClosestSurface` | 146.7 s | 145.5 s | -0.8% | 1415 MB | 1415 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.5 s | 22.9 s | +1.5% | 1084 MB | 1084 MB | +0.0% | ~ |
| `Domain` | 56.6 s | 56.7 s | +0.2% | 1131 MB | 1131 MB | +0.0% | ~ |
| `DomainObject` | 54.7 s | 54.9 s | +0.5% | 1092 MB | 1092 MB | +0.0% | ~ |
| `EBGrid` | 20.3 s | 21.1 s | +3.5% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 55.0 s | 55.7 s | +1.3% | 1312 MB | 1312 MB | -0.0% | ~ |
| `LaunchTuning` | 531.6 s | 527.7 s | -0.7% | 3543 MB | 3542 MB | -0.0% | ~ |
| `Mesh` | 22.6 s | 23.0 s | +1.5% | 864 MB | 864 MB | -0.0% | ~ |
| `MeshCSG` | 409.7 s | 410.4 s | +0.2% | 5368 MB | 5368 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.0 s | 20.3 s | +1.2% | 816 MB | 816 MB | -0.0% | ~ |
| `MeshIngest` | 11.3 s | 11.2 s | -0.6% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.0 s | 11.3 s | +1.9% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshTape` | 778.1 s | 781.2 s | +0.4% | 6160 MB | 6160 MB | +0.0% | ~ |
| `PointCloud` | 13.4 s | 13.2 s | -1.1% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 8.0 s | -0.1% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 6.9 s | 7.2 s | +5.4% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.6 s | 11.9 s | +2.7% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.4 s | 16.4 s | -0.2% | 747 MB | 747 MB | -0.0% | ~ |
| `Ray` | 190.0 s | 189.7 s | -0.2% | 3454 MB | 3454 MB | +0.0% | ~ |
| `RayCSG` | 219.3 s | 219.0 s | -0.1% | 3641 MB | 3641 MB | -0.0% | ~ |
| `RayCrossing` | 451.2 s | 455.4 s | +0.9% | 3722 MB | 3721 MB | -0.0% | ~ |
| `RayParticles` | 525.2 s | 521.6 s | -0.7% | 5253 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 323.0 s | 323.0 s | -0.0% | 5015 MB | 5014 MB | -0.0% | ~ |
| `Regions` | 364.6 s | 366.4 s | +0.5% | 3852 MB | 3852 MB | -0.0% | ~ |
| `Render` | 265.4 s | 266.4 s | +0.4% | 5175 MB | 5175 MB | +0.0% | ~ |
| `RenderSection` | 284.2 s | 287.9 s | +1.3% | 5708 MB | 5708 MB | -0.0% | ~ |
| `ShapeFamilies` | 25.2 s | 24.8 s | -1.6% | 628 MB | 628 MB | +0.0% | ~ |
| `Shapes` | 24.5 s | 24.7 s | +0.8% | 641 MB | 641 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.6 s | 9.3 s | -3.0% | 566 MB | 566 MB | +0.0% | ~ |
| `SphereCloudRays` | 178.2 s | 178.5 s | +0.2% | 3695 MB | 3694 MB | -0.0% | ~ |
| `SphereContacts` | 8.8 s | 9.1 s | +2.9% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 375.7 s | 376.9 s | +0.3% | 3985 MB | 3985 MB | -0.0% | ~ |
| `Tape` | 62.3 s | 61.8 s | -0.9% | 1126 MB | 1126 MB | -0.0% | ~ |
| `TapeBVHUnion` | 44.0 s | 44.1 s | +0.2% | 1066 MB | 1066 MB | -0.0% | ~ |
| `Weld` | 218.8 s | 218.7 s | -0.1% | 3898 MB | 3898 MB | +0.0% | ~ |
| **all, in both** | 5938.5 s | 5948.7 s | +0.2% | 6160 MB | 6160 MB | +0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (458 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
