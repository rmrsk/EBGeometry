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
head: e8998804
head-fingerprint: f26c82a179fcfa59e37df47a7fff71461f9bb6d3
cases: 0
rounds: 2
reps: 3
date: 2026-12-07
-->

## Host comparison: green

**Accepted:** -

`e8998804` against `4777681e` (4777681eaa4673b29fceb1a6b6eb65706cd9936e), 2026-12-07.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 921.4 s → 912.6 s (-1.0%), the largest peak 1635 MB → 1634 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 10.0 s | +1.7% | 634 MB | 634 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.3% | 531 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.8 s | 19.4 s | -1.8% | 973 MB | 973 MB | -0.0% | ~ |
| `BVHUnionMixed` | 8.2 s | 7.8 s | -4.3% | 586 MB | 586 MB | +0.0% | ~ |
| `ClosestPrimitive` | 32.7 s | 32.6 s | -0.3% | 1319 MB | 1318 MB | -0.1% | ~ |
| `ClosestSurface` | 30.6 s | 30.3 s | -0.9% | 1323 MB | 1324 MB | +0.0% | ~ |
| `ConnectedComponents` | 17.2 s | 17.0 s | -1.4% | 915 MB | 915 MB | -0.0% | ~ |
| `Domain` | 20.0 s | 19.8 s | -0.7% | 1040 MB | 1040 MB | +0.0% | ~ |
| `DomainObject` | 17.8 s | 17.5 s | -2.0% | 944 MB | 944 MB | +0.0% | ~ |
| `EBGrid` | 15.3 s | 14.9 s | -2.4% | 829 MB | 829 MB | +0.0% | ~ |
| `Fused` | 26.8 s | 26.7 s | -0.2% | 1292 MB | 1291 MB | -0.1% | ~ |
| `LaunchTuning` | 42.1 s | 42.5 s | +1.1% | 1330 MB | 1330 MB | +0.0% | ~ |
| `Mesh` | 16.6 s | 16.0 s | -3.8% | 833 MB | 833 MB | -0.1% | ~ |
| `MeshCSG` | 44.9 s | 43.8 s | -2.6% | 1351 MB | 1352 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.4 s | -1.7% | 831 MB | 831 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.2 s | -1.9% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshReconcile` | 7.4 s | 7.1 s | -3.6% | 588 MB | 588 MB | +0.0% | ~ |
| `MeshTape` | 46.8 s | 46.3 s | -1.1% | 1381 MB | 1382 MB | +0.0% | ~ |
| `PointCloud` | 7.5 s | 7.7 s | +2.8% | 587 MB | 587 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | +0.4% | 496 MB | 496 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | -0.2% | 470 MB | 470 MB | -0.0% | ~ |
| `Profiles` | 4.8 s | 4.8 s | +1.2% | 523 MB | 524 MB | +0.0% | ~ |
| `QueryOrder` | 11.8 s | 12.0 s | +1.1% | 755 MB | 755 MB | -0.0% | ~ |
| `Ray` | 40.6 s | 40.1 s | -1.1% | 1339 MB | 1338 MB | -0.0% | ~ |
| `RayCSG` | 37.4 s | 36.6 s | -2.2% | 1271 MB | 1271 MB | -0.0% | ~ |
| `RayCrossing` | 51.1 s | 50.9 s | -0.3% | 1525 MB | 1525 MB | +0.0% | ~ |
| `RayParticles` | 54.8 s | 55.0 s | +0.3% | 1540 MB | 1540 MB | +0.0% | ~ |
| `RayShell` | 43.0 s | 42.5 s | -1.2% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 34.3 s | 33.2 s | -3.3% | 1298 MB | 1298 MB | -0.0% | ~ |
| `Render` | 40.7 s | 41.0 s | +0.8% | 1321 MB | 1322 MB | +0.0% | ~ |
| `RenderSection` | 33.0 s | 32.9 s | -0.2% | 1270 MB | 1270 MB | -0.0% | ~ |
| `ShapeFamilies` | 9.1 s | 8.9 s | -1.9% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 9.0 s | 8.9 s | -0.7% | 587 MB | 587 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.3 s | 5.0 s | -5.5% | 549 MB | 549 MB | +0.0% | ~ |
| `SphereCloudRays` | 32.1 s | 31.8 s | -1.0% | 1296 MB | 1296 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -1.3% | 515 MB | 515 MB | +0.0% | ~ |
| `SurfaceParts` | 46.4 s | 46.4 s | +0.1% | 1635 MB | 1634 MB | -0.0% | ~ |
| `Tape` | 18.8 s | 18.5 s | -1.6% | 1006 MB | 1007 MB | +0.1% | ~ |
| `TapeBVHUnion` | 16.9 s | 16.6 s | -1.7% | 886 MB | 885 MB | -0.0% | ~ |
| `Weld` | 30.7 s | 30.1 s | -1.9% | 1280 MB | 1280 MB | +0.0% | ~ |
| **all, in both** | 921.4 s | 912.6 s | -1.0% | 1635 MB | 1634 MB | -0.0% | ~ |


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->
