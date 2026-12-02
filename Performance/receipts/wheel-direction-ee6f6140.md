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
base: db8db8d0
base-fingerprint: 0171d39930bf9f60146eed9c68a0211762667f49
head: f007b90c
head-fingerprint: ee6f614034ed4194252436c7b3c3b8b708233a60
cases: 0
rounds: 2
reps: 3
date: 2026-12-02
-->

## Host comparison: green

**Accepted:** -

`f007b90c` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-02.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 892.8 s → 897.3 s (+0.5%), the largest peak 1621 MB → 1621 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 10.3 s | +4.1% | 606 MB | 607 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.5 s | +1.0% | 518 MB | 518 MB | -0.1% | ~ |
| `BVHUnion` | 19.6 s | 20.3 s | +3.5% | 964 MB | 964 MB | -0.1% | ~ |
| `BVHUnionMixed` | 7.9 s | 8.3 s | +5.5% | 585 MB | 585 MB | +0.0% | ~ |
| `ClosestPrimitive` | 33.1 s | 34.0 s | +2.9% | 1314 MB | 1314 MB | -0.0% | ~ |
| `ClosestSurface` | 30.3 s | 30.8 s | +1.6% | 1339 MB | 1340 MB | +0.0% | ~ |
| `ConnectedComponents` | 16.9 s | 17.8 s | +5.3% | 879 MB | 878 MB | -0.1% | ~ |
| `Domain` | 20.3 s | 20.3 s | +0.3% | 1024 MB | 1025 MB | +0.0% | ~ |
| `DomainObject` | 17.3 s | 18.1 s | +4.5% | 913 MB | 914 MB | +0.0% | ~ |
| `EBGrid` | 15.1 s | 15.4 s | +2.1% | 824 MB | 824 MB | -0.1% | ~ |
| `Fused` | 26.9 s | 26.6 s | -1.3% | 1274 MB | 1275 MB | +0.1% | ~ |
| `LaunchTuning` | 40.8 s | 39.8 s | -2.4% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Mesh` | 16.3 s | 16.2 s | -0.2% | 828 MB | 828 MB | -0.0% | ~ |
| `MeshCSG` | 43.4 s | 42.5 s | -2.1% | 1320 MB | 1321 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.5 s | 14.6 s | +0.9% | 826 MB | 826 MB | +0.0% | ~ |
| `MeshIngest` | 7.2 s | 7.4 s | +2.6% | 608 MB | 608 MB | -0.0% | ~ |
| `MeshReconcile` | 7.2 s | 6.9 s | -3.2% | 624 MB | 624 MB | +0.0% | ~ |
| `MeshTape` | 45.2 s | 44.8 s | -0.9% | 1352 MB | 1352 MB | +0.0% | ~ |
| `PointCloud` | 7.6 s | 7.7 s | +0.9% | 587 MB | 588 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 4.1 s | 3.9 s | -4.1% | 483 MB | 483 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | +0.0% | 458 MB | 457 MB | -0.1% | ~ |
| `QueryOrder` | 11.8 s | 12.1 s | +2.7% | 733 MB | 733 MB | -0.1% | ~ |
| `Ray` | 39.7 s | 39.5 s | -0.6% | 1327 MB | 1327 MB | +0.0% | ~ |
| `RayCSG` | 35.9 s | 36.0 s | +0.4% | 1259 MB | 1259 MB | +0.0% | ~ |
| `RayCrossing` | 49.0 s | 49.5 s | +1.1% | 1471 MB | 1471 MB | -0.0% | ~ |
| `RayParticles` | 54.1 s | 54.1 s | +0.0% | 1491 MB | 1491 MB | +0.0% | ~ |
| `RayShell` | 40.7 s | 40.8 s | +0.2% | 1316 MB | 1316 MB | -0.0% | ~ |
| `Regions` | 32.6 s | 32.5 s | -0.6% | 1263 MB | 1263 MB | -0.0% | ~ |
| `Render` | 39.5 s | 39.4 s | -0.4% | 1318 MB | 1317 MB | -0.1% | ~ |
| `RenderSection` | 31.4 s | 31.8 s | +1.1% | 1232 MB | 1232 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.9 s | 9.1 s | +2.0% | 586 MB | 585 MB | -0.1% | ~ |
| `Shapes` | 9.2 s | 9.1 s | -1.3% | 586 MB | 585 MB | -0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.1 s | +1.1% | 535 MB | 535 MB | +0.0% | ~ |
| `SphereCloudRays` | 30.4 s | 30.7 s | +0.9% | 1229 MB | 1229 MB | +0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.6 s | +3.7% | 502 MB | 502 MB | -0.0% | ~ |
| `SurfaceParts` | 44.9 s | 45.2 s | +0.7% | 1621 MB | 1621 MB | -0.0% | ~ |
| `Tape` | 18.4 s | 18.4 s | +0.2% | 962 MB | 962 MB | -0.1% | ~ |
| `TapeBVHUnion` | 16.4 s | 16.6 s | +0.9% | 850 MB | 850 MB | +0.0% | ~ |
| `Weld` | 29.0 s | 29.3 s | +1.1% | 1239 MB | 1238 MB | -0.0% | ~ |
| **all, in both** | 892.8 s | 897.3 s | +0.5% | 1621 MB | 1621 MB | -0.0% | ~ |


These probes compiled to the same code on both sides and were not run (368 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), RenderSection (2), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->
