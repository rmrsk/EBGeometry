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
base: 1c8c2bbf
base-fingerprint: 82bcf1ebc8644ccbfd6959dcc86e00f94d24c2b2
head: 4c343721
head-fingerprint: d02ad921d77bbc0c8c1a4a9b0068f67c50ba750d
cases: 0
rounds: 2
reps: 3
date: 2026-12-12
-->

## Host comparison: green

**Accepted:** -

`4c343721` against `1c8c2bbf` (1c8c2bbf664761d2db88063c4e6a64b4acf9183e), 2026-12-12.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 894.6 s → 901.5 s (+0.8%), the largest peak 1635 MB → 1635 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | -0.3% | 635 MB | 635 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | +0.3% | 532 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.1 s | 19.3 s | +1.1% | 974 MB | 974 MB | -0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | -0.6% | 587 MB | 587 MB | -0.0% | ~ |
| `ClosestPrimitive` | 31.6 s | 32.0 s | +1.0% | 1318 MB | 1318 MB | +0.0% | ~ |
| `ClosestSurface` | 29.7 s | 29.9 s | +0.9% | 1324 MB | 1324 MB | +0.0% | ~ |
| `ConnectedComponents` | 16.6 s | 16.8 s | +1.4% | 915 MB | 915 MB | +0.0% | ~ |
| `Domain` | 19.4 s | 19.5 s | +0.6% | 1040 MB | 1041 MB | +0.1% | ~ |
| `DomainObject` | 17.1 s | 17.4 s | +2.0% | 944 MB | 944 MB | -0.0% | ~ |
| `EBGrid` | 14.5 s | 14.8 s | +2.5% | 830 MB | 830 MB | +0.0% | ~ |
| `Fused` | 25.7 s | 26.4 s | +2.6% | 1292 MB | 1292 MB | -0.0% | ~ |
| `LaunchTuning` | 41.0 s | 41.8 s | +1.8% | 1330 MB | 1330 MB | -0.0% | ~ |
| `Mesh` | 15.5 s | 16.0 s | +3.4% | 834 MB | 833 MB | -0.1% | ~ |
| `MeshCSG` | 43.0 s | 43.5 s | +1.2% | 1352 MB | 1352 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.0 s | 14.3 s | +2.4% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.0 s | 7.3 s | +5.2% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshReconcile` | 6.9 s | 7.0 s | +0.5% | 588 MB | 588 MB | -0.1% | ~ |
| `MeshTape` | 45.3 s | 46.4 s | +2.5% | 1382 MB | 1382 MB | +0.0% | ~ |
| `PointCloud` | 7.5 s | 7.5 s | -0.7% | 588 MB | 588 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -2.6% | 497 MB | 496 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.3 s | -3.6% | 471 MB | 470 MB | -0.1% | ~ |
| `Profiles` | 4.8 s | 4.7 s | -1.7% | 524 MB | 524 MB | -0.0% | ~ |
| `QueryOrder` | 11.4 s | 11.6 s | +1.1% | 756 MB | 755 MB | -0.0% | ~ |
| `Ray` | 39.5 s | 40.0 s | +1.3% | 1339 MB | 1338 MB | -0.0% | ~ |
| `RayCSG` | 36.2 s | 36.1 s | -0.4% | 1271 MB | 1271 MB | +0.0% | ~ |
| `RayCrossing` | 50.1 s | 50.2 s | +0.1% | 1525 MB | 1525 MB | -0.0% | ~ |
| `RayParticles` | 53.3 s | 53.3 s | +0.1% | 1541 MB | 1541 MB | +0.0% | ~ |
| `RayShell` | 42.4 s | 41.9 s | -1.0% | 1320 MB | 1320 MB | +0.1% | ~ |
| `Regions` | 33.0 s | 33.2 s | +0.5% | 1299 MB | 1298 MB | -0.0% | ~ |
| `Render` | 39.6 s | 39.8 s | +0.4% | 1322 MB | 1322 MB | -0.0% | ~ |
| `RenderSection` | 32.9 s | 32.6 s | -0.9% | 1271 MB | 1271 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.6 s | -2.3% | 584 MB | 584 MB | -0.0% | ~ |
| `Shapes` | 8.8 s | 9.0 s | +2.8% | 587 MB | 587 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | +1.0% | 550 MB | 549 MB | -0.0% | ~ |
| `SphereCloudRays` | 31.3 s | 31.7 s | +1.2% | 1297 MB | 1297 MB | +0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.4 s | -0.5% | 515 MB | 515 MB | -0.0% | ~ |
| `SurfaceParts` | 45.2 s | 45.3 s | +0.3% | 1635 MB | 1635 MB | +0.0% | ~ |
| `Tape` | 18.6 s | 18.5 s | -0.6% | 1007 MB | 1007 MB | +0.0% | ~ |
| `TapeBVHUnion` | 16.3 s | 16.6 s | +2.2% | 886 MB | 886 MB | +0.0% | ~ |
| `Weld` | 29.8 s | 30.0 s | +0.5% | 1280 MB | 1280 MB | -0.0% | ~ |
| **all, in both** | 894.6 s | 901.5 s | +0.8% | 1635 MB | 1635 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 1c8c2bbf
base-fingerprint: 82bcf1ebc8644ccbfd6959dcc86e00f94d24c2b2
head: 4c343721
head-fingerprint: d02ad921d77bbc0c8c1a4a9b0068f67c50ba750d
cases: 0
rounds: 2
reps: 3
date: 2026-12-12
-->

## Device comparison (CUDA): green

**Accepted:** -

`4c343721` against `1c8c2bbf` (1c8c2bbf664761d2db88063c4e6a64b4acf9183e), 2026-12-12.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5940.0 s → 5924.9 s (-0.3%), the largest peak 6160 MB → 6160 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 13.9 s | -0.4% | 658 MB | 658 MB | +0.0% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | -0.8% | 566 MB | 566 MB | +0.0% | ~ |
| `BVHUnion` | 26.2 s | 26.2 s | +0.0% | 1082 MB | 1082 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.7 s | -0.3% | 676 MB | 676 MB | +0.0% | ~ |
| `ClosestPrimitive` | 112.5 s | 113.4 s | +0.8% | 1526 MB | 1526 MB | +0.0% | ~ |
| `ClosestSurface` | 145.7 s | 146.3 s | +0.4% | 1415 MB | 1415 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.6 s | 22.8 s | +0.8% | 1084 MB | 1084 MB | +0.0% | ~ |
| `Domain` | 56.1 s | 57.2 s | +1.8% | 1131 MB | 1131 MB | +0.0% | ~ |
| `DomainObject` | 54.7 s | 55.0 s | +0.5% | 1092 MB | 1092 MB | +0.0% | ~ |
| `EBGrid` | 20.6 s | 20.6 s | -0.3% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 55.7 s | 55.2 s | -0.8% | 1312 MB | 1312 MB | -0.0% | ~ |
| `LaunchTuning` | 524.1 s | 524.6 s | +0.1% | 3542 MB | 3542 MB | -0.0% | ~ |
| `Mesh` | 22.6 s | 22.8 s | +1.0% | 864 MB | 864 MB | +0.0% | ~ |
| `MeshCSG` | 410.0 s | 408.8 s | -0.3% | 5368 MB | 5368 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.1 s | 19.7 s | -1.7% | 816 MB | 816 MB | -0.0% | ~ |
| `MeshIngest` | 11.2 s | 11.3 s | +1.1% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.2 s | 11.4 s | +1.6% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshTape` | 779.8 s | 775.9 s | -0.5% | 6160 MB | 6160 MB | -0.0% | ~ |
| `PointCloud` | 13.4 s | 13.1 s | -2.5% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 7.8 s | -2.8% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.2 s | 7.2 s | +0.6% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 12.0 s | 11.4 s | -4.7% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.3 s | 16.8 s | +3.3% | 747 MB | 747 MB | +0.0% | ~ |
| `Ray` | 188.9 s | 188.8 s | -0.1% | 3453 MB | 3454 MB | +0.0% | ~ |
| `RayCSG` | 221.1 s | 219.2 s | -0.9% | 3641 MB | 3641 MB | +0.0% | ~ |
| `RayCrossing` | 452.7 s | 455.5 s | +0.6% | 3722 MB | 3722 MB | +0.0% | ~ |
| `RayParticles` | 522.8 s | 518.5 s | -0.8% | 5252 MB | 5253 MB | +0.0% | ~ |
| `RayShell` | 322.6 s | 321.8 s | -0.2% | 5014 MB | 5015 MB | +0.0% | ~ |
| `Regions` | 365.9 s | 364.9 s | -0.3% | 3852 MB | 3852 MB | +0.0% | ~ |
| `Render` | 266.7 s | 266.6 s | -0.0% | 5175 MB | 5175 MB | +0.0% | ~ |
| `RenderSection` | 285.8 s | 286.3 s | +0.2% | 5707 MB | 5708 MB | +0.0% | ~ |
| `ShapeFamilies` | 25.4 s | 25.5 s | +0.5% | 628 MB | 628 MB | +0.0% | ~ |
| `Shapes` | 24.9 s | 24.1 s | -3.2% | 641 MB | 641 MB | -0.0% | ~ |
| `SphereCloudBVH` | 9.7 s | 9.8 s | +1.9% | 566 MB | 565 MB | -0.1% | ~ |
| `SphereCloudRays` | 178.3 s | 177.3 s | -0.6% | 3695 MB | 3694 MB | -0.0% | ~ |
| `SphereContacts` | 9.0 s | 9.0 s | +0.2% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 377.2 s | 372.9 s | -1.1% | 3984 MB | 3984 MB | +0.0% | ~ |
| `Tape` | 61.5 s | 61.3 s | -0.3% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 44.3 s | 44.1 s | -0.5% | 1066 MB | 1066 MB | +0.0% | ~ |
| `Weld` | 219.8 s | 218.3 s | -0.7% | 3898 MB | 3899 MB | +0.0% | ~ |
| **all, in both** | 5940.0 s | 5924.9 s | -0.3% | 6160 MB | 6160 MB | -0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (458 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
