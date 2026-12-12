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
base: f4362480
base-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
head: ab2802af
head-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
cases: 0
rounds: 2
reps: 3
date: 2026-12-12
-->

## Host comparison: green

**Accepted:** -

`ab2802af` against `f4362480` (f4362480018496ef358f512191e9523c5537444d), 2026-12-12.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 897.1 s → 903.7 s (+0.7%), the largest peak 1634 MB → 1634 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.8 s | +0.7% | 634 MB | 634 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | +0.3% | 531 MB | 531 MB | -0.0% | ~ |
| `BVHUnion` | 19.2 s | 19.2 s | -0.1% | 973 MB | 974 MB | +0.1% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | -0.2% | 587 MB | 587 MB | +0.0% | ~ |
| `ClosestPrimitive` | 31.9 s | 32.4 s | +1.5% | 1318 MB | 1318 MB | -0.0% | ~ |
| `ClosestSurface` | 29.7 s | 30.3 s | +2.1% | 1323 MB | 1323 MB | +0.0% | ~ |
| `ConnectedComponents` | 16.6 s | 16.6 s | -0.3% | 915 MB | 914 MB | -0.0% | ~ |
| `Domain` | 19.5 s | 19.5 s | +0.2% | 1039 MB | 1039 MB | +0.0% | ~ |
| `DomainObject` | 17.2 s | 17.4 s | +0.8% | 943 MB | 943 MB | -0.0% | ~ |
| `EBGrid` | 14.5 s | 14.7 s | +1.5% | 829 MB | 830 MB | +0.1% | ~ |
| `Fused` | 25.9 s | 26.3 s | +1.4% | 1291 MB | 1291 MB | -0.0% | ~ |
| `LaunchTuning` | 40.7 s | 41.4 s | +1.8% | 1329 MB | 1329 MB | +0.0% | ~ |
| `Mesh` | 15.6 s | 15.9 s | +1.9% | 833 MB | 832 MB | -0.1% | ~ |
| `MeshCSG` | 43.1 s | 43.5 s | +0.8% | 1351 MB | 1351 MB | -0.0% | ~ |
| `MeshClosestPoint` | 14.1 s | 14.2 s | +1.3% | 831 MB | 832 MB | +0.1% | ~ |
| `MeshIngest` | 7.0 s | 7.2 s | +2.9% | 586 MB | 586 MB | +0.1% | ~ |
| `MeshReconcile` | 7.0 s | 7.1 s | +1.5% | 588 MB | 587 MB | -0.1% | ~ |
| `MeshTape` | 46.1 s | 46.5 s | +0.9% | 1382 MB | 1382 MB | +0.0% | ~ |
| `PointCloud` | 7.4 s | 7.5 s | +1.1% | 587 MB | 587 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -0.1% | 496 MB | 496 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.3 s | -1.7% | 470 MB | 470 MB | -0.0% | ~ |
| `Profiles` | 4.7 s | 4.9 s | +2.9% | 524 MB | 523 MB | -0.1% | ~ |
| `QueryOrder` | 11.5 s | 11.6 s | +0.5% | 755 MB | 755 MB | +0.0% | ~ |
| `Ray` | 39.7 s | 39.8 s | +0.3% | 1338 MB | 1338 MB | +0.0% | ~ |
| `RayCSG` | 35.9 s | 36.0 s | +0.4% | 1271 MB | 1270 MB | -0.0% | ~ |
| `RayCrossing` | 50.0 s | 49.9 s | -0.4% | 1525 MB | 1525 MB | -0.0% | ~ |
| `RayParticles` | 53.6 s | 53.9 s | +0.6% | 1540 MB | 1540 MB | -0.0% | ~ |
| `RayShell` | 41.7 s | 42.6 s | +2.1% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 33.4 s | 33.5 s | +0.4% | 1298 MB | 1298 MB | +0.0% | ~ |
| `Render` | 40.1 s | 40.5 s | +0.9% | 1322 MB | 1322 MB | -0.0% | ~ |
| `RenderSection` | 32.7 s | 32.9 s | +0.5% | 1270 MB | 1270 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.9 s | +2.4% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 9.0 s | 8.9 s | -0.1% | 587 MB | 586 MB | -0.1% | ~ |
| `SphereCloudBVH` | 4.9 s | 5.0 s | +1.6% | 549 MB | 549 MB | +0.0% | ~ |
| `SphereCloudRays` | 31.3 s | 31.6 s | +1.0% | 1296 MB | 1296 MB | -0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.6 s | +4.3% | 514 MB | 515 MB | +0.1% | ~ |
| `SurfaceParts` | 45.7 s | 45.4 s | -0.6% | 1634 MB | 1634 MB | +0.0% | ~ |
| `Tape` | 18.5 s | 18.3 s | -0.8% | 1006 MB | 1006 MB | +0.1% | ~ |
| `TapeBVHUnion` | 16.4 s | 16.4 s | -0.2% | 885 MB | 885 MB | +0.0% | ~ |
| `Weld` | 30.0 s | 29.9 s | -0.3% | 1280 MB | 1280 MB | +0.0% | ~ |
| **all, in both** | 897.1 s | 903.7 s | +0.7% | 1634 MB | 1634 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: f4362480
base-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
head: ab2802af
head-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
cases: 0
rounds: 2
reps: 3
date: 2026-12-12
-->

