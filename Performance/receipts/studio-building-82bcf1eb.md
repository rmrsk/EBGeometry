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
base: a73a8681
base-fingerprint: 23e233f08e5f111ea5395a1a9163475623f6658e
head: 114451d2
head-fingerprint: 82bcf1ebc8644ccbfd6959dcc86e00f94d24c2b2
cases: 0
rounds: 2
reps: 3
date: 2026-12-06
-->

## Host comparison: green

**Accepted:** -

`114451d2` against `a73a8681` (a73a8681a72bb02379f4d8ce7aa1ae9233f8157f), 2026-12-06.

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


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->
