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
base: 454f96ee
base-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
head: 6726d3af
head-fingerprint: 82bcf1ebc8644ccbfd6959dcc86e00f94d24c2b2
cases: 0
rounds: 2
reps: 3
date: 2026-12-11
-->

## Host comparison: green

**Accepted:** -

`6726d3af` against `454f96ee` (454f96ee63ebfb1e8eb4917687495c0401844860), 2026-12-11.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 904.2 s → 904.1 s (-0.0%), the largest peak 1635 MB → 1634 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | -0.5% | 635 MB | 635 MB | -0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.6% | 532 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.3 s | 19.4 s | +0.7% | 974 MB | 974 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.7 s | -0.6% | 586 MB | 587 MB | +0.1% | ~ |
| `ClosestPrimitive` | 32.0 s | 32.5 s | +1.7% | 1319 MB | 1319 MB | -0.0% | ~ |
| `ClosestSurface` | 30.0 s | 30.1 s | +0.2% | 1323 MB | 1323 MB | -0.0% | ~ |
| `ConnectedComponents` | 16.5 s | 16.6 s | +0.2% | 915 MB | 915 MB | +0.0% | ~ |
| `Domain` | 19.4 s | 19.5 s | +0.2% | 1040 MB | 1040 MB | -0.0% | ~ |
| `DomainObject` | 17.5 s | 17.3 s | -1.0% | 944 MB | 944 MB | -0.0% | ~ |
| `EBGrid` | 14.6 s | 14.6 s | -0.1% | 829 MB | 829 MB | +0.0% | ~ |
| `Fused` | 26.8 s | 26.1 s | -2.6% | 1292 MB | 1292 MB | -0.0% | ~ |
| `LaunchTuning` | 41.4 s | 41.2 s | -0.5% | 1330 MB | 1330 MB | +0.0% | ~ |
| `Mesh` | 16.1 s | 16.3 s | +1.3% | 833 MB | 833 MB | +0.0% | ~ |
| `MeshCSG` | 43.5 s | 43.9 s | +1.0% | 1352 MB | 1352 MB | -0.0% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.3 s | -1.6% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.3 s | 7.3 s | -0.4% | 586 MB | 586 MB | +0.1% | ~ |
| `MeshReconcile` | 7.0 s | 7.0 s | +0.0% | 587 MB | 588 MB | +0.1% | ~ |
| `MeshTape` | 46.3 s | 45.8 s | -1.1% | 1382 MB | 1382 MB | -0.0% | ~ |
| `PointCloud` | 7.5 s | 7.7 s | +2.9% | 588 MB | 588 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.0 s | +1.3% | 496 MB | 496 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | +0.2% | 470 MB | 470 MB | +0.1% | ~ |
| `Profiles` | 4.9 s | 4.8 s | -2.6% | 524 MB | 524 MB | +0.0% | ~ |
| `QueryOrder` | 11.7 s | 11.5 s | -1.9% | 755 MB | 755 MB | -0.0% | ~ |
| `Ray` | 40.3 s | 40.2 s | -0.2% | 1339 MB | 1338 MB | -0.0% | ~ |
| `RayCSG` | 36.2 s | 36.7 s | +1.5% | 1271 MB | 1271 MB | -0.0% | ~ |
| `RayCrossing` | 50.4 s | 50.9 s | +1.0% | 1525 MB | 1525 MB | +0.0% | ~ |
| `RayParticles` | 54.2 s | 53.7 s | -1.0% | 1540 MB | 1541 MB | +0.0% | ~ |
| `RayShell` | 42.3 s | 42.5 s | +0.5% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 33.4 s | 32.9 s | -1.5% | 1298 MB | 1298 MB | +0.0% | ~ |
| `Render` | 39.9 s | 40.3 s | +0.8% | 1322 MB | 1321 MB | -0.0% | ~ |
| `RenderSection` | 32.6 s | 32.7 s | +0.3% | 1270 MB | 1270 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.8 s | -0.1% | 584 MB | 584 MB | -0.0% | ~ |
| `Shapes` | 9.0 s | 9.0 s | +0.8% | 587 MB | 587 MB | -0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | -0.5% | 549 MB | 549 MB | +0.0% | ~ |
| `SphereCloudRays` | 31.4 s | 31.5 s | +0.3% | 1297 MB | 1297 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | +0.8% | 515 MB | 515 MB | -0.1% | ~ |
| `SurfaceParts` | 45.4 s | 45.3 s | -0.4% | 1635 MB | 1634 MB | -0.0% | ~ |
| `Tape` | 18.4 s | 18.4 s | -0.3% | 1006 MB | 1006 MB | -0.0% | ~ |
| `TapeBVHUnion` | 16.7 s | 16.7 s | +0.5% | 885 MB | 886 MB | +0.1% | ~ |
| `Weld` | 30.0 s | 29.9 s | -0.2% | 1280 MB | 1279 MB | -0.0% | ~ |
| **all, in both** | 904.2 s | 904.1 s | -0.0% | 1635 MB | 1634 MB | -0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 454f96ee
base-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
head: 6726d3af
head-fingerprint: 82bcf1ebc8644ccbfd6959dcc86e00f94d24c2b2
cases: 0
rounds: 2
reps: 3
date: 2026-12-11
-->

