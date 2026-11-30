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
base: e097677d
base-fingerprint: 83b480370336449762626a63e3d1f236d503aaed
head: fe13b3ca
head-fingerprint: 2d8838291af0e7b6fc7b7173e564bb3fa1763398
cases: 0
rounds: 2
reps: 3
date: 2026-11-30
-->

## Host comparison: green

**Accepted:** -

`fe13b3ca` against `e097677d` (e097677dd07722860bea36a32ffeb9963f117d19), 2026-11-30.

### Performance comparison

Every probe compiled to the same code on both sides; no case was run.

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 846.7 s → 846.9 s (+0.0%), the largest peak 1621 MB → 1621 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | +0.5% | 607 MB | 607 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | +0.4% | 518 MB | 518 MB | -0.1% | ~ |
| `BVHUnion` | 19.4 s | 19.8 s | +1.8% | 964 MB | 964 MB | +0.0% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | +0.2% | 585 MB | 585 MB | +0.0% | ~ |
| `ClosestPrimitive` | 32.7 s | 33.3 s | +1.9% | 1315 MB | 1315 MB | -0.0% | ~ |
| `ClosestSurface` | 29.9 s | 30.1 s | +0.9% | 1340 MB | 1340 MB | +0.0% | ~ |
| `ConnectedComponents` | 16.6 s | 16.6 s | +0.2% | 879 MB | 879 MB | -0.0% | ~ |
| `Domain` | 19.3 s | 19.3 s | +0.2% | 1025 MB | 1024 MB | -0.0% | ~ |
| `DomainObject` | 17.3 s | 17.2 s | -0.8% | 914 MB | 914 MB | -0.0% | ~ |
| `EBGrid` | 15.0 s | 15.0 s | +0.1% | 824 MB | 824 MB | +0.0% | ~ |
| `Fused` | 26.0 s | 26.0 s | +0.0% | 1274 MB | 1274 MB | -0.0% | ~ |
| `LaunchTuning` | 39.6 s | 39.4 s | -0.6% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Mesh` | 16.0 s | 15.9 s | -0.6% | 827 MB | 828 MB | +0.0% | ~ |
| `MeshCSG` | 42.5 s | 43.1 s | +1.4% | 1320 MB | 1320 MB | -0.0% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.3 s | -2.2% | 825 MB | 825 MB | +0.0% | ~ |
| `MeshIngest` | 7.3 s | 7.3 s | -1.1% | 608 MB | 608 MB | +0.0% | ~ |
| `MeshReconcile` | 7.1 s | 7.1 s | -0.5% | 624 MB | 624 MB | -0.0% | ~ |
| `MeshTape` | 45.3 s | 44.3 s | -2.3% | 1350 MB | 1350 MB | -0.0% | ~ |
| `PointCloud` | 7.4 s | 7.6 s | +3.6% | 587 MB | 587 MB | -0.0% | ~ |
| `PointCloudBVHBuild` | 3.8 s | 3.8 s | +0.2% | 483 MB | 483 MB | -0.1% | ~ |
| `PointCloudHashGridBuild` | 3.3 s | 3.3 s | +0.2% | 457 MB | 457 MB | +0.0% | ~ |
| `QueryOrder` | 11.7 s | 11.4 s | -2.4% | 733 MB | 733 MB | +0.0% | ~ |
| `Ray` | 39.3 s | 38.7 s | -1.5% | 1327 MB | 1327 MB | -0.0% | ~ |
| `RayCSG` | 34.7 s | 35.0 s | +1.1% | 1259 MB | 1260 MB | +0.0% | ~ |
| `RayCrossing` | 48.7 s | 48.8 s | +0.1% | 1471 MB | 1471 MB | -0.0% | ~ |
| `RayParticles` | 52.2 s | 53.2 s | +2.0% | 1491 MB | 1491 MB | -0.0% | ~ |
| `RayShell` | 40.6 s | 40.2 s | -0.8% | 1315 MB | 1315 MB | -0.0% | ~ |
| `Regions` | 31.8 s | 31.6 s | -0.7% | 1262 MB | 1263 MB | +0.0% | ~ |
| `Render` | 38.8 s | 38.7 s | -0.3% | 1318 MB | 1318 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.7 s | 8.8 s | +1.0% | 585 MB | 585 MB | -0.1% | ~ |
| `Shapes` | 9.2 s | 8.8 s | -3.4% | 585 MB | 586 MB | +0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 4.9 s | -2.1% | 535 MB | 535 MB | -0.1% | ~ |
| `SphereCloudRays` | 30.1 s | 30.2 s | +0.6% | 1229 MB | 1229 MB | -0.0% | ~ |
| `SphereContacts` | 4.4 s | 4.4 s | +0.1% | 501 MB | 501 MB | +0.0% | ~ |
| `SurfaceParts` | 44.1 s | 43.9 s | -0.4% | 1621 MB | 1621 MB | +0.0% | ~ |
| `Tape` | 17.9 s | 17.9 s | +0.4% | 963 MB | 962 MB | -0.0% | ~ |
| `TapeBVHUnion` | 16.1 s | 15.9 s | -1.0% | 850 MB | 850 MB | -0.0% | ~ |
| `Weld` | 28.5 s | 28.9 s | +1.2% | 1239 MB | 1239 MB | -0.0% | ~ |
| **all, in both** | 846.7 s | 846.9 s | +0.0% | 1621 MB | 1621 MB | +0.0% | ~ |


These probes compiled to the same code on both sides and were not run (366 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), MeshTape (16), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4), Weld (10)

<!-- END receipt host -->
