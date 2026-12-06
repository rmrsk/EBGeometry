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
base: 854e53ce
base-fingerprint: d02ad921d77bbc0c8c1a4a9b0068f67c50ba750d
head: 60b80652
head-fingerprint: 52fa21984eb26d39750fe500ad258131f8376a89
cases: 0
rounds: 2
reps: 3
date: 2026-12-06
-->

## Host comparison: green

**Accepted:** -

`60b80652` against `854e53ce` (854e53ce8cde46ca50cdd11af15327b87054faf7), 2026-12-06.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 903.5 s → 903.7 s (+0.0%), the largest peak 1634 MB → 1635 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | -0.5% | 634 MB | 635 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -1.5% | 532 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.3 s | 19.5 s | +1.1% | 973 MB | 973 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.7 s | -1.0% | 587 MB | 587 MB | +0.0% | ~ |
| `ClosestPrimitive` | 32.1 s | 32.1 s | -0.2% | 1319 MB | 1318 MB | -0.1% | ~ |
| `ClosestSurface` | 30.5 s | 30.4 s | -0.2% | 1323 MB | 1324 MB | +0.0% | ~ |
| `ConnectedComponents` | 16.7 s | 16.7 s | -0.4% | 915 MB | 914 MB | -0.0% | ~ |
| `Domain` | 19.6 s | 19.5 s | -0.5% | 1040 MB | 1040 MB | +0.0% | ~ |
| `DomainObject` | 17.5 s | 17.4 s | -1.0% | 944 MB | 944 MB | +0.0% | ~ |
| `EBGrid` | 14.6 s | 14.8 s | +1.5% | 829 MB | 829 MB | -0.1% | ~ |
| `Fused` | 26.1 s | 26.3 s | +0.8% | 1292 MB | 1292 MB | +0.0% | ~ |
| `LaunchTuning` | 41.5 s | 41.8 s | +0.7% | 1330 MB | 1330 MB | +0.0% | ~ |
| `Mesh` | 15.9 s | 15.9 s | -0.1% | 833 MB | 833 MB | -0.0% | ~ |
| `MeshCSG` | 43.9 s | 43.9 s | +0.0% | 1352 MB | 1352 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.4 s | -1.0% | 832 MB | 831 MB | -0.0% | ~ |
| `MeshIngest` | 7.2 s | 7.3 s | +1.7% | 586 MB | 586 MB | +0.1% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +1.3% | 588 MB | 588 MB | +0.0% | ~ |
| `MeshTape` | 46.3 s | 46.5 s | +0.5% | 1382 MB | 1382 MB | +0.0% | ~ |
| `PointCloud` | 7.5 s | 7.4 s | -0.9% | 587 MB | 587 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -0.8% | 496 MB | 496 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.3 s | -1.8% | 470 MB | 471 MB | +0.1% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +0.5% | 523 MB | 523 MB | +0.0% | ~ |
| `QueryOrder` | 11.6 s | 11.8 s | +1.7% | 755 MB | 755 MB | -0.0% | ~ |
| `Ray` | 40.0 s | 39.9 s | -0.2% | 1338 MB | 1339 MB | +0.0% | ~ |
| `RayCSG` | 36.4 s | 36.2 s | -0.6% | 1270 MB | 1271 MB | +0.0% | ~ |
| `RayCrossing` | 49.8 s | 49.7 s | -0.1% | 1525 MB | 1525 MB | -0.0% | ~ |
| `RayParticles` | 54.4 s | 53.6 s | -1.3% | 1541 MB | 1540 MB | -0.0% | ~ |
| `RayShell` | 42.8 s | 42.8 s | -0.1% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 33.2 s | 33.4 s | +0.6% | 1298 MB | 1298 MB | +0.0% | ~ |
| `Render` | 40.1 s | 40.1 s | +0.1% | 1321 MB | 1322 MB | +0.0% | ~ |
| `RenderSection` | 32.6 s | 32.8 s | +0.6% | 1270 MB | 1270 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.8 s | +0.9% | 584 MB | 584 MB | -0.1% | ~ |
| `Shapes` | 9.0 s | 8.8 s | -2.3% | 587 MB | 587 MB | -0.0% | ~ |
| `SphereCloudBVH` | 4.9 s | 5.0 s | +2.3% | 549 MB | 550 MB | +0.1% | ~ |
| `SphereCloudRays` | 31.3 s | 31.3 s | +0.1% | 1297 MB | 1297 MB | +0.0% | ~ |
| `SphereContacts` | 4.3 s | 4.4 s | +1.2% | 515 MB | 515 MB | -0.0% | ~ |
| `SurfaceParts` | 45.2 s | 45.3 s | +0.2% | 1634 MB | 1635 MB | +0.0% | ~ |
| `Tape` | 18.6 s | 18.6 s | +0.2% | 1006 MB | 1006 MB | +0.0% | ~ |
| `TapeBVHUnion` | 16.5 s | 16.6 s | +0.5% | 886 MB | 885 MB | -0.1% | ~ |
| `Weld` | 29.9 s | 29.8 s | -0.1% | 1280 MB | 1280 MB | -0.0% | ~ |
| **all, in both** | 903.5 s | 903.7 s | +0.0% | 1634 MB | 1635 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (376 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->
