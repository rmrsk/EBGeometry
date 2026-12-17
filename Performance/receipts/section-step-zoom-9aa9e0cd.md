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
base: e2837f2c
base-fingerprint: 0d0a34e6cc3597def6095f7c76896b5200646082
head: 8ff5ad43
head-fingerprint: 9aa9e0cd7cab74945b8d02a3041ebbf10fbadcda
cases: 0
rounds: 2
reps: 3
date: 2026-12-17
-->

## Host comparison: green

**Accepted:** -

`8ff5ad43` against `e2837f2c` (e2837f2c), 2026-12-17.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 912.6 s → 909.6 s (-0.3%), the largest peak 1673 MB → 1673 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.7 s | -2.3% | 639 MB | 640 MB | +0.2% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -3.0% | 532 MB | 533 MB | +0.2% | ~ |
| `BVHUnion` | 19.7 s | 19.4 s | -1.4% | 974 MB | 974 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 7.8 s | -2.5% | 593 MB | 595 MB | +0.3% | ~ |
| `ClosestPrimitive` | 32.4 s | 32.8 s | +1.1% | 1318 MB | 1319 MB | +0.1% | ~ |
| `ClosestSurface` | 31.0 s | 30.5 s | -1.6% | 1324 MB | 1325 MB | +0.0% | ~ |
| `ConnectedComponents` | 16.9 s | 16.8 s | -0.8% | 915 MB | 916 MB | +0.0% | ~ |
| `Domain` | 20.3 s | 19.9 s | -1.9% | 1042 MB | 1042 MB | +0.0% | ~ |
| `DomainObject` | 17.5 s | 17.4 s | -0.8% | 945 MB | 945 MB | +0.0% | ~ |
| `EBGrid` | 14.8 s | 14.8 s | -0.3% | 830 MB | 830 MB | -0.1% | ~ |
| `Fused` | 26.6 s | 26.5 s | -0.6% | 1294 MB | 1294 MB | +0.0% | ~ |
| `LaunchTuning` | 42.1 s | 41.4 s | -1.8% | 1329 MB | 1329 MB | +0.0% | ~ |
| `Mesh` | 16.4 s | 16.1 s | -2.1% | 834 MB | 834 MB | -0.1% | ~ |
| `MeshCSG` | 44.1 s | 44.5 s | +0.9% | 1354 MB | 1354 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.4 s | 14.4 s | +0.1% | 832 MB | 832 MB | -0.1% | ~ |
| `MeshIngest` | 7.3 s | 7.2 s | -1.2% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshReconcile` | 7.1 s | 7.0 s | -0.6% | 588 MB | 589 MB | +0.1% | ~ |
| `MeshTape` | 46.1 s | 46.6 s | +1.0% | 1384 MB | 1385 MB | +0.1% | ~ |
| `PointCloud` | 7.5 s | 7.7 s | +1.5% | 585 MB | 586 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -2.5% | 497 MB | 498 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.3 s | -1.0% | 472 MB | 472 MB | -0.0% | ~ |
| `Profiles` | 4.8 s | 4.8 s | -1.5% | 524 MB | 525 MB | +0.0% | ~ |
| `QueryOrder` | 12.0 s | 11.4 s | -4.6% | 757 MB | 757 MB | +0.1% | ~ |
| `Ray` | 40.5 s | 40.7 s | +0.4% | 1339 MB | 1336 MB | -0.2% | ~ |
| `RayCSG` | 36.5 s | 36.6 s | +0.4% | 1265 MB | 1265 MB | -0.0% | ~ |
| `RayCrossing` | 50.1 s | 50.5 s | +0.9% | 1527 MB | 1527 MB | +0.0% | ~ |
| `RayParticles` | 55.0 s | 54.3 s | -1.2% | 1544 MB | 1545 MB | +0.1% | ~ |
| `RayShell` | 42.1 s | 42.9 s | +2.0% | 1322 MB | 1320 MB | -0.1% | ~ |
| `Regions` | 33.4 s | 33.2 s | -0.6% | 1298 MB | 1297 MB | -0.1% | ~ |
| `Render` | 40.6 s | 40.7 s | +0.2% | 1322 MB | 1322 MB | +0.0% | ~ |
| `RenderSection` | 33.1 s | 32.9 s | -0.7% | 1272 MB | 1273 MB | +0.1% | ~ |
| `ShapeFamilies` | 8.6 s | 8.8 s | +2.8% | 584 MB | 584 MB | -0.1% | ~ |
| `Shapes` | 8.8 s | 8.8 s | +0.2% | 585 MB | 585 MB | -0.1% | ~ |
| `SphereCloudBVH` | 4.9 s | 5.0 s | +2.2% | 550 MB | 582 MB | +5.8% | ~ |
| `SphereCloudRays` | 32.0 s | 31.6 s | -1.2% | 1297 MB | 1297 MB | +0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -0.7% | 516 MB | 515 MB | -0.1% | ~ |
| `SurfaceParts` | 45.9 s | 45.5 s | -0.7% | 1673 MB | 1673 MB | +0.0% | ~ |
| `Tape` | 18.6 s | 18.6 s | +0.2% | 1007 MB | 1008 MB | +0.0% | ~ |
| `TapeBVHUnion` | 16.7 s | 16.6 s | -0.7% | 888 MB | 887 MB | -0.0% | ~ |
| `Weld` | 30.5 s | 30.2 s | -1.0% | 1281 MB | 1282 MB | +0.1% | ~ |
| **all, in both** | 912.6 s | 909.6 s | -0.3% | 1673 MB | 1673 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: e2837f2c
base-fingerprint: 0d0a34e6cc3597def6095f7c76896b5200646082
head: 8ff5ad43
head-fingerprint: 9aa9e0cd7cab74945b8d02a3041ebbf10fbadcda
cases: 0
rounds: 2
reps: 3
date: 2026-12-17
-->

## Device comparison (CUDA): green

**Accepted:** -

`8ff5ad43` against `e2837f2c` (e2837f2c), 2026-12-17.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6062.5 s → 6055.2 s (-0.1%), the largest peak 6248 MB → 6248 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.3 s | +1.1% | 659 MB | 660 MB | +0.1% | ~ |
| `BVHRefit` | 7.5 s | 7.7 s | +1.9% | 567 MB | 567 MB | +0.0% | ~ |
| `BVHUnion` | 26.1 s | 26.5 s | +1.3% | 1083 MB | 1081 MB | -0.2% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.9 s | +1.2% | 678 MB | 676 MB | -0.2% | ~ |
| `ClosestPrimitive` | 112.9 s | 113.1 s | +0.2% | 1528 MB | 1528 MB | +0.0% | ~ |
| `ClosestSurface` | 146.3 s | 146.5 s | +0.2% | 1416 MB | 1416 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.9 s | 23.1 s | +0.9% | 1085 MB | 1085 MB | -0.0% | ~ |
| `Domain` | 56.5 s | 56.9 s | +0.6% | 1132 MB | 1133 MB | +0.0% | ~ |
| `DomainObject` | 55.0 s | 55.1 s | +0.1% | 1094 MB | 1094 MB | +0.0% | ~ |
| `EBGrid` | 20.6 s | 20.5 s | -0.5% | 807 MB | 807 MB | +0.0% | ~ |
| `Fused` | 55.0 s | 55.4 s | +0.8% | 1313 MB | 1313 MB | +0.0% | ~ |
| `LaunchTuning` | 528.4 s | 523.0 s | -1.0% | 3564 MB | 3564 MB | +0.0% | ~ |
| `Mesh` | 22.7 s | 22.6 s | -0.6% | 864 MB | 865 MB | +0.0% | ~ |
| `MeshCSG` | 409.3 s | 411.0 s | +0.4% | 5406 MB | 5407 MB | +0.0% | ~ |
| `MeshClosestPoint` | 19.7 s | 20.2 s | +2.8% | 816 MB | 817 MB | +0.1% | ~ |
| `MeshIngest` | 11.3 s | 11.6 s | +2.7% | 591 MB | 592 MB | +0.0% | ~ |
| `MeshReconcile` | 11.2 s | 11.2 s | -0.2% | 569 MB | 569 MB | +0.1% | ~ |
| `MeshTape` | 793.5 s | 789.6 s | -0.5% | 6248 MB | 6248 MB | +0.0% | ~ |
| `PointCloud` | 13.4 s | 13.2 s | -1.0% | 621 MB | 621 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.1 s | 8.2 s | +1.3% | 567 MB | 567 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 6.9 s | 7.3 s | +5.9% | 567 MB | 567 MB | +0.0% | ~ |
| `Profiles` | 11.6 s | 11.9 s | +2.6% | 567 MB | 567 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.7 s | -0.7% | 748 MB | 748 MB | +0.1% | ~ |
| `Ray` | 189.6 s | 189.3 s | -0.1% | 3428 MB | 3429 MB | +0.0% | ~ |
| `RayCSG` | 219.0 s | 219.7 s | +0.3% | 3750 MB | 3750 MB | -0.0% | ~ |
| `RayCrossing` | 452.5 s | 451.4 s | -0.3% | 3732 MB | 3732 MB | +0.0% | ~ |
| `RayParticles` | 571.0 s | 572.8 s | +0.3% | 5344 MB | 5344 MB | +0.0% | ~ |
| `RayShell` | 351.0 s | 351.0 s | +0.0% | 5094 MB | 5095 MB | +0.0% | ~ |
| `Regions` | 366.3 s | 366.2 s | -0.0% | 3912 MB | 3912 MB | +0.0% | ~ |
| `Render` | 271.8 s | 270.6 s | -0.4% | 5382 MB | 5382 MB | -0.0% | ~ |
| `RenderSection` | 301.0 s | 299.1 s | -0.6% | 5962 MB | 5962 MB | -0.0% | ~ |
| `ShapeFamilies` | 24.0 s | 24.0 s | -0.0% | 629 MB | 629 MB | +0.1% | ~ |
| `Shapes` | 24.5 s | 25.2 s | +2.7% | 642 MB | 643 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.5 s | 9.6 s | +0.8% | 567 MB | 567 MB | +0.1% | ~ |
| `SphereCloudRays` | 178.7 s | 180.9 s | +1.2% | 3702 MB | 3702 MB | -0.0% | ~ |
| `SphereContacts` | 8.9 s | 8.7 s | -2.1% | 567 MB | 567 MB | +0.0% | ~ |
| `SurfaceParts` | 382.8 s | 381.3 s | -0.4% | 4016 MB | 4015 MB | -0.0% | ~ |
| `Tape` | 63.9 s | 61.9 s | -3.1% | 1127 MB | 1127 MB | +0.0% | ~ |
| `TapeBVHUnion` | 44.9 s | 44.9 s | -0.0% | 1067 MB | 1067 MB | -0.0% | ~ |
| `Weld` | 221.7 s | 221.4 s | -0.1% | 3967 MB | 3967 MB | -0.0% | ~ |
| **all, in both** | 6062.5 s | 6055.2 s | -0.1% | 6248 MB | 6248 MB | +0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


These probes compiled to the same code on both sides and were not run (458 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), MeshTape (16), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt cuda -->
