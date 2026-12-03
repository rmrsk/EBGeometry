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
verdict: yellow
base: c625ba5e
base-fingerprint: ee6f614034ed4194252436c7b3c3b8b708233a60
head: d13e26ba
head-fingerprint: 62a98efa91c4892d2c0ce20fa56eb853c422fe76
cases: 34
rounds: 2
reps: 3
date: 2026-12-02
-->

## Host comparison: yellow

**Accepted:** Accept as side effect from change of algorithm

`d13e26ba` against `c625ba5e` (c625ba5ee6c5f7ebaa591031c177397206ae45cd), 2026-12-02.

**VERDICT: no regression, but 2 checksums changed: check those answers (see Flagged above)**

Performance comparison: 0 major, 0 minor, 0 faster, 0 differ, 0 lost, 34 cases

- base: c625ba5e (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: d13e26ba (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `Domain/particles/labels/float/host` | 14.0 ms | 14.0 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.83 ms | 6.78 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.32 ms | +0.2% | [-2.6%, +3.1%] | +0.0% | ~ | checksum differs (137437 -> 137438) |
| `Domain/particles/labels/double/host` | 14.2 ms | 14.2 ms | +0.2% | [-0.7%, +1.1%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.28 ms | 7.29 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.34 ms | 1.33 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | checksum differs (137437 -> 137438) |
| `MeshTape/mesh/firstHit/float/host` | 51.1 ms | 51.0 ms | -0.2% | [-1.9%, +1.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 51.5 ms | 51.0 ms | -0.9% | [-1.6%, -0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 20.7 ms | 20.1 ms | -3.2% | [-6.6%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 85.0 ms | 85.2 ms | +0.3% | [-0.5%, +1.0%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 52.4 ms | 52.0 ms | -0.6% | [-2.0%, +0.9%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 26.2 ms | 26.3 ms | +0.1% | [-1.7%, +1.9%] | +0.0% | ~ | mesh/tape 0.76x (was 0.79x) |
| `MeshTape/view/firstHit/float/host` | 88.2 ms | 86.8 ms | -1.6% | [-7.9%, +5.4%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/float/host` | 26.6 ms | 27.1 ms | +1.8% | [+0.3%, +3.3%] | +0.0% | ~ | mesh/view 0.74x (was 0.78x) |
| `MeshTape/mesh/firstHit/double/host` | 56.4 ms | 56.3 ms | -0.1% | [-3.2%, +3.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 56.0 ms | 57.7 ms | +3.0% | [-0.6%, +6.9%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.9 ms | 21.4 ms | +2.4% | [-3.2%, +8.3%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 91.4 ms | 92.5 ms | +1.2% | [-2.1%, +4.7%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 57.6 ms | 58.7 ms | +2.0% | [-2.2%, +6.2%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/double/host` | 27.7 ms | 28.3 ms | +2.4% | [-0.3%, +5.3%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 94.1 ms | 95.7 ms | +1.7% | [+1.1%, +2.2%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 31.2 ms | 30.6 ms | -2.1% | [-2.7%, -1.4%] | +0.0% | ~ | mesh/view 0.70x (was 0.67x) |
| `RenderSection/assembly/frame-section/float/host` | 73.9 ms | 72.7 ms | -1.6% | [-3.1%, +0.0%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 76.2 ms | 76.5 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.93 ms | 7.94 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.6 ms | 13.2 ms | +4.3% | [-0.3%, +8.9%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 419 µs | 416 µs | -0.7% | [-1.4%, +0.0%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 945 µs | 931 µs | -1.6% | [-2.3%, -0.8%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.85 ms | 3.87 ms | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.38 ms | 8.43 ms | +0.6% | [-0.1%, +1.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.4 ms | 13.5 ms | +0.1% | [-0.8%, +0.8%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 426 µs | 426 µs | -0.1% | [-1.1%, +1.0%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 968 µs | 969 µs | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.15 ms | 4.15 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 892.9 s → 889.6 s (-0.4%), the largest peak 1621 MB → 1621 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.8 s | -0.2% | 606 MB | 606 MB | -0.0% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -1.5% | 518 MB | 518 MB | +0.0% | ~ |
| `BVHUnion` | 20.1 s | 19.8 s | -1.9% | 964 MB | 964 MB | +0.1% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.8 s | -1.8% | 585 MB | 584 MB | -0.1% | ~ |
| `ClosestPrimitive` | 33.5 s | 33.1 s | -1.0% | 1314 MB | 1315 MB | +0.0% | ~ |
| `ClosestSurface` | 30.9 s | 30.6 s | -0.9% | 1339 MB | 1339 MB | +0.0% | ~ |
| `ConnectedComponents` | 17.3 s | 16.8 s | -3.0% | 879 MB | 879 MB | +0.0% | ~ |
| `Domain` | 19.9 s | 19.8 s | -0.7% | 1025 MB | 1026 MB | +0.2% | ~ |
| `DomainObject` | 17.6 s | 17.6 s | -0.0% | 913 MB | 914 MB | +0.1% | ~ |
| `EBGrid` | 15.8 s | 15.4 s | -2.7% | 824 MB | 824 MB | +0.0% | ~ |
| `Fused` | 26.8 s | 26.5 s | -1.1% | 1273 MB | 1274 MB | +0.1% | ~ |
| `LaunchTuning` | 40.5 s | 40.2 s | -0.8% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Mesh` | 17.1 s | 16.2 s | -5.0% | 827 MB | 827 MB | +0.0% | ~ |
| `MeshCSG` | 42.8 s | 43.4 s | +1.5% | 1320 MB | 1320 MB | +0.0% | ~ |
| `MeshClosestPoint` | 15.0 s | 14.5 s | -3.4% | 826 MB | 826 MB | +0.0% | ~ |
| `MeshIngest` | 7.5 s | 7.4 s | -1.9% | 608 MB | 608 MB | +0.1% | ~ |
| `MeshReconcile` | 7.1 s | 7.2 s | +0.5% | 624 MB | 624 MB | -0.0% | ~ |
| `MeshTape` | 45.6 s | 45.2 s | -0.8% | 1353 MB | 1353 MB | +0.0% | ~ |
| `PointCloud` | 7.5 s | 7.5 s | +0.3% | 588 MB | 588 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.0 s | +4.5% | 483 MB | 483 MB | -0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.5 s | +2.5% | 457 MB | 457 MB | -0.0% | ~ |
| `QueryOrder` | 11.8 s | 11.7 s | -1.1% | 733 MB | 733 MB | +0.0% | ~ |
| `Ray` | 39.3 s | 40.2 s | +2.3% | 1327 MB | 1327 MB | +0.0% | ~ |
| `RayCSG` | 35.6 s | 34.9 s | -1.8% | 1259 MB | 1259 MB | -0.0% | ~ |
| `RayCrossing` | 49.4 s | 48.9 s | -1.0% | 1471 MB | 1471 MB | -0.0% | ~ |
| `RayParticles` | 52.4 s | 52.5 s | +0.1% | 1491 MB | 1491 MB | -0.0% | ~ |
| `RayShell` | 40.7 s | 40.5 s | -0.6% | 1316 MB | 1316 MB | +0.0% | ~ |
| `Regions` | 31.9 s | 32.1 s | +0.7% | 1263 MB | 1263 MB | +0.0% | ~ |
| `Render` | 39.5 s | 39.4 s | -0.4% | 1318 MB | 1317 MB | -0.0% | ~ |
| `RenderSection` | 31.8 s | 31.4 s | -1.2% | 1232 MB | 1232 MB | +0.0% | ~ |
| `ShapeFamilies` | 9.0 s | 8.8 s | -2.1% | 585 MB | 616 MB | +5.2% | ~ |
| `Shapes` | 9.2 s | 9.3 s | +1.2% | 585 MB | 586 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | -1.0% | 535 MB | 535 MB | -0.1% | ~ |
| `SphereCloudRays` | 30.3 s | 30.8 s | +1.6% | 1229 MB | 1229 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -1.5% | 501 MB | 502 MB | +0.1% | ~ |
| `SurfaceParts` | 44.5 s | 44.9 s | +0.8% | 1621 MB | 1621 MB | -0.0% | ~ |
| `Tape` | 18.2 s | 18.4 s | +1.3% | 962 MB | 962 MB | -0.0% | ~ |
| `TapeBVHUnion` | 16.4 s | 16.4 s | -0.0% | 850 MB | 850 MB | +0.0% | ~ |
| `Weld` | 28.8 s | 29.4 s | +2.1% | 1239 MB | 1245 MB | +0.5% | ~ |
| **all, in both** | 892.9 s | 889.6 s | -0.4% | 1621 MB | 1621 MB | -0.0% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (2 cases): MeshTape/tape/frame/float/host, Weld/particles/regionDistances/double/host

These probes compiled to the same code on both sides and were not run (334 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshCSG (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), QueryOrder (6), Ray (14), RayCSG (10), RayCrossing (16), RayParticles (10), RayShell (6), Regions (12), Render (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereCloudRays (6), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: c625ba5e
base-fingerprint: ee6f614034ed4194252436c7b3c3b8b708233a60
head: d13e26ba
head-fingerprint: 62a98efa91c4892d2c0ce20fa56eb853c422fe76
cases: 34
rounds: 2
reps: 3
date: 2026-12-02
-->

## Device comparison (CUDA): yellow

**Accepted:** Accept as side effect from change of algorithm

`d13e26ba` against `c625ba5e` (c625ba5ee6c5f7ebaa591031c177397206ae45cd), 2026-12-02.

**VERDICT: no regression, but 2 checksums changed: check those answers (see Flagged above)**

Performance comparison: 0 major, 0 minor, 1 faster, 0 differ, 0 lost, 34 cases

- base: c625ba5e (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: d13e26ba (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `Domain/particles/labels/float/hostdevice` | 3.83 ms | 3.56 ms | -7.0% | [-24.6%, +16.5%] | - | ~ | device 4.1x faster than the host (was 3.8x) |
| `Domain/particles/labelAt/float/hostdevice` | 3.03 ms | 3.00 ms | -1.0% | [-8.0%, +6.4%] | - | ~ | device 2.5x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 111 µs | 111 µs | -0.2% | [-7.1%, +7.2%] | - | ~ | device 13.8x faster than the host (was 14.3x); checksum differs (1799439 -> 1799339) |
| `Domain/particles/labels/double/hostdevice` | 8.40 ms | 8.18 ms | -2.6% | [-13.5%, +10.1%] | - | ~ | device 1.8x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.64 ms | 3.75 ms | +3.1% | [-5.6%, +12.0%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 118 µs | 117 µs | -0.3% | [-5.4%, +5.2%] | - | ~ | device 12.9x faster than the host (was 12.3x); checksum differs (1799439 -> 1799339) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.33 ms | +0.7% | [-0.5%, +2.0%] | - | ~ | device 15.9x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.32 ms | +0.8% | [-0.3%, +1.9%] | - | ~ | device 16.7x faster than the host (was 16.0x) |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.15 ms | +0.5% | [-0.1%, +1.0%] | - | ~ | device 8.0x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.58 ms | 3.52 ms | -1.7% | [-3.0%, -0.4%] | - | ~ | device 10.5x faster than the host; mesh/tape 0.38x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.82 ms | 2.82 ms | +0.1% | [-3.1%, +3.5%] | - | ~ | device 7.9x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.95 ms | 4.78 ms | -3.5% | [-10.5%, +3.9%] | - | ~ | device 4.7x faster than the host; mesh/tape 0.45x (was 0.43x) |
| `MeshTape/view/firstHit/float/hostdevice` | 3.62 ms | 3.31 ms | -8.6% | [-13.0%, +14.8%] | - | ~ | device 11.2x faster than the host (was 10.6x); mesh/view 0.40x (was 0.36x) |
| `MeshTape/view/frame/float/hostdevice` | 6.31 ms | 6.35 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 3.9x faster than the host; mesh/view 0.34x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 29.4 ms | 29.3 ms | -0.3% | [-20.4%, +24.6%] | - | ~ | device 0.8x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 26.0 ms | 26.1 ms | +0.1% | [-0.6%, +0.8%] | - | ~ | device 0.8x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 22.3 ms | 22.1 ms | -0.8% | [-1.3%, -0.3%] | - | ~ | device 0.8x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 37.6 ms | 37.6 ms | +0.1% | [-0.6%, +0.9%] | - | ~ | device 1.0x faster than the host; mesh/tape 0.78x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 26.3 ms | 26.3 ms | +0.0% | [-0.5%, +0.5%] | - | ~ | device 0.9x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 28.6 ms | 28.7 ms | +0.2% | [-1.4%, +1.8%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.77x |
| `MeshTape/view/firstHit/double/hostdevice` | 37.7 ms | 37.5 ms | -0.4% | [-1.7%, +0.9%] | - | ~ | device 1.0x faster than the host; mesh/view 0.78x |
| `MeshTape/view/frame/double/hostdevice` | 31.3 ms | 31.2 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 0.8x faster than the host; mesh/view 0.71x |
| `RenderSection/assembly/frame-section/float/hostdevice` | 15.5 ms | 15.0 ms | -3.4% | [-4.5%, -2.2%] | - | faster | device 2.7x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 32.4 ms | 32.4 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.4x faster than the host (was 1.7x) |
| `Weld/particles/region/float/hostdevice` | 2.96 ms | 3.10 ms | +4.9% | [-3.1%, +13.2%] | - | ~ | device 3.6x faster than the host (was 2.9x) |
| `Weld/particles/regionDistances/float/hostdevice` | 3.74 ms | 3.51 ms | -6.0% | [-12.5%, +1.3%] | - | ~ | device 4.0x faster than the host (was 3.8x) |
| `Weld/blocks/region/float/hostdevice` | 209 µs | 212 µs | +1.3% | [+0.7%, +2.0%] | - | ~ | device 1.8x faster than the host (was 1.9x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 909 µs | 961 µs | +5.7% | [-2.4%, +13.9%] | - | ~ | device 0.9x faster than the host (was 1.0x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.32 ms | 2.31 ms | -0.1% | [-4.4%, +4.4%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.47 ms | 5.45 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.93 ms | 7.00 ms | +1.1% | [-1.7%, +3.9%] | - | ~ | device 2.1x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 271 µs | 273 µs | +0.8% | [-1.8%, +3.5%] | - | ~ | device 1.3x faster than the host (was 1.4x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.34 ms | 1.36 ms | +1.8% | [-2.2%, +5.8%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.70 ms | 4.05 ms | +9.5% | [-0.1%, +10.8%] | - | ~ | device 1.1x faster than the host (was 1.2x) |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5309.2 s → 5438.1 s (+2.4%), the largest peak 5393 MB → 5432 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.1 s | 14.1 s | +0.0% | 636 MB | 636 MB | -0.0% | ~ |
| `BVHRefit` | 7.5 s | 7.4 s | -1.4% | 538 MB | 538 MB | +0.0% | ~ |
| `BVHUnion` | 26.8 s | 26.5 s | -1.2% | 1059 MB | 1059 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.7 s | -0.4% | 654 MB | 654 MB | -0.1% | ~ |
| `ClosestPrimitive` | 112.8 s | 112.1 s | -0.6% | 1548 MB | 1548 MB | +0.0% | ~ |
| `ClosestSurface` | 144.6 s | 147.2 s | +1.8% | 1424 MB | 1425 MB | +0.0% | ~ |
| `ConnectedComponents` | 22.5 s | 22.8 s | +1.1% | 1050 MB | 1050 MB | -0.0% | ~ |
| `Domain` | 56.3 s | 55.6 s | -1.2% | 1125 MB | 1126 MB | +0.2% | ~ |
| `DomainObject` | 53.9 s | 53.9 s | +0.0% | 1058 MB | 1058 MB | -0.0% | ~ |
| `EBGrid` | 21.3 s | 20.7 s | -2.7% | 784 MB | 784 MB | +0.0% | ~ |
| `Fused` | 54.8 s | 54.8 s | +0.1% | 1278 MB | 1278 MB | -0.0% | ~ |
| `LaunchTuning` | 463.6 s | 476.3 s | +2.7% | 3082 MB | 3081 MB | -0.0% | ~ |
| `Mesh` | 23.4 s | 22.9 s | -2.2% | 841 MB | 841 MB | +0.0% | ~ |
| `MeshCSG` | 372.9 s | 381.1 s | +2.2% | 4936 MB | 4936 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.2 s | 19.7 s | -2.2% | 794 MB | 794 MB | +0.0% | ~ |
| `MeshIngest` | 11.2 s | 11.1 s | -1.0% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshReconcile` | 10.7 s | 10.9 s | +2.2% | 545 MB | 545 MB | +0.0% | ~ |
| `MeshTape` | 686.1 s | 709.2 s | +3.4% | 5393 MB | 5432 MB | +0.7% | ~ |
| `PointCloud` | 13.3 s | 13.6 s | +2.1% | 597 MB | 597 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.7 s | -2.0% | 538 MB | 538 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 6.7 s | 6.9 s | +3.3% | 538 MB | 538 MB | +0.0% | ~ |
| `QueryOrder` | 17.2 s | 17.0 s | -1.6% | 725 MB | 725 MB | -0.0% | ~ |
| `Ray` | 168.5 s | 175.4 s | +4.1% | 3003 MB | 3003 MB | -0.0% | ~ |
| `RayCSG` | 200.9 s | 205.9 s | +2.5% | 3266 MB | 3266 MB | -0.0% | ~ |
| `RayCrossing` | 400.3 s | 408.3 s | +2.0% | 3257 MB | 3256 MB | -0.0% | ~ |
| `RayParticles` | 428.6 s | 439.1 s | +2.4% | 4710 MB | 4711 MB | +0.0% | ~ |
| `RayShell` | 246.5 s | 255.6 s | +3.7% | 4478 MB | 4477 MB | -0.0% | ~ |
| `Regions` | 329.6 s | 336.7 s | +2.2% | 3344 MB | 3344 MB | +0.0% | ~ |
| `Render` | 246.4 s | 247.9 s | +0.6% | 4746 MB | 4746 MB | +0.0% | ~ |
| `RenderSection` | 257.1 s | 265.1 s | +3.1% | 5156 MB | 5185 MB | +0.6% | ~ |
| `ShapeFamilies` | 24.3 s | 25.5 s | +5.0% | 605 MB | 605 MB | +0.0% | ~ |
| `Shapes` | 24.7 s | 26.1 s | +6.0% | 618 MB | 619 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.4 s | 9.7 s | +3.1% | 538 MB | 538 MB | -0.0% | ~ |
| `SphereCloudRays` | 160.2 s | 163.2 s | +1.9% | 3257 MB | 3256 MB | -0.0% | ~ |
| `SphereContacts` | 8.6 s | 8.4 s | -2.8% | 538 MB | 538 MB | -0.0% | ~ |
| `SurfaceParts` | 342.1 s | 355.5 s | +3.9% | 3399 MB | 3399 MB | -0.0% | ~ |
| `Tape` | 59.7 s | 62.0 s | +3.8% | 1091 MB | 1091 MB | +0.0% | ~ |
| `TapeBVHUnion` | 43.1 s | 43.9 s | +1.8% | 1032 MB | 1032 MB | +0.0% | ~ |
| `Weld` | 199.8 s | 206.7 s | +3.5% | 3410 MB | 3410 MB | +0.0% | ~ |
| **all, in both** | 5309.2 s | 5438.1 s | +2.4% | 5393 MB | 5432 MB | +0.7% | ~ |

Device kernels: 242 in both, 2 changed (1 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20784 → 20784 | 2972/2404 → 2980/2444 | **spills** |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 20720 → 20720 | 2972/2452 → 2948/2412 | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (2 cases): MeshTape/view/firstHit/float/hostdevice, Weld/blocks/regionChanges/double/hostdevice

These probes compiled to the same code on both sides and were not run (416 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), DomainObject (8), EBGrid (12), Fused (10), LaunchTuning (24), Mesh (8), MeshCSG (18), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), QueryOrder (6), Ray (28), RayCSG (20), RayCrossing (32), RayParticles (20), RayShell (12), Regions (12), Render (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereCloudRays (12), SphereContacts (2), SurfaceParts (12), Tape (20), TapeBVHUnion (4)

<!-- END receipt cuda -->
