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
base: 24f1d36e
base-fingerprint: 9aa9e0cd7cab74945b8d02a3041ebbf10fbadcda
head: 1683203c
head-fingerprint: ef933927e6143aaa9a3dd68d475e30d31095bcbe
cases: 248
rounds: 2
reps: 3
date: 2026-12-17
-->

## Host comparison: yellow

**Accepted:** "Accept all as the cost" (the maintainer, on every flagged case of the sphere cloud built into every tape)

`1683203c` against `24f1d36e` (24f1d36e2b8af8f4dc1f21bf11bf9b506c592f69), 2026-12-17.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 4 faster, 0 differ, 0 lost, 248 cases

- base: 24f1d36e (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 1683203c (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 21.4 ms | 19.1 ms | -11.1% | [-18.8%, -2.1%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 40.6 ms | 40.6 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 75.6 ms | 75.4 ms | -0.3% | [-1.5%, +1.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.3 ms | 19.7 ms | +1.9% | [+0.6%, +3.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 43.0 ms | 43.0 ms | +0.0% | [-0.5%, +0.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 84.6 ms | 85.6 ms | +1.1% | [+0.7%, +1.6%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 142 ms | 142 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.9 ms | 76.4 ms | -0.8% | [-1.6%, +0.1%] | +0.0% | ~ | surface/leaf 1.86x |
| `ClosestSurface/union/closestSurface/float/host` | 149 ms | 150 ms | +0.3% | [-0.6%, +1.1%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 78.6 ms | 79.0 ms | +0.5% | [+0.3%, +0.8%] | +0.0% | ~ | surface/leaf 1.89x |
| `ClosestSurface/cloud/closestSurface/double/host` | 161 ms | 161 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 82.6 ms | 81.9 ms | -0.9% | [-1.3%, -0.6%] | +0.0% | ~ | surface/leaf 1.96x |
| `ClosestSurface/union/closestSurface/double/host` | 157 ms | 159 ms | +1.0% | [-0.5%, +2.6%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 84.3 ms | 83.5 ms | -1.0% | [-2.3%, +0.4%] | +0.0% | ~ | surface/leaf 1.90x |
| `ConnectedComponents/shells/build-coarse/float/host` | 150 ms | 156 ms | +3.4% | [+1.6%, +6.4%] | +0.0% | minor |  |
| `ConnectedComponents/shells/build-fine/float/host` | 688 ms | 706 ms | +2.6% | [+2.1%, +3.2%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 157 ms | 155 ms | -1.2% | [-2.8%, +0.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 709 ms | 698 ms | -1.5% | [-3.1%, +0.0%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 14.0 ms | 13.9 ms | -1.1% | [-2.1%, -0.2%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.81 ms | 6.88 ms | +1.1% | [+0.7%, +1.6%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.32 ms | 1.34 ms | +1.7% | [+0.6%, +2.8%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.6 ms | 13.5 ms | -0.3% | [-0.9%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.02 ms | 7.04 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.30 ms | 1.32 ms | +1.6% | [-0.2%, +3.5%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 40.0 ms | 39.7 ms | -0.8% | [-1.2%, -0.4%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.5 ms | 21.5 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 570 µs | 568 µs | -0.3% | [-1.3%, +0.6%] | +0.0% | ~ | whole/own 69.86x |
| `DomainObject/partsOwn/labelAt/float/host` | 306 µs | 302 µs | -1.3% | [-1.9%, -0.7%] | +0.0% | ~ | whole/own 71.02x |
| `DomainObject/partsWhole/labels/double/host` | 40.1 ms | 40.3 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 22.7 ms | 23.0 ms | +1.6% | [+0.4%, +2.7%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 592 µs | 598 µs | +0.9% | [-1.0%, +2.8%] | +0.0% | ~ | whole/own 67.39x |
| `DomainObject/partsOwn/labelAt/double/host` | 318 µs | 321 µs | +0.9% | [-0.1%, +1.9%] | +0.0% | ~ | whole/own 71.75x |
| `Fused/csg/signedDistance/float/host` | 4.54 ms | 4.57 ms | +0.5% | [-0.7%, +1.8%] | - | ~ | tape/fused 2.89x |
| `Fused/smooth/signedDistance/float/host` | 12.4 ms | 12.5 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/float/host` | 991 µs | 988 µs | -0.3% | [-0.8%, +0.2%] | - | ~ | tape/fused 16.59x |
| `Fused/drilled-mesh/signedDistance/float/host` | 47.7 ms | 47.7 ms | -0.0% | [-0.9%, +0.9%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 49.0 ms | 48.1 ms | -1.8% | [-2.0%, -1.6%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.64 ms | 4.61 ms | -0.7% | [-1.1%, -0.4%] | - | ~ | tape/fused 2.90x |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.9 ms | +0.4% | [-0.6%, +1.4%] | - | ~ | tape/fused 2.07x |
| `Fused/chain16/signedDistance/double/host` | 3.89 ms | 3.96 ms | +1.8% | [+0.9%, +2.6%] | - | ~ | tape/fused 4.20x |
| `Fused/drilled-mesh/signedDistance/double/host` | 54.3 ms | 56.9 ms | +4.9% | [-3.9%, +11.6%] | +0.0% | ~ | tape/fused 0.98x (was 1.06x) |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 57.6 ms | 55.9 ms | -2.8% | [-3.3%, -2.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 27.3 ms | 27.0 ms | -1.2% | [-4.4%, +2.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 16.0 ms | 16.1 ms | +0.6% | [-2.7%, +3.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 346 ms | 331 ms | -4.2% | [-10.4%, +2.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 238 ms | 234 ms | -1.5% | [-2.9%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 93.2 ms | 92.0 ms | -1.2% | [-2.2%, -0.3%] | +0.0% | ~ | tape/fused 3.60x |
| `MeshCSG/smooth-fused/frame/float/host` | 83.1 ms | 81.9 ms | -1.5% | [-2.8%, -0.1%] | +0.0% | ~ | tape/fused 2.86x |
| `MeshCSG/union-tape/firstHit/double/host` | 30.0 ms | 29.8 ms | -0.6% | [-1.0%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.7 ms | 17.7 ms | -0.3% | [-3.0%, +2.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 374 ms | 374 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 252 ms | 251 ms | -0.5% | [-1.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 100 ms | 100 ms | -0.0% | [-1.4%, +1.3%] | +0.0% | ~ | tape/fused 3.73x |
| `MeshCSG/smooth-fused/frame/double/host` | 88.9 ms | 89.5 ms | +0.7% | [-0.0%, +1.6%] | +0.0% | ~ | tape/fused 2.81x |
| `MeshTape/mesh/firstHit/float/host` | 50.0 ms | 49.7 ms | -0.5% | [-2.3%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 51.0 ms | 50.3 ms | -1.3% | [-3.0%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 20.0 ms | 20.1 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 83.5 ms | 83.5 ms | +0.0% | [-0.8%, +0.8%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 52.2 ms | 51.7 ms | -1.0% | [-1.6%, -0.3%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/float/host` | 26.1 ms | 26.4 ms | +1.0% | [-1.4%, +3.4%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/float/host` | 86.5 ms | 86.3 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 27.0 ms | 26.6 ms | -1.5% | [-3.3%, +0.4%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 55.6 ms | 56.0 ms | +0.7% | [-0.0%, +1.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 55.1 ms | 54.9 ms | -0.5% | [-3.0%, +3.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.9 ms | 21.2 ms | +1.6% | [-1.0%, +4.3%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 90.0 ms | 90.6 ms | +0.7% | [+0.3%, +1.0%] | +0.0% | ~ | mesh/tape 0.62x |
| `MeshTape/tape/firstCrossing/double/host` | 57.5 ms | 57.7 ms | +0.4% | [-1.0%, +1.8%] | +0.0% | ~ | mesh/tape 0.95x |
| `MeshTape/tape/frame/double/host` | 27.7 ms | 27.8 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 94.4 ms | 92.8 ms | -1.6% | [-1.8%, -1.5%] | +0.0% | ~ | mesh/view 0.60x |
| `MeshTape/view/frame/double/host` | 30.8 ms | 30.2 ms | -1.7% | [-3.8%, +0.4%] | +0.0% | ~ | mesh/view 0.70x (was 0.68x) |
| `PointCloudBVH/uniform/build/float/host` | 55.0 ms | 54.6 ms | -0.7% | [-0.9%, -0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 150 ms | 151 ms | +0.7% | [-1.8%, +3.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 375 ms | 377 ms | +0.7% | [-0.7%, +2.0%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 82.2 ms | 82.6 ms | +0.5% | [-0.5%, +1.5%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.81 ms | 6.77 ms | -0.7% | [-1.7%, +0.4%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 57.0 ms | 56.9 ms | -0.1% | [-1.3%, +1.1%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 166 ms | 170 ms | +2.3% | [+0.9%, +3.7%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 402 ms | 400 ms | -0.4% | [-2.0%, +1.2%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 91.2 ms | 91.2 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 7.06 ms | 6.99 ms | -1.0% | [-1.9%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.0 ms | 14.2 ms | +1.6% | [-4.3%, +7.8%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 118 ms | 119 ms | +1.5% | [+0.6%, +2.5%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 485 ms | 484 ms | -0.2% | [-0.9%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 146 ms | 145 ms | -0.6% | [-1.1%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 822 ms | 819 ms | -0.3% | [-0.5%, -0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 15.4 ms | 15.4 ms | -0.4% | [-3.3%, +2.7%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 123 ms | 123 ms | -0.2% | [-2.0%, +1.7%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 505 ms | 499 ms | -1.2% | [-1.4%, -1.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 149 ms | 149 ms | +0.5% | [+0.2%, +0.8%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 821 ms | 826 ms | +0.6% | [-0.2%, +1.5%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 55.8 ms | 56.2 ms | +0.7% | [+0.5%, +0.8%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 137 ms | 136 ms | -0.5% | [-1.6%, +0.6%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 279 ms | 281 ms | +0.7% | [-0.4%, +1.8%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 154 ms | 153 ms | -0.1% | [-0.9%, +0.7%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 138 ms | 138 ms | +0.6% | [-0.3%, +1.5%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 59.3 ms | 58.8 ms | -0.9% | [-2.3%, +0.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 152 ms | 150 ms | -1.2% | [-1.6%, -0.7%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 306 ms | 307 ms | +0.3% | [-0.2%, +0.9%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 171 ms | 172 ms | +0.4% | [-1.0%, +1.9%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 157 ms | 156 ms | -0.2% | [-2.4%, +2.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 12.1 ms | 12.1 ms | -0.0% | [-1.3%, +1.3%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 117 ms | 117 ms | -0.1% | [-1.6%, +1.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 330 ms | 329 ms | -0.3% | [-1.3%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 160 ms | 160 ms | +0.1% | [-0.3%, +0.4%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 327 ms | 324 ms | -0.9% | [-1.8%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.9 ms | 14.2 ms | +2.4% | [+1.1%, +3.7%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 118 ms | 117 ms | -0.7% | [-2.9%, +1.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 359 ms | 354 ms | -1.3% | [-2.3%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 172 ms | 172 ms | -0.1% | [-1.6%, +1.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 323 ms | 316 ms | -2.1% | [-3.2%, -0.9%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 36.5 ms | 36.6 ms | +0.0% | [-0.7%, +0.8%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 39.7 ms | 39.7 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/float/host` | 49.9 ms | 50.4 ms | +1.0% | [-0.8%, +2.8%] | +0.0% | ~ | hand/api 0.95x |
| `Ray/mesh/firstHit-handrolled/float/host` | 47.5 ms | 47.9 ms | +0.8% | [-1.0%, +2.8%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 41.8 ms | 41.8 ms | -0.0% | [-1.8%, +1.8%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 83.2 ms | 84.4 ms | +1.5% | [-2.0%, +5.1%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/float/host` | 75.0 ms | 70.4 ms | -6.1% | [-12.8%, +1.6%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 6.32 ms | 5.43 ms | -14.0% | [-26.9%, +3.4%] | - | ~ | tape/fused 1.43x (was 1.20x) |
| `Ray/csg-tape/firstHit/float/host` | 7.60 ms | 7.79 ms | +2.4% | [+1.4%, +3.4%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 57.2 ms | 56.0 ms | -2.0% | [-4.9%, +1.0%] | +0.0% | ~ | hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled/double/host` | 55.1 ms | 54.4 ms | -1.4% | [-3.7%, +1.0%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 47.6 ms | 47.8 ms | +0.4% | [-0.6%, +1.4%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 101 ms | 102 ms | +0.5% | [-3.8%, +5.1%] | +0.0% | ~ | triangles/polygons 0.55x |
| `Ray/mesh-polygons/intersects/double/host` | 82.4 ms | 82.3 ms | -0.1% | [-2.3%, +2.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.62 ms | 5.57 ms | -0.9% | [-3.0%, +1.3%] | - | ~ | tape/fused 1.43x |
| `Ray/csg-tape/firstHit/double/host` | 8.09 ms | 7.97 ms | -1.5% | [-1.8%, -1.3%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.6 ms | 17.4 ms | -1.3% | [-1.7%, -1.0%] | - | ~ | marched/traced 6.95x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 121 ms | 121 ms | -0.2% | [-0.5%, +0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 22.2 ms | 22.3 ms | +0.6% | [+0.1%, +1.2%] | +0.0% | ~ | marched/traced 6.60x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 148 ms | 147 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.9 ms | 36.4 ms | +1.3% | [+1.0%, +1.5%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.3 ms | 19.5 ms | +0.7% | [+0.3%, +1.2%] | - | ~ | marched/traced 6.54x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 128 ms | 127 ms | -0.2% | [-0.4%, -0.0%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.8 ms | 23.6 ms | -0.9% | [-2.0%, +0.1%] | +0.0% | ~ | marched/traced 6.48x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 153 ms | 153 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 38.8 ms | 38.6 ms | -0.6% | [-1.2%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 50.2 ms | 50.2 ms | +0.1% | [-1.2%, +1.4%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 50.6 ms | 50.1 ms | -1.1% | [-2.6%, +0.6%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.57 ms | 7.66 ms | +1.2% | [-0.2%, +2.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.14 ms | 6.12 ms | -0.3% | [-1.5%, +0.8%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 185 ms | 185 ms | +0.1% | [-1.4%, +1.7%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 164 ms | 164 ms | +0.0% | [-0.6%, +0.6%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 71.1 ms | 71.6 ms | +0.6% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 58.3 ms | 58.3 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | hit/crossing 1.23x |
| `RayCrossing/mesh/firstHit/double/host` | 56.4 ms | 56.3 ms | -0.1% | [-1.5%, +1.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 56.3 ms | 56.0 ms | -0.6% | [-1.3%, +0.1%] | +0.0% | ~ | hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.84 ms | 8.05 ms | +2.7% | [+1.7%, +3.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.31 ms | 6.42 ms | +1.7% | [+0.5%, +2.9%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 214 ms | 213 ms | -0.4% | [-2.0%, +1.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 191 ms | 189 ms | -1.1% | [-2.4%, +0.2%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 83.1 ms | 85.8 ms | +3.3% | [-2.2%, +8.8%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 68.7 ms | 68.4 ms | -0.5% | [-1.9%, +1.1%] | +0.0% | ~ | hit/crossing 1.25x (was 1.21x) |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.7 ms | 11.5 ms | -1.8% | [-6.1%, +2.8%] | +0.0% | ~ | marched/traced 4.72x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 53.5 ms | 54.0 ms | +0.9% | [-0.1%, +2.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.36 ms | 8.17 ms | -2.3% | [-5.1%, +0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 2.05 ms | 2.16 ms | +5.4% | [-2.4%, +13.2%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.91 ms | 7.07 ms | +2.4% | [+1.8%, +3.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 12.0 ms | 12.2 ms | +1.7% | [+0.1%, +3.2%] | +0.0% | ~ | marched/traced 5.44x (was 5.90x) |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 70.7 ms | 66.2 ms | -6.4% | [-14.4%, +3.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.94 ms | 9.13 ms | +2.2% | [+0.9%, +3.5%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.14 ms | 2.36 ms | +10.4% | [-6.1%, +27.8%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.17 ms | 7.13 ms | -0.6% | [-1.2%, -0.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 246 ms | 246 ms | -0.2% | [-2.6%, +2.3%] | +0.0% | ~ | marched/traced 1.44x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 345 ms | 355 ms | +2.7% | [-4.5%, +10.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 245 ms | 246 ms | +0.2% | [-1.5%, +2.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 259 ms | 259 ms | -0.0% | [-2.6%, +2.6%] | +0.0% | ~ | marched/traced 1.49x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 379 ms | 386 ms | +2.1% | [-3.3%, +9.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 260 ms | 261 ms | +0.6% | [-4.1%, +5.4%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.42 ms | 7.47 ms | +0.8% | [-1.0%, +2.6%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 12.1 ms | 12.0 ms | -1.0% | [-2.5%, +0.5%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 269 ms | 271 ms | +0.6% | [-1.9%, +3.2%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.7 ms | 12.6 ms | -0.2% | [-2.3%, +2.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 31.4 ms | 30.8 ms | -1.9% | [-5.0%, +1.3%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.7 ms | 22.3 ms | -1.7% | [-4.1%, +0.8%] | +0.0% | ~ | regions/hit 1.38x |
| `Regions/particles/region/double/host` | 7.73 ms | 7.72 ms | -0.2% | [-2.0%, +1.7%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.4 ms | 12.5 ms | +0.5% | [-0.8%, +1.8%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 287 ms | 288 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.1 ms | 13.2 ms | +0.8% | [-0.8%, +2.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 33.2 ms | 33.2 ms | -0.1% | [-1.3%, +1.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 24.2 ms | 24.3 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ | regions/hit 1.37x |
| `Render/csg/frame/float/host` | 13.4 ms | 13.3 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.4 ms | 13.3 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 20.1 ms | 19.9 ms | -0.9% | [-1.3%, -0.4%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.4 ms | 14.2 ms | -1.7% | [-2.3%, -1.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.1 ms | 14.1 ms | -0.4% | [-2.4%, +1.7%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 21.6 ms | 21.2 ms | -1.9% | [-5.3%, +1.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.9 ms | 70.1 ms | +1.6% | [+1.0%, +2.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 73.0 ms | 75.8 ms | +3.9% | [-1.9%, +9.7%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 58.6 ms | 59.2 ms | +0.9% | [+0.3%, +1.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 38.1 ms | 38.0 ms | -0.3% | [-1.2%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 97.1 ms | 96.0 ms | -1.2% | [-2.9%, +0.6%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 66.0 ms | 66.4 ms | +0.6% | [-0.3%, +1.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 43.5 ms | 43.1 ms | -0.9% | [-2.9%, +1.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 114 ms | 114 ms | +0.2% | [-2.3%, +2.7%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 78.0 ms | 77.8 ms | -0.3% | [-2.3%, +1.6%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 310 ms | 316 ms | +2.2% | [+0.9%, +3.5%] | +0.0% | ~ | tape/fused 0.99x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 312 ms | 314 ms | +0.9% | [+0.3%, +1.4%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 104 ms | 98.4 ms | -5.6% | [-10.3%, -0.8%] | +0.0% | faster |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 381 ms | 375 ms | -1.6% | [-6.4%, +3.7%] | +0.0% | ~ | tape/fused 1.07x (was 1.00x) |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 380 ms | 402 ms | +6.0% | [-3.0%, +15.0%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 171 ms | 175 ms | +2.0% | [+1.0%, +3.0%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 216 ms | 199 ms | -7.6% | [-14.6%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 146 ms | 146 ms | +0.4% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 91.0 ms | 91.1 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 136 ms | 137 ms | +0.5% | [-1.3%, +2.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 77.2 ms | 75.8 ms | -1.8% | [-5.4%, +2.0%] | +0.0% | ~ | surface/leaf 1.81x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 64.1 ms | 63.0 ms | -1.7% | [-4.4%, +1.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 36.2 ms | 36.7 ms | +1.5% | [-2.8%, +5.9%] | +0.0% | ~ | surface/hit 1.72x (was 1.77x) |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 148 ms | +1.8% | [+0.6%, +3.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 92.6 ms | 92.6 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 149 ms | 156 ms | +4.6% | [-0.6%, +9.9%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 84.3 ms | 84.0 ms | -0.4% | [-2.4%, +1.7%] | +0.0% | ~ | surface/leaf 1.86x (was 1.77x) |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 74.2 ms | 73.2 ms | -1.3% | [-7.0%, +4.8%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 41.3 ms | 40.9 ms | -1.0% | [-3.8%, +2.7%] | +0.0% | ~ | surface/hit 1.79x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 13.2 ms | +1.6% | [-0.5%, +3.8%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.65 ms | 4.59 ms | -1.3% | [-1.4%, -1.2%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 25.1 ms | 25.5 ms | +1.7% | [+0.5%, +2.9%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 41.0 ms | 40.5 ms | -1.2% | [-3.1%, +0.7%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.80 ms | 1.79 ms | -1.0% | [-2.1%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 152 µs | 141 µs | -7.3% | [-11.1%, -3.2%] | - | faster |  |
| `Tape/sphere/signedDistance-x16/float/host` | 30.7 ms | 30.7 ms | +0.1% | [-1.2%, +1.4%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.73 ms | 5.68 ms | -0.8% | [-1.5%, -0.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.3 ms | 16.4 ms | +0.4% | [-0.6%, +1.4%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.68 ms | 4.69 ms | +0.2% | [-0.7%, +1.1%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.3 ms | 13.4 ms | +0.7% | [-0.7%, +2.2%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.63 ms | 4.66 ms | +0.6% | [-1.9%, +3.1%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.9 ms | 26.7 ms | -0.9% | [-3.5%, +1.7%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 42.4 ms | 42.2 ms | -0.5% | [-2.7%, +1.8%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.82 ms | 1.78 ms | -2.2% | [-5.2%, +1.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 303 µs | 284 µs | -6.4% | [-6.9%, -5.9%] | - | faster |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.8 ms | 30.5 ms | +2.4% | [+0.4%, +4.5%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.82 ms | 7.81 ms | -0.1% | [-2.0%, +1.8%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.8 ms | 16.6 ms | -1.0% | [-2.7%, +0.7%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.88 ms | 7.88 ms | +0.0% | [-0.0%, +0.0%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 43.0 ms | 43.2 ms | +0.4% | [-0.8%, +1.6%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 220 ms | 219 ms | -0.7% | [-2.8%, +1.4%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 43.2 ms | 43.5 ms | +0.6% | [-1.6%, +2.9%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 214 ms | 216 ms | +0.5% | [-0.9%, +1.9%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.85 ms | 7.77 ms | -1.0% | [-2.3%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.6 ms | 12.4 ms | -1.4% | [-2.2%, -0.6%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 413 µs | 417 µs | +1.0% | [-0.6%, +2.7%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 929 µs | 931 µs | +0.3% | [-1.2%, +1.8%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.91 ms | 3.92 ms | +0.4% | [-0.5%, +1.3%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.44 ms | 8.43 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.6 ms | 13.4 ms | -1.2% | [-1.8%, -0.6%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 431 µs | 434 µs | +0.7% | [-0.2%, +1.5%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 965 µs | 967 µs | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.22 ms | 4.19 ms | -0.7% | [-2.4%, +1.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 917.3 s → 935.7 s (+2.0%), the largest peak 1673 MB → 1658 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.8 s | -1.2% | 639 MB | 640 MB | +0.1% | ~ |
| `BVHRefit` | 4.5 s | 4.5 s | -2.0% | 532 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.8 s | 19.6 s | -0.9% | 974 MB | 974 MB | +0.0% | ~ |
| `BVHUnionMixed` | 8.0 s | 8.1 s | +0.7% | 593 MB | 594 MB | +0.0% | ~ |
| `ClosestPrimitive` | 33.1 s | 33.8 s | +2.1% | 1319 MB | 1344 MB | +1.9% | ~ |
| `ClosestSurface` | 30.7 s | 30.8 s | +0.5% | 1323 MB | 1325 MB | +0.2% | ~ |
| `ConnectedComponents` | 17.1 s | 17.4 s | +1.7% | 915 MB | 935 MB | +2.2% | ~ |
| `Domain` | 20.6 s | 20.2 s | -1.9% | 1041 MB | 1072 MB | +3.0% | ~ |
| `DomainObject` | 17.8 s | 18.1 s | +1.8% | 944 MB | 974 MB | +3.1% | ~ |
| `EBGrid` | 14.8 s | 15.4 s | +3.6% | 829 MB | 829 MB | +0.1% | ~ |
| `Fused` | 26.5 s | 26.8 s | +1.5% | 1294 MB | 1337 MB | +3.4% | ~ |
| `LaunchTuning` | 42.3 s | 42.8 s | +1.2% | 1329 MB | 1330 MB | +0.1% | ~ |
| `Mesh` | 16.2 s | 16.5 s | +1.6% | 833 MB | 834 MB | +0.1% | ~ |
| `MeshCSG` | 45.1 s | 44.9 s | -0.5% | 1354 MB | 1379 MB | +1.8% | ~ |
| `MeshClosestPoint` | 14.7 s | 14.8 s | +0.3% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.2 s | 7.5 s | +4.1% | 586 MB | 586 MB | -0.0% | ~ |
| `MeshReconcile` | 7.0 s | 7.1 s | +1.8% | 588 MB | 588 MB | +0.0% | ~ |
| `MeshTape` | 46.3 s | 48.1 s | +4.1% | 1385 MB | 1409 MB | +1.7% | ~ |
| `PointCloud` | 7.5 s | 7.7 s | +2.4% | 586 MB | 586 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.1 s | +3.3% | 497 MB | 497 MB | -0.0% | ~ |
| `PointCloudHashGridBuild` | 3.3 s | 3.4 s | +2.6% | 471 MB | 471 MB | +0.0% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +2.5% | 524 MB | 524 MB | +0.1% | ~ |
| `QueryOrder` | 11.6 s | 11.6 s | +0.3% | 756 MB | 756 MB | +0.0% | ~ |
| `Ray` | 40.3 s | 41.7 s | +3.4% | 1335 MB | 1347 MB | +0.9% | ~ |
| `RayCSG` | 36.7 s | 37.7 s | +2.8% | 1265 MB | 1261 MB | -0.3% | ~ |
| `RayCrossing` | 49.9 s | 52.0 s | +4.2% | 1527 MB | 1553 MB | +1.7% | ~ |
| `RayParticles` | 54.1 s | 56.5 s | +4.4% | 1544 MB | 1640 MB | +6.2% | ~ |
| `RayShell` | 42.5 s | 44.6 s | +4.9% | 1320 MB | 1315 MB | -0.4% | ~ |
| `Regions` | 33.9 s | 34.6 s | +2.0% | 1296 MB | 1289 MB | -0.6% | ~ |
| `Render` | 40.4 s | 41.8 s | +3.3% | 1321 MB | 1320 MB | -0.1% | ~ |
| `RenderSection` | 33.4 s | 34.2 s | +2.6% | 1273 MB | 1288 MB | +1.2% | ~ |
| `ShapeFamilies` | 8.9 s | 8.7 s | -1.9% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.8 s | 8.8 s | -1.0% | 585 MB | 584 MB | -0.0% | ~ |
| `SphereCloudBVH` | 5.2 s | 5.0 s | -4.2% | 550 MB | 550 MB | +0.0% | ~ |
| `SphereCloudRays` | 32.1 s | 32.2 s | +0.2% | 1297 MB | 1296 MB | -0.1% | ~ |
| `SphereContacts` | 4.5 s | 4.4 s | -0.4% | 515 MB | 515 MB | +0.0% | ~ |
| `SurfaceParts` | 47.1 s | 47.9 s | +1.7% | 1673 MB | 1658 MB | -0.9% | ~ |
| `Tape` | 19.0 s | 19.4 s | +2.1% | 1007 MB | 1036 MB | +2.9% | ~ |
| `TapeBVHUnion` | 16.9 s | 17.0 s | +0.4% | 888 MB | 908 MB | +2.3% | ~ |
| `Weld` | 30.7 s | 31.4 s | +2.3% | 1282 MB | 1291 MB | +0.7% | ~ |
| **all, in both** | 917.3 s | 935.7 s | +2.0% | 1673 MB | 1658 MB | -0.9% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (6 cases): ConnectedComponents/shells/build-coarse/float/host, Fused/drilled-mesh/signedDistance/double/host, MeshTape/mesh/firstCrossing/double/host, MeshTape/mesh/frame/double/host, RayShell/armadillo-tape/firstHit-marched/double/host, SurfaceParts/mesh-groups/firstHit/double/host

These probes compiled to the same code on both sides and were not run (128 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: red
base: 24f1d36e
base-fingerprint: 9aa9e0cd7cab74945b8d02a3041ebbf10fbadcda
head: 1683203c
head-fingerprint: ef933927e6143aaa9a3dd68d475e30d31095bcbe
cases: 340
rounds: 2
reps: 3
date: 2026-12-17
-->

## Device comparison (CUDA): red

**Accepted:** "We accept it. the sphere cloud must work everywhere." and "Accept all as the cost" (the maintainer, on every flagged case)

`1683203c` against `24f1d36e` (24f1d36e2b8af8f4dc1f21bf11bf9b506c592f69), 2026-12-17.

**VERDICT: MAJOR regression in 2 cases; do not merge until it is fixed or accepted (see Flagged above)**

Performance comparison: 2 major, 3 minor, 20 faster, 0 differ, 0 lost, 340 cases

- base: 24f1d36e (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 1683203c (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 343 µs | 383 µs | +11.6% | [+11.2%, +12.6%] | - | **MAJOR** | device 9.5x faster than the host (was 10.7x) |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.44 ms | 1.44 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 5.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 58.4 ms | 57.7 ms | -1.3% | [-7.2%, +4.9%] | - | ~ | device 3.4x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.08 ms | 1.08 ms | +0.3% | [-2.6%, +3.2%] | - | ~ | device 3.6x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 4.60 ms | 4.48 ms | -2.6% | [-5.0%, -0.1%] | - | ~ | device 1.9x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 534 ms | 534 ms | -0.1% | [-4.0%, +4.0%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 18.5 ms | 18.5 ms | -0.5% | [-6.3%, +5.8%] | - | ~ | device 3.7x faster than the host (was 4.5x) |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 6.95 ms | 6.96 ms | +0.1% | [-1.3%, +1.5%] | - | ~ | device 5.8x faster than the host; surface/leaf 2.65x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 14.9 ms | 15.4 ms | +3.1% | [-3.2%, +10.0%] | - | ~ | device 8.0x faster than the host (was 9.3x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.37 ms | 6.24 ms | -2.1% | [-3.9%, -0.1%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.46x (was 2.34x) |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 130 ms | 130 ms | -0.2% | [-5.0%, +4.8%] | - | ~ | device 0.6x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 50.5 ms | 50.4 ms | -0.2% | [-2.3%, +1.9%] | - | ~ | device 0.9x faster than the host; surface/leaf 2.58x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 61.4 ms | 60.7 ms | -1.1% | [-5.5%, +3.4%] | - | ~ | device 2.3x faster than the host (was 2.1x) |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 23.3 ms | 24.5 ms | +5.4% | [-3.6%, +14.6%] | - | ~ | device 2.7x faster than the host (was 2.9x); surface/leaf 2.48x (was 2.64x) |
| `Domain/particles/labels/float/hostdevice` | 3.72 ms | 4.22 ms | +13.7% | [-11.6%, +43.6%] | - | ~ | device 3.5x faster than the host (was 4.1x) |
| `Domain/particles/labelAt/float/hostdevice` | 2.42 ms | 2.40 ms | -0.7% | [-2.8%, +1.6%] | - | ~ | device 3.0x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 110 µs | 110 µs | -0.1% | [-6.2%, +6.3%] | - | ~ | device 13.4x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.29 ms | 7.27 ms | -0.3% | [-11.9%, +13.9%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 4.01 ms | 3.39 ms | -15.4% | [-18.9%, -11.7%] | - | faster | device 2.2x faster than the host (was 1.8x) |
| `Domain/particles/surfaceGroups/double/hostdevice` | 117 µs | 114 µs | -2.8% | [-4.9%, -0.6%] | - | ~ | device 13.3x faster than the host (was 12.7x) |
| `DomainObject/partsWhole/labels/float/hostdevice` | 13.2 ms | 13.1 ms | -0.7% | [-5.6%, +4.7%] | - | ~ | device 4.3x faster than the host (was 3.9x) |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 9.09 ms | 9.36 ms | +2.9% | [+1.5%, +4.4%] | - | ~ | device 3.6x faster than the host (was 3.2x) |
| `DomainObject/partsOwn/labels/float/hostdevice` | 270 µs | 268 µs | -0.5% | [-3.6%, +2.7%] | - | ~ | device 3.4x faster than the host (was 3.6x); whole/own 48.79x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 162 µs | 162 µs | +0.0% | [-0.6%, +1.0%] | - | ~ | device 2.2x faster than the host; whole/own 57.70x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 20.4 ms | 20.2 ms | -1.3% | [-6.4%, +3.9%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 12.1 ms | 10.8 ms | -10.9% | [-12.1%, -9.6%] | - | faster | device 2.3x faster than the host (was 2.1x) |
| `DomainObject/partsOwn/labels/double/hostdevice` | 408 µs | 414 µs | +1.3% | [-2.1%, +7.5%] | - | ~ | device 1.6x faster than the host; whole/own 48.78x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 268 µs | 212 µs | -21.0% | [-28.3%, -12.1%] | - | faster | device 1.7x faster than the host (was 1.4x); whole/own 51.01x (was 45.23x) |
| `Fused/csg/signedDistance/float/hostdevice` | 47.5 µs | 47.6 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 24.0x faster than the host; tape/fused 4.45x |
| `Fused/smooth/signedDistance/float/hostdevice` | 52.3 µs | 47.4 µs | -9.4% | [-16.5%, -1.1%] | - | faster | device 46.7x faster than the host (was 41.2x); tape/fused 7.46x (was 6.75x) |
| `Fused/chain16/signedDistance/float/hostdevice` | 49.1 µs | 49.1 µs | +0.1% | [-2.2%, +2.5%] | - | ~ | device 9.1x faster than the host; tape/fused 10.43x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.7 ms | 17.9 ms | +1.2% | [-3.9%, +6.5%] | - | ~ | device 6.5x faster than the host; tape/fused 1.66x (was 1.75x) |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.1 ms | 29.8 ms | -4.1% | [-8.3%, +0.1%] | - | ~ | device 4.0x faster than the host (was 4.2x) |
| `Fused/csg/signedDistance/double/hostdevice` | 668 µs | 1.21 ms | +80.3% | [-0.0%, +162.0%] | - | ~ | device 1.2x faster than the host (was 1.8x); tape/fused 0.83x (was 1.29x) |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.41 ms | 1.28 ms | -9.2% | [-18.1%, +1.7%] | - | ~ | device 2.0x faster than the host (was 1.8x); tape/fused 1.36x (was 1.23x) |
| `Fused/chain16/signedDistance/double/hostdevice` | 1.91 ms | 2.13 ms | +11.4% | [-18.1%, +47.5%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.00x (was 1.12x) |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 270 ms | 268 ms | -0.7% | [-2.5%, +1.2%] | - | ~ | device 0.5x faster than the host; tape/fused 1.02x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 269 ms | 273 ms | +1.4% | [-0.4%, +3.3%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 7.39 ms | 7.26 ms | -1.7% | [-5.4%, +2.2%] | +0.0% | ~ | device 12.4x faster than the host (was 12.0x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 9.01 ms | 8.35 ms | -7.4% | [-11.8%, -2.6%] | +0.0% | faster | device 10.6x faster than the host (was 12.0x); default/this 0.87x (was 0.82x) |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.42 ms | 8.35 ms | -0.8% | [-3.1%, +1.5%] | +0.0% | ~ | device 10.6x faster than the host; default/this 0.87x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.34 ms | 8.36 ms | +0.3% | [-0.8%, +1.3%] | +0.0% | ~ | device 10.7x faster than the host (was 11.9x); default/this 0.87x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 1.01 ms | 720 µs | -29.0% | [-29.4%, -28.6%] | +0.0% | faster | device 3.6x faster than the host (was 2.5x) |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.82 ms | 1.85 ms | +1.6% | [-0.5%, +3.6%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x (was 0.56x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.05 ms | -2.2% | [-2.7%, +9.3%] | +0.0% | ~ | device 2.4x faster than the host (was 2.3x); default/this 0.68x (was 0.94x) |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 891 µs | 850 µs | -4.7% | [-7.7%, -1.6%] | +0.0% | faster | device 3.0x faster than the host (was 2.8x); default/this 0.85x (was 1.14x) |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 745 µs | 736 µs | -1.3% | [-3.3%, +0.8%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 847 µs | 837 µs | -1.2% | [-4.4%, +2.2%] | +0.0% | ~ | device 10.6x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 877 µs | 739 µs | -15.7% | [-27.3%, +0.2%] | +0.0% | ~ | device 12.1x faster than the host (was 10.4x); default/this 0.99x (was 0.85x) |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 728 µs | 730 µs | +0.3% | [-0.5%, +1.1%] | +0.0% | ~ | device 12.0x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 139 ms | 141 ms | +1.7% | [+0.2%, +3.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 142 ms | 141 ms | -1.0% | [-3.1%, +1.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 142 ms | 142 ms | +0.0% | [-2.2%, +2.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 143 ms | 141 ms | -1.0% | [-3.5%, +1.5%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.45 ms | 1.32 ms | -8.5% | [-20.6%, +6.7%] | +0.0% | ~ | device 2.0x faster than the host (was 1.9x) |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 3.26 ms | 3.38 ms | +3.7% | [-19.2%, +30.4%] | +0.0% | ~ | device 0.8x faster than the host; default/this 0.39x (was 0.44x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 2.05 ms | 1.99 ms | -3.1% | [-4.0%, -2.2%] | +0.0% | faster | device 1.3x faster than the host; default/this 0.66x (was 0.70x) |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.59 ms | 1.54 ms | -3.3% | [-10.8%, +5.1%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.86x (was 0.91x) |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.44 ms | 7.20 ms | -3.2% | [-10.5%, +4.5%] | +0.0% | ~ | device 1.3x faster than the host (was 1.2x) |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.44 ms | 7.51 ms | +1.0% | [-3.9%, +6.0%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.96x (was 1.00x) |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.45 ms | 7.23 ms | -2.9% | [-5.2%, -0.5%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.42 ms | 7.26 ms | -2.1% | [-4.6%, +0.6%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.07 ms | 2.06 ms | -0.2% | [-1.3%, +0.9%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.72 ms | 3.47 ms | -6.7% | [-12.6%, +0.0%] | - | ~ | device 3.9x faster than the host (was 3.8x) |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.49 ms | 6.37 ms | -1.9% | [-2.3%, -1.5%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 61.9 ms | 56.6 ms | -8.5% | [-15.4%, -0.6%] | - | faster | device 3.6x faster than the host (was 3.3x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 95.3 ms | 95.0 ms | -0.2% | [-2.4%, +4.0%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 230 ms | 226 ms | -1.5% | [-2.6%, -0.4%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 22.9 ms | 22.5 ms | -1.6% | [-18.2%, +18.1%] | - | ~ | device 2.2x faster than the host; tape/fused 2.51x (was 2.70x) |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 23.1 ms | 24.0 ms | +3.7% | [-2.1%, +9.7%] | - | ~ | device 2.5x faster than the host (was 2.6x); tape/fused 3.96x (was 4.12x) |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 57.0 ms | 57.5 ms | +0.9% | [+0.1%, +1.7%] | - | ~ | device 4.6x faster than the host; tape/fused 3.94x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 18.7 ms | 18.0 ms | -3.7% | [-8.4%, +1.1%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 33.0 ms | 32.5 ms | -1.5% | [-3.2%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 36.7 ms | 35.4 ms | -3.5% | [-4.9%, -2.1%] | - | faster | device 0.8x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 532 ms | 534 ms | +0.3% | [-4.0%, +4.6%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 886 ms | 879 ms | -0.9% | [-2.1%, +0.4%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 2.03 s | 2.04 s | +0.4% | [-3.3%, +4.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 185 ms | 186 ms | +0.6% | [-4.7%, +6.1%] | - | ~ | device 0.3x faster than the host; tape/fused 2.87x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 300 ms | 303 ms | +1.0% | [+0.0%, +1.9%] | - | ~ | device 0.2x faster than the host; tape/fused 2.90x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 546 ms | 546 ms | +0.1% | [-4.2%, +4.5%] | - | ~ | device 0.5x faster than the host; tape/fused 3.74x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.16 ms | 1.17 ms | +0.9% | [-0.3%, +2.1%] | - | ~ | device 17.3x faster than the host (was 17.9x) |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.32 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 15.3x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.14 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 7.7x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 9.9x faster than the host; mesh/tape 0.33x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 3.01 ms | 2.78 ms | -7.7% | [-14.6%, +0.3%] | - | ~ | device 7.5x faster than the host; mesh/tape 0.47x (was 0.44x) |
| `MeshTape/tape/frame/float/hostdevice` | 4.56 ms | 4.58 ms | +0.4% | [-0.1%, +1.6%] | - | ~ | device 4.7x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.77 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 9.4x faster than the host; mesh/view 0.31x |
| `MeshTape/view/frame/float/hostdevice` | 5.83 ms | 6.07 ms | +4.0% | [-0.4%, +8.5%] | - | ~ | device 3.9x faster than the host (was 4.1x); mesh/view 0.35x (was 0.37x) |
| `MeshTape/mesh/firstHit/double/hostdevice` | 29.5 ms | 30.2 ms | +2.3% | [-1.6%, +6.5%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.3 ms | 30.5 ms | +0.6% | [-3.6%, +9.8%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `MeshTape/mesh/frame/double/hostdevice` | 21.8 ms | 22.3 ms | +2.3% | [+0.4%, +4.1%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `MeshTape/tape/firstHit/double/hostdevice` | 36.8 ms | 36.4 ms | -1.1% | [-2.1%, -0.2%] | - | ~ | device 1.0x faster than the host (was 1.0x); mesh/tape 0.83x (was 0.80x) |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 25.5 ms | 26.0 ms | +2.0% | [+0.3%, +3.6%] | - | ~ | device 0.8x faster than the host (was 0.9x); mesh/tape 1.17x |
| `MeshTape/tape/frame/double/hostdevice` | 27.6 ms | 27.8 ms | +0.7% | [-0.8%, +2.2%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.80x |
| `MeshTape/view/firstHit/double/hostdevice` | 37.3 ms | 37.1 ms | -0.7% | [-1.4%, +0.0%] | - | ~ | device 1.0x faster than the host (was 1.0x); mesh/view 0.82x (was 0.79x) |
| `MeshTape/view/frame/double/hostdevice` | 30.7 ms | 30.9 ms | +0.6% | [-0.7%, +1.9%] | - | ~ | device 0.8x faster than the host; mesh/view 0.72x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 608 µs | 603 µs | -0.8% | [-1.1%, -0.5%] | - | ~ | device 12.6x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.98 ms | 1.82 ms | -8.1% | [-15.0%, -0.0%] | - | faster | device 5.7x faster than the host (was 5.3x) |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 934 µs | 872 µs | -6.6% | [-12.1%, -0.3%] | - | faster | device 10.8x faster than the host (was 10.1x) |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.68 ms | 4.62 ms | -1.2% | [-2.4%, -0.0%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 3.16 ms | 3.26 ms | +3.3% | [-9.9%, +18.0%] | - | ~ | device 4.8x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.30 ms | 7.77 ms | +6.4% | [-6.4%, +20.1%] | - | ~ | device 1.0x faster than the host (was 1.1x) |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.94 ms | 7.93 ms | -0.1% | [-3.6%, +3.5%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.4 ms | 13.5 ms | +1.2% | [-0.4%, +2.8%] | - | ~ | device 0.7x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 21.0 ms | 20.1 ms | -4.4% | [-13.8%, +5.0%] | - | ~ | device 1.4x faster than the host (was 1.3x) |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 12.6 ms | 10.2 ms | -19.1% | [-30.1%, -4.5%] | - | faster | device 1.6x faster than the host (was 1.3x) |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.24 ms | 1.22 ms | -1.4% | [-3.7%, +1.0%] | - | ~ | device 7.7x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.69 ms | 3.68 ms | -0.4% | [-11.1%, +11.7%] | - | ~ | device 3.5x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 482 µs | 485 µs | +0.7% | [-15.6%, +20.0%] | - | ~ | device 17.2x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.50 ms | 4.55 ms | +1.3% | [-5.0%, +7.9%] | - | ~ | device 6.6x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.84 ms | 4.64 ms | -4.1% | [-17.7%, +12.2%] | - | ~ | device 4.9x faster than the host (was 4.7x) |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.60 ms | 8.43 ms | -1.9% | [-9.6%, +6.5%] | - | ~ | device 1.1x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.8 ms | 15.9 ms | +0.5% | [-0.5%, +2.5%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.07 ms | 3.94 ms | -3.3% | [-8.3%, +2.2%] | - | ~ | device 2.1x faster than the host (was 2.0x) |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 18.6 ms | 17.9 ms | -3.5% | [-10.6%, +4.4%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 12.9 ms | 12.9 ms | -0.4% | [-2.2%, +1.4%] | - | ~ | device 1.8x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.39 ms | 1.41 ms | +0.9% | [-0.6%, +2.4%] | - | ~ | device 11.7x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.66 ms | 4.65 ms | -0.1% | [-5.3%, +5.3%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 832 µs | 833 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 10.3x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.88 ms | 2.91 ms | +1.1% | [-0.3%, +2.4%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.17 ms | 4.16 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 17.7 ms | 16.5 ms | -6.9% | [-14.9%, +2.7%] | - | ~ | device 1.0x faster than the host (was 1.0x) |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 19.7 ms | 20.2 ms | +2.3% | [-9.4%, +15.8%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 7.76 ms | 7.74 ms | -0.3% | [-7.9%, +7.9%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 12.7 ms | 12.8 ms | +0.4% | [-5.2%, +6.4%] | - | ~ | device 1.7x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 19.6 ms | 17.3 ms | -11.6% | [-21.7%, +1.0%] | - | ~ | device 1.4x faster than the host (was 1.2x) |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.37 ms | 2.32 ms | -2.0% | [-6.3%, +2.7%] | - | ~ | device 5.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.66 ms | 6.67 ms | +0.1% | [-2.4%, +2.7%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.26 ms | 1.26 ms | +0.4% | [-16.4%, +20.6%] | - | ~ | device 7.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.58 ms | 2.58 ms | +0.1% | [-10.9%, +12.6%] | - | ~ | device 8.3x faster than the host (was 8.6x) |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.75 ms | 6.76 ms | +0.1% | [-7.1%, +8.0%] | - | ~ | device 2.9x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.9 ms | 31.3 ms | -7.8% | [-17.2%, +1.6%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 63.5 ms | 63.5 ms | -0.1% | [-15.9%, +18.7%] | - | ~ | device 0.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 16.8 ms | 17.0 ms | +1.2% | [-15.5%, +21.2%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 19.4 ms | 19.6 ms | +1.2% | [-13.0%, +17.6%] | - | ~ | device 1.1x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 35.8 ms | 35.6 ms | -0.5% | [-16.0%, +18.0%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 12.5 ms | 12.5 ms | +0.1% | [-4.6%, +5.0%] | +0.0% | ~ | device 3.7x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 9.72 ms | 9.72 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ | device 3.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 12.6 ms | 13.0 ms | +3.2% | [-0.5%, +7.0%] | +0.0% | ~ | device 3.6x faster than the host (was 3.8x) |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 10.3 ms | 10.4 ms | +0.9% | [-2.1%, +3.9%] | +0.0% | ~ | device 3.7x faster than the host (was 3.8x) |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 707 µs | 715 µs | +1.1% | [+1.0%, +1.3%] | - | ~ | device 17.0x faster than the host; hand/api 0.92x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.32 ms | -0.5% | [-1.2%, +0.3%] | - | ~ | device 15.1x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 662 µs | 655 µs | -1.2% | [-2.5%, +0.3%] | - | ~ | device 18.2x faster than the host (was 17.1x) |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.24 ms | 1.24 ms | -0.1% | [-0.8%, +0.5%] | - | ~ | device 15.7x faster than the host (was 15.2x) |
| `Ray/mesh/intersects-morton/float/hostdevice` | 627 µs | 626 µs | -0.1% | [-0.9%, +0.7%] | - | ~ | device 15.7x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.17 ms | 1.16 ms | -0.7% | [-1.4%, +0.1%] | - | ~ | device 14.5x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.20 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 11.8x faster than the host; triangles/polygons 0.60x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.48 ms | 2.48 ms | -0.1% | [-1.0%, +0.9%] | - | ~ | device 9.7x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.08 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 11.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.19 ms | +0.5% | [-0.3%, +1.2%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 602 µs | 631 µs | +4.8% | [-0.1%, +6.1%] | - | ~ | device 2.4x faster than the host (was 2.5x); tape/fused 1.15x (was 1.19x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 701 µs | 681 µs | -2.8% | [-8.7%, +3.8%] | - | ~ | device 2.6x faster than the host; tape/fused 1.32x (was 1.27x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 714 µs | 724 µs | +1.3% | [+0.9%, +1.8%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 889 µs | 897 µs | +0.9% | [-0.2%, +2.0%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.7 ms | 17.9 ms | -4.4% | [-9.2%, +0.4%] | - | ~ | device 0.7x faster than the host (was 0.7x); hand/api 0.96x (was 0.89x) |
| `Ray/mesh/firstHit-random/double/hostdevice` | 28.7 ms | 27.6 ms | -3.7% | [-17.5%, +11.7%] | - | ~ | device 0.8x faster than the host (was 0.7x); hand/api 0.98x (was 0.94x) |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 16.6 ms | 17.1 ms | +3.4% | [-12.0%, +22.4%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 26.9 ms | 27.0 ms | +0.5% | [-17.0%, +22.0%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.4 ms | 14.5 ms | +0.2% | [-17.8%, +22.4%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 23.9 ms | 24.6 ms | +2.8% | [-11.1%, +19.4%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.7 ms | 16.4 ms | +4.3% | [-8.7%, +20.0%] | - | ~ | device 0.9x faster than the host (was 0.9x); triangles/polygons 1.09x (was 1.19x) |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 23.4 ms | 24.4 ms | +4.6% | [-8.5%, +20.7%] | - | ~ | device 1.0x faster than the host (was 1.1x); triangles/polygons 1.13x (was 1.23x) |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.8 ms | 14.2 ms | +2.9% | [-11.9%, +20.8%] | - | ~ | device 0.9x faster than the host (was 1.0x) |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 21.1 ms | 21.0 ms | -0.3% | [-17.6%, +20.6%] | - | ~ | device 1.1x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.14 ms | 1.13 ms | -0.2% | [-17.1%, +20.1%] | - | ~ | device 1.4x faster than the host; tape/fused 1.17x (was 1.22x) |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.33 ms | 2.16 ms | -7.3% | [-17.9%, +3.8%] | - | ~ | device 0.9x faster than the host (was 0.8x); tape/fused 1.07x (was 1.27x) |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.39 ms | 1.33 ms | -4.2% | [-11.2%, +3.0%] | - | ~ | device 2.0x faster than the host (was 1.9x) |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.94 ms | 2.31 ms | -21.6% | [-37.4%, -0.4%] | - | faster | device 1.4x faster than the host (was 1.1x) |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.51 ms | 2.51 ms | -0.3% | [-3.4%, +2.9%] | - | ~ | device 3.0x faster than the host; marched/traced 3.60x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.94 ms | 2.95 ms | +0.3% | [-2.8%, +3.5%] | - | ~ | device 2.7x faster than the host; marched/traced 4.74x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.99 ms | 9.01 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 14.0 ms | +0.8% | [-0.2%, +1.8%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.41 ms | 2.41 ms | -0.0% | [-2.4%, +2.4%] | - | ~ | device 3.6x faster than the host; marched/traced 12.49x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.40 ms | 6.18 ms | -3.5% | [-11.7%, +5.8%] | - | ~ | device 2.5x faster than the host (was 2.8x); marched/traced 9.24x (was 8.61x) |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.4 ms | 30.1 ms | +2.4% | [+1.5%, +3.3%] | - | ~ | device 2.2x faster than the host (was 2.3x) |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 55.1 ms | 57.1 ms | +3.6% | [+3.4%, +3.8%] | - | minor | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.64 ms | 5.60 ms | -0.7% | [-6.7%, +5.6%] | - | ~ | device 2.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.57 ms | 9.50 ms | -0.7% | [-4.4%, +3.2%] | - | ~ | device 2.9x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 5.80 ms | 5.75 ms | -0.9% | [-14.5%, +14.7%] | - | ~ | device 1.3x faster than the host; marched/traced 26.49x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 9.82 ms | 9.81 ms | -0.1% | [-14.2%, +16.3%] | - | ~ | device 0.8x faster than the host; marched/traced 25.61x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 151 ms | 152 ms | +1.1% | [-10.5%, +14.1%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 254 ms | 251 ms | -1.2% | [-5.0%, +2.9%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.73 ms | 4.81 ms | +1.7% | [-6.2%, +10.3%] | - | ~ | device 1.8x faster than the host; marched/traced 21.90x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.2 ms | 12.4 ms | +2.4% | [-1.8%, +6.9%] | - | ~ | device 1.3x faster than the host; marched/traced 16.88x (was 17.49x) |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 103 ms | 105 ms | +2.2% | [-9.3%, +15.1%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 213 ms | 210 ms | -1.1% | [-5.1%, +3.0%] | - | ~ | device 0.5x faster than the host (was 0.6x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 17.7 ms | 18.0 ms | +1.2% | [-15.9%, +21.7%] | - | ~ | device 0.9x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 25.2 ms | 25.1 ms | -0.2% | [-13.2%, +14.5%] | - | ~ | device 1.1x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 653 µs | 649 µs | -0.6% | [-15.6%, +17.2%] | - | ~ | device 18.8x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.24 ms | 1.23 ms | -0.6% | [-12.1%, +12.3%] | - | ~ | device 16.3x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 706 µs | 710 µs | +0.6% | [-0.9%, +2.1%] | - | ~ | device 17.1x faster than the host; hit/crossing 0.91x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.31 ms | 1.31 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 15.3x faster than the host; hit/crossing 0.94x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 763 µs | 740 µs | -3.0% | [-5.6%, -0.3%] | - | faster | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 926 µs | 908 µs | -1.9% | [-6.9%, +3.3%] | - | ~ | device 3.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 664 µs | 635 µs | -4.3% | [-12.6%, +4.9%] | - | ~ | device 3.2x faster than the host (was 3.0x); hit/crossing 1.16x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 649 µs | 656 µs | +1.0% | [-2.4%, +4.5%] | - | ~ | device 3.6x faster than the host; hit/crossing 1.38x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.82 ms | 4.81 ms | -0.2% | [-0.7%, +0.2%] | - | ~ | device 10.1x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.9 ms | 10.4 ms | -4.4% | [-8.8%, +0.4%] | - | ~ | device 6.8x faster than the host (was 7.5x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.19 ms | 4.19 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 10.1x faster than the host; hit/crossing 1.15x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.10 ms | 9.08 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 6.8x faster than the host; hit/crossing 1.14x (was 1.19x) |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.9 ms | 53.9 ms | -6.9% | [-13.4%, -0.4%] | - | faster | device 3.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 79.8 ms | 79.3 ms | -0.7% | [-9.1%, +8.5%] | - | ~ | device 2.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 45.2 ms | 45.2 ms | -0.0% | [-14.2%, +16.2%] | - | ~ | device 3.2x faster than the host; hit/crossing 1.19x (was 1.28x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 60.9 ms | 60.8 ms | -0.2% | [-8.5%, +8.9%] | - | ~ | device 2.8x faster than the host (was 2.6x); hit/crossing 1.30x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 17.8 ms | 17.2 ms | -3.0% | [-16.4%, +11.9%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 29.7 ms | 27.6 ms | -6.9% | [-17.5%, +4.1%] | - | ~ | device 0.8x faster than the host (was 0.7x) |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 17.2 ms | 17.2 ms | +0.2% | [-17.4%, +21.6%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x (was 1.04x) |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 28.3 ms | 27.8 ms | -1.8% | [-16.5%, +15.2%] | - | ~ | device 0.8x faster than the host (was 0.7x); hit/crossing 0.99x (was 1.05x) |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.33 ms | 1.34 ms | +0.5% | [-9.4%, +11.6%] | - | ~ | device 2.0x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.39 ms | 2.32 ms | -3.2% | [-14.8%, +9.5%] | - | ~ | device 1.4x faster than the host (was 1.3x) |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.09 ms | 1.10 ms | +1.1% | [-3.0%, +5.4%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.22x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.13 ms | 1.15 ms | +2.0% | [-3.3%, +7.7%] | - | ~ | device 2.1x faster than the host (was 2.1x); hit/crossing 2.01x (was 2.11x) |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 63.6 ms | 63.7 ms | +0.2% | [-16.7%, +20.4%] | - | ~ | device 0.8x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 121 ms | 121 ms | +0.2% | [-13.4%, +15.9%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.8 ms | 58.9 ms | +1.9% | [-12.7%, +19.6%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.08x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 111 ms | 112 ms | +0.8% | [-12.0%, +15.3%] | - | ~ | device 0.6x faster than the host; hit/crossing 1.08x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 457 ms | 460 ms | +0.5% | [-2.0%, +3.0%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 717 ms | 719 ms | +0.3% | [-0.9%, +1.6%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 388 ms | 399 ms | +2.7% | [-0.8%, +6.5%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.15x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 540 ms | 530 ms | -1.8% | [-4.3%, +0.7%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.36x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.63 ms | 3.61 ms | -0.6% | [-0.8%, -0.4%] | - | ~ | device 1.2x faster than the host; marched/traced 3.37x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.77 ms | 4.81 ms | +0.8% | [+0.3%, +1.2%] | - | ~ | device 0.9x faster than the host; marched/traced 5.60x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.2 ms | +0.7% | [-0.6%, +2.0%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.6 ms | 26.9 ms | +1.1% | [-0.0%, +2.3%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.27 ms | 1.26 ms | -1.5% | [-2.9%, -0.2%] | - | ~ | device 2.5x faster than the host (was 2.4x) |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.86 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 98.0 µs | 95.8 µs | -2.2% | [-4.2%, -0.2%] | - | ~ | device 14.9x faster than the host (was 15.4x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 158 µs | 153 µs | -3.4% | [-6.3%, -0.3%] | - | faster | device 10.9x faster than the host (was 10.6x) |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 825 µs | 983 µs | +19.1% | [-0.1%, +38.5%] | - | ~ | device 2.4x faster than the host (was 2.9x) |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 964 µs | 963 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 36.4 ms | 36.3 ms | -0.2% | [-2.4%, +2.0%] | - | ~ | device 0.1x faster than the host; marched/traced 3.06x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 37.2 ms | 37.5 ms | +0.7% | [-1.0%, +2.4%] | - | ~ | device 0.1x faster than the host; marched/traced 6.09x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 112 ms | 111 ms | -1.4% | [-15.3%, +14.8%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 224 ms | 228 ms | +1.9% | [-8.0%, +12.6%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.4 ms | 16.9 ms | +2.9% | [+0.1%, +6.2%] | - | ~ | device 0.2x faster than the host (was 0.2x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 22.0 ms | 21.9 ms | -0.6% | [-1.4%, +0.2%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.12 ms | 1.15 ms | +2.6% | [-1.1%, +6.3%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.75 ms | 2.54 ms | -7.7% | [-16.6%, +3.0%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.50 ms | 5.99 ms | -7.8% | [-14.7%, +0.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.42 ms | 6.37 ms | -0.8% | [-10.2%, +9.4%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 21.7 ms | 21.9 ms | +1.2% | [-12.9%, +17.8%] | - | ~ | device 2.3x faster than the host (was 2.4x); marched/traced 2.71x (was 2.93x) |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 26.5 ms | 28.9 ms | +9.0% | [-1.4%, +21.1%] | - | ~ | device 1.9x faster than the host (was 2.1x); marched/traced 3.44x (was 3.85x) |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.4 ms | 59.3 ms | -6.3% | [-11.5%, -1.2%] | - | faster | device 4.2x faster than the host (was 3.5x) |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 102 ms | 99.5 ms | -2.6% | [-11.2%, +6.9%] | - | ~ | device 2.4x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 12.6 ms | 12.7 ms | +0.2% | [-17.5%, +21.5%] | - | ~ | device 4.0x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.6 ms | 16.7 ms | -5.3% | [-10.6%, +0.1%] | - | ~ | device 3.4x faster than the host (was 3.1x) |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 301 ms | 303 ms | +0.7% | [-4.9%, +6.6%] | - | ~ | device 0.2x faster than the host; marched/traced 1.90x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 344 ms | 347 ms | +1.0% | [-0.1%, +2.2%] | - | ~ | device 0.2x faster than the host; marched/traced 2.89x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 560 ms | 577 ms | +3.1% | [-2.0%, +8.3%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.01 s | 1.00 s | -0.3% | [-3.7%, +3.2%] | - | ~ | device 0.3x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 182 ms | 178 ms | -2.3% | [-13.0%, +9.7%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 230 ms | 234 ms | +1.6% | [-6.5%, +10.3%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.73 ms | 2.72 ms | -0.6% | [-8.1%, +7.5%] | - | ~ | device 2.8x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.58 ms | 3.52 ms | -1.5% | [-10.5%, +7.9%] | - | ~ | device 3.8x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 92.2 ms | 106 ms | +14.9% | [+13.9%, +16.6%] | - | **MAJOR** | device 2.8x faster than the host (was 3.9x); one-pass/each 0.03x (was 0.04x) |
| `Regions/particles/domainLabels/float/hostdevice` | 3.41 ms | 3.56 ms | +4.4% | [-11.1%, +22.6%] | - | ~ | device 3.8x faster than the host (was 4.0x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.40 ms | 7.53 ms | +1.8% | [-0.9%, +4.6%] | - | ~ | device 3.3x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 6.56 ms | 6.00 ms | -8.6% | [-16.5%, +0.8%] | - | ~ | device 2.9x faster than the host (was 2.7x); regions/hit 1.26x (was 1.13x) |
| `Regions/particles/region/double/hostdevice` | 3.45 ms | 3.47 ms | +0.7% | [-0.4%, +1.7%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 6.23 ms | 6.56 ms | +5.3% | [-8.9%, +20.7%] | - | ~ | device 2.0x faster than the host (was 2.1x) |
| `Regions/particles/regionByRegion/double/hostdevice` | 138 ms | 138 ms | -0.5% | [-6.1%, +5.5%] | - | ~ | device 2.2x faster than the host (was 2.4x); one-pass/each 0.05x (was 0.05x) |
| `Regions/particles/domainLabels/double/hostdevice` | 5.67 ms | 5.69 ms | +0.3% | [-10.7%, +12.6%] | - | ~ | device 2.4x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.8 ms | 15.9 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.4 ms | 12.5 ms | +0.7% | [-9.1%, +11.6%] | - | ~ | device 1.4x faster than the host; regions/hit 1.27x |
| `Render/csg/frame/float/hostdevice` | 2.56 ms | 2.59 ms | +1.2% | [+0.6%, +1.8%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.56 ms | 2.58 ms | +0.8% | [+0.6%, +1.1%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 1.97 ms | 2.01 ms | +2.3% | [-10.9%, +17.9%] | - | ~ | device 8.4x faster than the host (was 8.7x) |
| `Render/csg/frame/double/hostdevice` | 5.72 ms | 5.73 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.44 ms | 5.53 ms | +1.6% | [-6.3%, +10.3%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 23.9 ms | 24.5 ms | +2.9% | [-12.0%, +20.4%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.3 ms | +0.1% | [-5.0%, +5.7%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.9 ms | 33.5 ms | -4.1% | [-9.4%, +1.4%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 841 µs | 840 µs | -0.2% | [-9.9%, +10.5%] | +0.0% | ~ | device 11.1x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.65 ms | +0.1% | [-0.7%, +0.8%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 13.2 ms | 13.2 ms | -0.1% | [-5.6%, +5.6%] | +0.0% | ~ | device 3.8x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 10.5 ms | 11.1 ms | +5.9% | [-3.3%, +15.6%] | +0.0% | ~ | device 3.2x faster than the host (was 3.4x) |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.2 ms | 13.1 ms | -0.3% | [-0.7%, +0.2%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 15.1 ms | 14.5 ms | -4.1% | [-8.4%, +0.7%] | +0.0% | ~ | device 1.0x faster than the host (was 0.9x) |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 14.1 ms | 14.1 ms | -0.1% | [-1.0%, +0.9%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 11.2 ms | 11.3 ms | +0.7% | [-2.5%, +4.1%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.00 ms | 3.01 ms | +0.4% | [-0.0%, +0.9%] | +0.0% | ~ | device 7.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.78 ms | 4.79 ms | +0.1% | [-1.7%, +1.8%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.8 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ | device 5.2x faster than the host; tape/fused 1.36x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.1 ms | +0.0% | [-0.6%, +2.0%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.26x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.8 ms | 22.9 ms | +0.4% | [-2.6%, +3.6%] | +0.0% | ~ | device 3.8x faster than the host (was 4.6x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.9 ms | 30.3 ms | -2.0% | [-4.4%, +0.4%] | +0.0% | ~ | device 3.1x faster than the host (was 3.0x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 41.0 ms | 41.0 ms | +0.1% | [-16.0%, +19.0%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 42.4 ms | 42.2 ms | -0.5% | [-16.8%, +19.0%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 117 ms | 116 ms | -1.4% | [-12.9%, +12.0%] | +0.0% | ~ | device 0.8x faster than the host; tape/fused 1.07x (was 1.03x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 121 ms | 120 ms | -0.6% | [-10.1%, +10.0%] | +0.0% | ~ | device 0.8x faster than the host; tape/fused 1.08x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 121 ms | 123 ms | +2.0% | [-10.0%, +15.4%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 128 ms | 129 ms | +1.1% | [-8.6%, +11.7%] | +0.0% | ~ | device 0.8x faster than the host (was 0.8x) |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.49 ms | 1.49 ms | -0.1% | [-12.9%, +14.5%] | +0.0% | ~ | device 11.5x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 28.7 ms | 28.8 ms | +0.5% | [-16.3%, +20.3%] | +0.0% | ~ | device 0.7x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 8.52 ms | 8.53 ms | +0.1% | [-16.6%, +20.1%] | - | ~ | device 12.6x faster than the host (was 13.7x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.40 ms | 5.90 ms | +9.2% | [-0.1%, +20.5%] | - | ~ | device 11.0x faster than the host (was 12.0x); surface/leaf 1.45x (was 1.58x) |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 98.6 ms | 98.0 ms | -0.6% | [-2.0%, +0.8%] | - | ~ | device 3.8x faster than the host (was 3.7x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 62.3 ms | 62.5 ms | +0.3% | [-3.1%, +3.9%] | - | ~ | device 3.3x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 28.7 ms | 29.3 ms | +2.1% | [-5.4%, +10.3%] | - | ~ | device 5.1x faster than the host (was 5.7x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.38 ms | 9.53 ms | +1.6% | [-9.9%, +14.7%] | - | ~ | device 7.2x faster than the host; surface/hit 3.07x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.9 ms | 54.9 ms | -8.4% | [-16.7%, +0.1%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 35.9 ms | 36.6 ms | +1.9% | [-14.3%, +21.7%] | - | ~ | device 1.6x faster than the host; surface/leaf 1.50x (was 1.67x) |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 804 ms | 802 ms | -0.2% | [-3.8%, +3.5%] | - | ~ | device 0.4x faster than the host (was 0.6x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 535 ms | 541 ms | +1.0% | [-1.4%, +3.4%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 314 ms | 319 ms | +1.5% | [+0.7%, +2.3%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 120 ms | 120 ms | +0.4% | [-14.0%, +17.0%] | - | ~ | device 0.6x faster than the host; surface/hit 2.66x |
| `Tape/csg/signedDistance/float/hostdevice` | 210 µs | 212 µs | +0.7% | [-15.1%, +19.4%] | - | ~ | device 11.8x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.6 µs | 47.8 µs | +0.4% | [-0.8%, +1.6%] | - | ~ | device 24.5x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 353 µs | 353 µs | +0.0% | [-16.0%, +19.1%] | - | ~ | device 13.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.46 ms | 1.49 ms | +2.6% | [-10.2%, +17.1%] | - | ~ | device 9.6x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 71.4 µs | 71.7 µs | +0.5% | [-11.3%, +13.8%] | - | ~ | device 7.5x faster than the host (was 7.8x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 49.1 µs | 49.0 µs | -0.3% | [-6.4%, +6.3%] | - | ~ | device 4.9x faster than the host |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 654 µs | 652 µs | -0.4% | [-0.4%, -0.3%] | - | ~ | device 10.6x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 11.9x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 510 µs | 512 µs | +0.4% | [+0.3%, +0.5%] | - | ~ | device 7.1x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.2 µs | 48.7 µs | +0.9% | [+0.5%, +1.2%] | - | ~ | device 26.2x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 1.00 ms | +16.9% | [-0.1%, +34.0%] | - | ~ | device 2.6x faster than the host (was 3.0x) |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 193 µs | 688 µs | +256.2% | [-0.3%, +513.2%] | - | ~ | device 1.5x faster than the host (was 2.8x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.8x faster than the host (was 1.9x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.14 ms | 2.12 ms | -0.6% | [-0.7%, -0.5%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.9x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.59 ms | 1.64 ms | +3.2% | [+2.9%, +3.3%] | - | minor | device 7.9x faster than the host (was 8.2x) |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.81 ms | 3.81 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 10.7x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.65 ms | 6.51 ms | -2.2% | [-4.2%, -0.2%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.5x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.76 ms | 3.69 ms | -1.9% | [-11.1%, +8.8%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.35 ms | 4.45 ms | +2.5% | [+1.9%, +3.0%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 214 µs | 214 µs | -0.1% | [-6.2%, +6.3%] | - | ~ | device 1.8x faster than the host (was 1.9x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 810 µs | 856 µs | +5.6% | [+5.3%, +6.3%] | - | minor | device 1.0x faster than the host (was 1.1x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.41 ms | 2.30 ms | -4.4% | [-6.5%, -2.3%] | - | faster | device 1.7x faster than the host (was 1.6x) |
| `Weld/particles/region/double/hostdevice` | 5.80 ms | 5.45 ms | -6.1% | [-14.0%, +3.0%] | - | ~ | device 1.5x faster than the host (was 1.4x) |
| `Weld/particles/regionDistances/double/hostdevice` | 7.14 ms | 6.90 ms | -3.3% | [-3.8%, -2.8%] | - | faster | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 273 µs | 270 µs | -1.1% | [-3.4%, +1.3%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.19 ms | 1.22 ms | +1.9% | [+0.5%, +3.3%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.53 ms | 3.54 ms | +0.3% | [-1.5%, +2.0%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6195.2 s → 6507.8 s (+5.0%), the largest peak 6248 MB → 6512 MB; 1 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.4 s | 14.7 s | +2.6% | 660 MB | 660 MB | +0.1% | ~ |
| `BVHRefit` | 7.7 s | 7.7 s | -0.6% | 567 MB | 567 MB | -0.0% | ~ |
| `BVHUnion` | 26.6 s | 27.2 s | +2.4% | 1083 MB | 1082 MB | -0.1% | ~ |
| `BVHUnionMixed` | 12.2 s | 12.0 s | -1.7% | 677 MB | 678 MB | +0.1% | ~ |
| `ClosestPrimitive` | 115.7 s | 119.5 s | +3.3% | 1528 MB | 1551 MB | +1.5% | ~ |
| `ClosestSurface` | 150.0 s | 151.8 s | +1.2% | 1416 MB | 1445 MB | +2.0% | ~ |
| `ConnectedComponents` | 23.2 s | 24.0 s | +3.2% | 1085 MB | 1098 MB | +1.2% | ~ |
| `Domain` | 59.1 s | 59.9 s | +1.4% | 1133 MB | 1146 MB | +1.2% | ~ |
| `DomainObject` | 56.6 s | 58.4 s | +3.3% | 1093 MB | 1107 MB | +1.3% | ~ |
| `EBGrid` | 20.9 s | 21.0 s | +0.2% | 807 MB | 808 MB | +0.0% | ~ |
| `Fused` | 57.2 s | 57.1 s | -0.2% | 1313 MB | 1327 MB | +1.0% | ~ |
| `LaunchTuning` | 539.6 s | 559.4 s | +3.7% | 3564 MB | 3748 MB | +5.2% | ~ |
| `Mesh` | 22.7 s | 23.5 s | +3.3% | 865 MB | 865 MB | -0.0% | ~ |
| `MeshCSG` | 419.4 s | 439.2 s | +4.7% | 5407 MB | 5829 MB | +7.8% | ~ |
| `MeshClosestPoint` | 20.0 s | 20.2 s | +1.2% | 817 MB | 817 MB | +0.0% | ~ |
| `MeshIngest` | 11.8 s | 11.5 s | -2.3% | 592 MB | 592 MB | -0.0% | ~ |
| `MeshReconcile` | 11.7 s | 11.7 s | +0.4% | 569 MB | 569 MB | -0.1% | ~ |
| `MeshTape` | 805.6 s | 847.4 s | +5.2% | 6248 MB | 6512 MB | +4.2% | ~ |
| `PointCloud` | 13.7 s | 13.9 s | +1.0% | 621 MB | 622 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 8.0 s | 8.1 s | +1.9% | 567 MB | 567 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.3 s | 7.3 s | +1.1% | 567 MB | 567 MB | +0.0% | ~ |
| `Profiles` | 11.9 s | 12.1 s | +1.9% | 567 MB | 567 MB | +0.0% | ~ |
| `QueryOrder` | 17.1 s | 17.0 s | -0.6% | 748 MB | 748 MB | +0.0% | ~ |
| `Ray` | 194.4 s | 201.7 s | +3.8% | 3428 MB | 3608 MB | +5.2% | ~ |
| `RayCSG` | 221.6 s | 233.1 s | +5.2% | 3750 MB | 3944 MB | +5.2% | ~ |
| `RayCrossing` | 461.0 s | 473.5 s | +2.7% | 3732 MB | 3920 MB | +5.0% | ~ |
| `RayParticles` | 593.3 s | 674.2 s | +13.6% | 5344 MB | 5529 MB | +3.5% | **minor** |
| `RayShell` | 359.8 s | 384.7 s | +6.9% | 5094 MB | 5296 MB | +3.9% | ~ |
| `Regions` | 373.9 s | 387.8 s | +3.7% | 3912 MB | 4110 MB | +5.1% | ~ |
| `Render` | 274.7 s | 288.1 s | +4.9% | 5382 MB | 5444 MB | +1.1% | ~ |
| `RenderSection` | 306.6 s | 322.9 s | +5.3% | 5962 MB | 6258 MB | +5.0% | ~ |
| `ShapeFamilies` | 24.2 s | 24.2 s | -0.2% | 629 MB | 629 MB | +0.0% | ~ |
| `Shapes` | 25.2 s | 24.9 s | -1.3% | 643 MB | 643 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.4 s | 9.5 s | +0.7% | 568 MB | 568 MB | +0.0% | ~ |
| `SphereCloudRays` | 181.9 s | 184.5 s | +1.4% | 3701 MB | 3701 MB | -0.0% | ~ |
| `SphereContacts` | 8.9 s | 9.0 s | +1.3% | 567 MB | 567 MB | +0.0% | ~ |
| `SurfaceParts` | 393.1 s | 411.4 s | +4.7% | 4016 MB | 4148 MB | +3.3% | ~ |
| `Tape` | 63.8 s | 64.7 s | +1.4% | 1127 MB | 1140 MB | +1.2% | ~ |
| `TapeBVHUnion` | 45.2 s | 46.0 s | +1.7% | 1067 MB | 1081 MB | +1.2% | ~ |
| `Weld` | 225.7 s | 242.9 s | +7.6% | 3967 MB | 4189 MB | +5.6% | ~ |
| **all, in both** | 6195.2 s | 6507.8 s | +5.0% | 6248 MB | 6512 MB | +4.2% | ~ |

Device kernels: 246 in both, 88 changed (28 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7728 → 7728 | 20/20 → 24/20 | **spills** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7856 → 7840 | 76/208 → 84/208 | **spills** |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 3136 → 3120 | 172/232 → 180/232 | **spills** |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 3008 → 2992 | 172/232 → 180/232 | **spills** |
| `Fused` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 4640 → 4592 | 20/20 → 24/20 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17568 → 17648 | 202/244 → 206/244 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 80 → 80 | 17920 → 18016 | 318/520 → 322/524 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 80 → 80 | 12752 → 12928 | 142/148 → 146/148 | **spills** |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 128 → 128 | 17728 → 17824 | 202/244 → 206/244 | **spills** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> cons…` | 40 → 40 | 18160 → 18272 | 682/1048 → 694/1064 | **spills** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const, …` | 40 → 40 | 13024 → 13184 | 270/448 → 270/452 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 21296 → 21360 | 2972/2556 → 3004/2620 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15408 → 15600 | 3376/2368 → 3384/2376 | **spills** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17568 → 17648 | 202/244 → 206/244 | **spills** |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17440 → 17552 | 196/176 → 200/176 | **spills** |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12224 → 12352 | 132/140 → 148/148 | **spills** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17360 → 17648 | 202/244 → 206/244 | **spills** |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 19136 → 19408 | 274/232 → 278/232 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, R…` | 168 → 168 | 2976 → 2960 | 228/268 → 236/268 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)3>, Vec3T<float> const, R…` | 168 → 168 | 3008 → 2992 | 172/232 → 180/232 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, false>, Vec3T<double> const, Reg…` | 168 → 168 | 17552 → 17648 | 202/220 → 206/220 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 20144 → 20272 | 1568/1384 → 1696/1440 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 14128 → 14320 | 1460/1224 → 1476/1236 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<PointQuery<double, Tape<double, BVHUnion<double, …` | 168 → 168 | 7760 → 7760 | 68/168 → 76/168 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<PointQuery<double, Tape<double, BVHUnion<double, …` | 168 → 168 | 7808 → 7792 | 60/176 → 68/176 | **spills** |
| `Tape` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double>, 16ul>, Vec3T<doubl…` | 168 → 168 | 4640 → 4624 | 40/44 → 44/44 | **spills** |
| `Tape` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double>, 1ul>, Vec3T<double…` | 168 → 168 | 4608 → 4624 | 16/20 → 20/20 | **spills** |
| `TapeBVHUnion` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 4608 → 4624 | 16/20 → 20/20 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, Fused::Node<Fused::Comb…` | 168 → 168 | 7776 → 7776 | 28/116 → 20/36 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, TriMeshSDF<double, 4ul,…` | 168 → 168 | 7760 → 7744 | 32/112 → 24/36 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double> >, Vec3T<double> const,…` | 168 → 168 | 7760 → 7760 | 28/96 → 20/36 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, Fused::Node<Fused::Combin…` | 168 → 168 | 4688 → 4688 | 16/96 → 4/20 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, TriMeshSDF<float, 4ul, 4u…` | 168 → 168 | 4688 → 4688 | 16/92 → 4/20 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float> >, Vec3T<float> const, Le…` | 168 → 168 | 4688 → 4672 | 16/92 → 4/20 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, BVHUnion<float, 4ul, Sph…` | 168 → 168 | 4800 → 4816 | 48/172 → 48/172 | ~ |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)1>, Vec3T<double> const,…` | 168 → 168 | 4240 → 4224 | 8/8 → 8/8 | ~ |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)1>, Vec3T<double> const,…` | 168 → 168 | 4240 → 4224 | 8/8 → 8/8 | ~ |
| `Fused` | `void parallelForKernel<128u, 384u, Apply<Distance<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 3104 → 3072 | 4/12 → 4/12 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12288 → 12448 | 130/148 → 130/148 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 128 → 128 | 12480 → 12720 | 130/148 → 130/148 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17664 → 17728 | 206/244 → 190/244 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12384 → 12544 | 130/148 → 130/148 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 20272 → 20336 | 1724/1440 → 1724/1440 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 14256 → 14448 | 1484/1248 → 1440/1200 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16832 → 16912 | 48/36 → 48/36 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 11952 → 12096 | 40/28 → 40/28 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, RegionView<Tape<double, TriMeshS…` | 168 → 168 | 17616 → 17680 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17664 → 17728 | 206/244 → 190/244 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, RegionView<Tape<float, TriMeshSDF…` | 168 → 168 | 12576 → 12720 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12384 → 12544 | 130/148 → 130/148 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 20272 → 20336 | 1724/1440 → 1724/1440 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 14256 → 14448 | 1484/1248 → 1448/1212 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12288 → 12448 | 130/148 → 130/148 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16624 → 16912 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double> >, Vec3T<doubl…` | 168 → 168 | 16544 → 16816 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 11984 → 12096 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float> >, Vec3T<float> …` | 168 → 168 | 11792 → 12016 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17456 → 17728 | 206/244 → 190/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12400 → 12560 | 130/148 → 130/148 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12240 → 12464 | 130/148 → 130/148 | ~ |

28 more changed kernels are in the records.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (20 cases): ClosestPrimitive/csg/closestPrimitive/float/hostdevice, DomainObject/partsOwn/labelAt/float/hostdevice, DomainObject/partsOwn/labels/double/hostdevice, LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice, MeshCSG/smooth-tape/firstHit-random/float/hostdevice, MeshTape/tape/frame/float/hostdevice, MeshTape/mesh/firstCrossing/double/hostdevice, PointCloudHashGrid/uniform/closest-random/double/hostdevice, Ray/mesh/firstHit-handrolled-random/float/hostdevice, Ray/csg-fused/firstHit-morton/float/hostdevice, RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice, RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice, RayCSG/scene-tape/firstHit-marched-random/float/hostdevice, RayParticles/armadillo-shell-fused/step-morton/double/hostdevice, Regions/particles/regionByRegion/float/hostdevice, Render/csg/frame-orthographic/float/hostdevice, SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice, Tape/sphere/signedDistance-x16/double/hostdevice, TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice, Weld/blocks/closestSurface/float/hostdevice

These probes compiled to the same code on both sides and were not run (118 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20)

<!-- END receipt cuda -->