## Device comparison (CUDA): green

**Accepted:** -

`6726d3af` against `454f96ee` (454f96ee63ebfb1e8eb4917687495c0401844860), 2026-12-11.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5930.0 s → 5936.5 s (+0.1%), the largest peak 6160 MB → 6159 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 14.1 s | +0.5% | 658 MB | 658 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.5 s | -1.5% | 566 MB | 566 MB | -0.0% | ~ |
| `BVHUnion` | 26.0 s | 26.3 s | +1.1% | 1082 MB | 1082 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.8 s | +0.1% | 676 MB | 676 MB | +0.0% | ~ |
| `ClosestPrimitive` | 112.1 s | 113.2 s | +1.0% | 1526 MB | 1527 MB | +0.0% | ~ |
| `ClosestSurface` | 145.6 s | 146.2 s | +0.4% | 1414 MB | 1414 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.6 s | 23.2 s | +2.5% | 1084 MB | 1084 MB | -0.0% | ~ |
| `Domain` | 57.0 s | 56.1 s | -1.5% | 1131 MB | 1131 MB | -0.0% | ~ |
| `DomainObject` | 54.3 s | 54.5 s | +0.3% | 1092 MB | 1092 MB | +0.0% | ~ |
| `EBGrid` | 20.1 s | 20.8 s | +3.6% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 54.6 s | 54.8 s | +0.5% | 1312 MB | 1312 MB | +0.0% | ~ |
| `LaunchTuning` | 527.2 s | 525.6 s | -0.3% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.4 s | 22.8 s | +1.5% | 864 MB | 863 MB | -0.0% | ~ |
| `MeshCSG` | 409.6 s | 409.1 s | -0.1% | 5369 MB | 5368 MB | -0.0% | ~ |
| `MeshClosestPoint` | 19.9 s | 20.1 s | +1.0% | 816 MB | 816 MB | -0.0% | ~ |
| `MeshIngest` | 11.2 s | 11.5 s | +3.0% | 590 MB | 590 MB | -0.0% | ~ |
| `MeshReconcile` | 11.1 s | 10.9 s | -2.6% | 567 MB | 567 MB | +0.0% | ~ |
| `MeshTape` | 778.1 s | 777.1 s | -0.1% | 6160 MB | 6159 MB | -0.0% | ~ |
| `PointCloud` | 13.4 s | 13.3 s | -0.6% | 620 MB | 620 MB | -0.0% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 7.9 s | +0.5% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.2 s | 7.0 s | -2.3% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.5 s | 11.7 s | +2.5% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.6 s | -1.5% | 747 MB | 747 MB | +0.0% | ~ |
| `Ray` | 191.2 s | 189.0 s | -1.1% | 3454 MB | 3454 MB | +0.0% | ~ |
| `RayCSG` | 219.1 s | 221.3 s | +1.0% | 3641 MB | 3641 MB | -0.0% | ~ |
| `RayCrossing` | 456.2 s | 451.0 s | -1.1% | 3722 MB | 3722 MB | -0.0% | ~ |
| `RayParticles` | 521.3 s | 525.4 s | +0.8% | 5252 MB | 5252 MB | -0.0% | ~ |
| `RayShell` | 321.2 s | 320.3 s | -0.3% | 5014 MB | 5015 MB | +0.0% | ~ |
| `Regions` | 365.4 s | 366.0 s | +0.2% | 3852 MB | 3852 MB | +0.0% | ~ |
| `Render` | 265.7 s | 265.8 s | +0.0% | 5175 MB | 5175 MB | +0.0% | ~ |
| `RenderSection` | 288.3 s | 287.3 s | -0.3% | 5708 MB | 5708 MB | -0.0% | ~ |
| `ShapeFamilies` | 25.7 s | 24.9 s | -3.2% | 628 MB | 628 MB | +0.0% | ~ |
| `Shapes` | 24.8 s | 24.5 s | -1.5% | 640 MB | 640 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.5 s | 9.4 s | -1.4% | 566 MB | 566 MB | +0.0% | ~ |
| `SphereCloudRays` | 177.1 s | 178.1 s | +0.5% | 3694 MB | 3695 MB | +0.0% | ~ |
| `SphereContacts` | 8.6 s | 9.1 s | +6.5% | 566 MB | 566 MB | -0.0% | ~ |
| `SurfaceParts` | 371.9 s | 377.0 s | +1.4% | 3985 MB | 3984 MB | -0.0% | ~ |
| `Tape` | 60.7 s | 62.7 s | +3.3% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 43.2 s | 44.8 s | +3.7% | 1066 MB | 1066 MB | -0.0% | ~ |
| `Weld` | 218.0 s | 217.8 s | -0.1% | 3899 MB | 3899 MB | +0.0% | ~ |
| **all, in both** | 5930.0 s | 5936.5 s | +0.1% | 6160 MB | 6159 MB | -0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (458 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