## Device comparison (CUDA): green

**Accepted:** -

`ab2802af` against `f4362480` (f4362480018496ef358f512191e9523c5537444d), 2026-12-12.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5927.6 s → 5919.5 s (-0.1%), the largest peak 6160 MB → 6160 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 14.0 s | +0.2% | 659 MB | 659 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.5 s | -1.0% | 566 MB | 566 MB | +0.0% | ~ |
| `BVHUnion` | 26.4 s | 26.2 s | -0.7% | 1082 MB | 1082 MB | -0.0% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.7 s | -0.1% | 676 MB | 676 MB | +0.0% | ~ |
| `ClosestPrimitive` | 113.6 s | 113.4 s | -0.2% | 1526 MB | 1526 MB | -0.0% | ~ |
| `ClosestSurface` | 145.7 s | 146.2 s | +0.4% | 1414 MB | 1414 MB | -0.0% | ~ |
| `ConnectedComponents` | 22.9 s | 23.0 s | +0.4% | 1084 MB | 1083 MB | -0.0% | ~ |
| `Domain` | 56.7 s | 56.4 s | -0.7% | 1131 MB | 1131 MB | +0.0% | ~ |
| `DomainObject` | 54.8 s | 54.9 s | +0.2% | 1092 MB | 1092 MB | +0.0% | ~ |
| `EBGrid` | 20.5 s | 20.6 s | +0.4% | 806 MB | 806 MB | +0.1% | ~ |
| `Fused` | 54.7 s | 55.1 s | +0.7% | 1312 MB | 1312 MB | +0.0% | ~ |
| `LaunchTuning` | 524.6 s | 524.9 s | +0.0% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.7 s | 23.0 s | +1.2% | 864 MB | 863 MB | -0.1% | ~ |
| `MeshCSG` | 408.9 s | 407.5 s | -0.3% | 5368 MB | 5368 MB | +0.0% | ~ |
| `MeshClosestPoint` | 20.0 s | 20.0 s | -0.4% | 816 MB | 816 MB | -0.0% | ~ |
| `MeshIngest` | 11.5 s | 11.4 s | -0.3% | 590 MB | 590 MB | +0.0% | ~ |
| `MeshReconcile` | 11.2 s | 11.2 s | +0.0% | 568 MB | 568 MB | -0.0% | ~ |
| `MeshTape` | 778.2 s | 776.8 s | -0.2% | 6160 MB | 6160 MB | -0.0% | ~ |
| `PointCloud` | 13.2 s | 13.6 s | +2.7% | 620 MB | 620 MB | -0.0% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 7.9 s | +0.3% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.0 s | 7.0 s | +0.1% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.7 s | 11.5 s | -1.3% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.6 s | 16.9 s | +1.9% | 747 MB | 747 MB | -0.0% | ~ |
| `Ray` | 190.5 s | 189.1 s | -0.7% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 218.5 s | 217.8 s | -0.3% | 3641 MB | 3641 MB | +0.0% | ~ |
| `RayCrossing` | 453.6 s | 452.5 s | -0.3% | 3721 MB | 3722 MB | +0.0% | ~ |
| `RayParticles` | 521.1 s | 519.9 s | -0.2% | 5252 MB | 5252 MB | +0.0% | ~ |
| `RayShell` | 320.9 s | 321.4 s | +0.2% | 5014 MB | 5014 MB | -0.0% | ~ |
| `Regions` | 363.5 s | 364.3 s | +0.2% | 3851 MB | 3852 MB | +0.0% | ~ |
| `Render` | 266.1 s | 265.8 s | -0.1% | 5174 MB | 5175 MB | +0.0% | ~ |
| `RenderSection` | 286.1 s | 284.8 s | -0.5% | 5708 MB | 5708 MB | -0.0% | ~ |
| `ShapeFamilies` | 25.3 s | 25.4 s | +0.3% | 627 MB | 628 MB | +0.0% | ~ |
| `Shapes` | 24.4 s | 24.3 s | -0.3% | 641 MB | 641 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.6 s | 9.6 s | -0.4% | 566 MB | 566 MB | +0.0% | ~ |
| `SphereCloudRays` | 177.9 s | 176.8 s | -0.6% | 3695 MB | 3695 MB | +0.0% | ~ |
| `SphereContacts` | 9.0 s | 8.9 s | -0.9% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 374.9 s | 374.4 s | -0.2% | 3984 MB | 3984 MB | +0.0% | ~ |
| `Tape` | 62.0 s | 61.9 s | -0.1% | 1126 MB | 1125 MB | -0.0% | ~ |
| `TapeBVHUnion` | 44.1 s | 44.1 s | +0.2% | 1065 MB | 1066 MB | +0.0% | ~ |
| `Weld` | 218.0 s | 217.9 s | -0.0% | 3898 MB | 3898 MB | +0.0% | ~ |
| **all, in both** | 5927.6 s | 5919.5 s | -0.1% | 6160 MB | 6160 MB | -0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (458 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
