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
base: b248c90f
base-fingerprint: d02ad921d77bbc0c8c1a4a9b0068f67c50ba750d
head: da3b3a3a
head-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
cases: 0
rounds: 2
reps: 3
date: 2026-12-12
-->

## Host comparison: green

**Accepted:** -

`da3b3a3a` against `b248c90f` (b248c90faf2b629846faa60bf882db035e4c55c3), 2026-12-12.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 897.5 s → 902.7 s (+0.6%), the largest peak 1634 MB → 1634 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | +0.3% | 635 MB | 634 MB | -0.1% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.2% | 531 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.1 s | 19.2 s | +0.2% | 973 MB | 974 MB | +0.1% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | -0.1% | 586 MB | 586 MB | +0.0% | ~ |
| `ClosestPrimitive` | 31.7 s | 32.2 s | +1.5% | 1318 MB | 1317 MB | -0.1% | ~ |
| `ClosestSurface` | 29.7 s | 30.0 s | +0.8% | 1323 MB | 1324 MB | +0.1% | ~ |
| `ConnectedComponents` | 16.8 s | 16.7 s | -0.6% | 914 MB | 915 MB | +0.0% | ~ |
| `Domain` | 19.4 s | 19.6 s | +0.9% | 1040 MB | 1039 MB | -0.0% | ~ |
| `DomainObject` | 17.2 s | 17.5 s | +1.4% | 942 MB | 944 MB | +0.1% | ~ |
| `EBGrid` | 14.5 s | 14.6 s | +0.9% | 830 MB | 830 MB | +0.1% | ~ |
| `Fused` | 25.9 s | 26.5 s | +2.4% | 1291 MB | 1290 MB | -0.0% | ~ |
| `LaunchTuning` | 40.9 s | 41.6 s | +1.9% | 1330 MB | 1330 MB | +0.0% | ~ |
| `Mesh` | 15.7 s | 16.2 s | +3.0% | 833 MB | 832 MB | -0.1% | ~ |
| `MeshCSG` | 42.9 s | 43.6 s | +1.5% | 1352 MB | 1351 MB | -0.1% | ~ |
| `MeshClosestPoint` | 14.2 s | 14.7 s | +3.2% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.0 s | 7.1 s | +1.8% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshReconcile` | 7.1 s | 6.9 s | -2.5% | 588 MB | 588 MB | +0.0% | ~ |
| `MeshTape` | 45.5 s | 45.9 s | +0.8% | 1381 MB | 1382 MB | +0.0% | ~ |
| `PointCloud` | 7.6 s | 7.5 s | -1.7% | 587 MB | 588 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -2.0% | 496 MB | 496 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.3 s | 3.4 s | +1.8% | 470 MB | 470 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.7 s | -1.1% | 523 MB | 524 MB | +0.1% | ~ |
| `QueryOrder` | 11.6 s | 11.7 s | +0.9% | 755 MB | 755 MB | +0.1% | ~ |
| `Ray` | 40.1 s | 39.8 s | -0.6% | 1338 MB | 1338 MB | +0.0% | ~ |
| `RayCSG` | 35.8 s | 36.8 s | +2.6% | 1271 MB | 1271 MB | -0.1% | ~ |
| `RayCrossing` | 50.1 s | 50.5 s | +0.8% | 1525 MB | 1525 MB | -0.0% | ~ |
| `RayParticles` | 53.6 s | 53.4 s | -0.2% | 1541 MB | 1541 MB | +0.0% | ~ |
| `RayShell` | 42.2 s | 42.2 s | +0.0% | 1320 MB | 1320 MB | -0.0% | ~ |
| `Regions` | 33.4 s | 33.2 s | -0.6% | 1298 MB | 1298 MB | -0.1% | ~ |
| `Render` | 39.9 s | 40.3 s | +1.0% | 1322 MB | 1321 MB | -0.0% | ~ |
| `RenderSection` | 32.7 s | 32.7 s | +0.1% | 1270 MB | 1270 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.8 s | +1.3% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 9.1 s | 8.8 s | -2.6% | 587 MB | 587 MB | +0.1% | ~ |
| `SphereCloudBVH` | 4.9 s | 5.0 s | +2.6% | 549 MB | 549 MB | -0.0% | ~ |
| `SphereCloudRays` | 31.5 s | 31.5 s | -0.1% | 1296 MB | 1296 MB | +0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -1.9% | 514 MB | 514 MB | -0.1% | ~ |
| `SurfaceParts` | 45.4 s | 45.4 s | +0.1% | 1634 MB | 1634 MB | -0.0% | ~ |
| `Tape` | 18.3 s | 18.4 s | +0.4% | 1006 MB | 1006 MB | -0.0% | ~ |
| `TapeBVHUnion` | 16.3 s | 16.3 s | +0.1% | 885 MB | 885 MB | +0.0% | ~ |
| `Weld` | 30.1 s | 29.9 s | -0.8% | 1280 MB | 1280 MB | +0.0% | ~ |
| **all, in both** | 897.5 s | 902.7 s | +0.6% | 1634 MB | 1634 MB | -0.0% | ~ |


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: b248c90f
base-fingerprint: d02ad921d77bbc0c8c1a4a9b0068f67c50ba750d
head: da3b3a3a
head-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
cases: 0
rounds: 2
reps: 3
date: 2026-12-12
-->

## Device comparison (CUDA): green

**Accepted:** -

`da3b3a3a` against `b248c90f` (b248c90faf2b629846faa60bf882db035e4c55c3), 2026-12-12.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5934.0 s → 5923.4 s (-0.2%), the largest peak 6160 MB → 6160 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.9 s | 13.9 s | -0.0% | 658 MB | 658 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | +0.3% | 566 MB | 566 MB | -0.0% | ~ |
| `BVHUnion` | 26.0 s | 26.3 s | +0.9% | 1082 MB | 1082 MB | -0.0% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.7 s | +0.2% | 676 MB | 676 MB | -0.0% | ~ |
| `ClosestPrimitive` | 112.6 s | 113.5 s | +0.8% | 1526 MB | 1526 MB | -0.0% | ~ |
| `ClosestSurface` | 145.9 s | 145.8 s | -0.1% | 1415 MB | 1415 MB | -0.0% | ~ |
| `ConnectedComponents` | 22.7 s | 22.9 s | +0.9% | 1084 MB | 1084 MB | +0.0% | ~ |
| `Domain` | 56.4 s | 57.2 s | +1.3% | 1131 MB | 1131 MB | +0.0% | ~ |
| `DomainObject` | 54.7 s | 55.0 s | +0.6% | 1092 MB | 1092 MB | -0.0% | ~ |
| `EBGrid` | 20.8 s | 21.0 s | +1.2% | 806 MB | 806 MB | +0.0% | ~ |
| `Fused` | 55.1 s | 54.9 s | -0.3% | 1312 MB | 1312 MB | +0.0% | ~ |
| `LaunchTuning` | 525.0 s | 523.0 s | -0.4% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.7 s | 22.7 s | -0.1% | 863 MB | 864 MB | +0.0% | ~ |
| `MeshCSG` | 411.1 s | 409.9 s | -0.3% | 5368 MB | 5368 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.2 s | 19.9 s | -1.1% | 816 MB | 816 MB | -0.0% | ~ |
| `MeshIngest` | 11.5 s | 11.5 s | +0.3% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.2 s | 11.3 s | +1.3% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshTape` | 778.0 s | 778.3 s | +0.0% | 6160 MB | 6160 MB | +0.0% | ~ |
| `PointCloud` | 13.5 s | 13.2 s | -1.9% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 7.9 s | +0.2% | 566 MB | 566 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 6.8 s | 7.2 s | +4.8% | 566 MB | 566 MB | -0.0% | ~ |
| `Profiles` | 11.6 s | 11.8 s | +1.6% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.8 s | -0.1% | 747 MB | 747 MB | +0.0% | ~ |
| `Ray` | 189.1 s | 189.0 s | -0.0% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 220.1 s | 218.1 s | -0.9% | 3641 MB | 3641 MB | +0.0% | ~ |
| `RayCrossing` | 453.3 s | 454.5 s | +0.3% | 3722 MB | 3722 MB | -0.0% | ~ |
| `RayParticles` | 521.9 s | 521.0 s | -0.2% | 5252 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 322.6 s | 321.6 s | -0.3% | 5014 MB | 5014 MB | +0.0% | ~ |
| `Regions` | 364.9 s | 363.5 s | -0.4% | 3852 MB | 3852 MB | +0.0% | ~ |
| `Render` | 268.3 s | 266.3 s | -0.7% | 5174 MB | 5174 MB | +0.0% | ~ |
| `RenderSection` | 284.9 s | 283.8 s | -0.4% | 5708 MB | 5708 MB | +0.0% | ~ |
| `ShapeFamilies` | 25.1 s | 25.3 s | +0.8% | 628 MB | 628 MB | +0.0% | ~ |
| `Shapes` | 24.7 s | 24.7 s | +0.0% | 641 MB | 641 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.7 s | 9.3 s | -4.1% | 566 MB | 566 MB | -0.0% | ~ |
| `SphereCloudRays` | 176.6 s | 177.3 s | +0.4% | 3695 MB | 3695 MB | +0.0% | ~ |
| `SphereContacts` | 9.1 s | 8.9 s | -3.0% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 375.4 s | 374.2 s | -0.3% | 3984 MB | 3985 MB | +0.0% | ~ |
| `Tape` | 61.6 s | 61.6 s | +0.1% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 44.4 s | 43.5 s | -1.9% | 1066 MB | 1066 MB | +0.0% | ~ |
| `Weld` | 218.7 s | 217.2 s | -0.7% | 3898 MB | 3898 MB | +0.0% | ~ |
| **all, in both** | 5934.0 s | 5923.4 s | -0.2% | 6160 MB | 6160 MB | +0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (458 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
