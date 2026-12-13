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
base: 4903aed2
base-fingerprint: 63a2928be219065f5085d7ee161a574ed03414ee
head: 275e27a6
head-fingerprint: a6cd3dc472d99005301fc5a44ec63470685833ae
cases: 198
rounds: 2
reps: 3
date: 2026-12-13
-->

## Host comparison: yellow

**Accepted:** Accepted due to changed design.

`275e27a6` against `4903aed2` (4903aed2a18873be2897ab7eff941ff063957c00), 2026-12-13.

**VERDICT: no regression, but 4 checksums changed: check those answers (see Flagged above)**

Performance comparison: 0 major, 0 minor, 2 faster, 0 differ, 0 lost, 198 cases

- base: 4903aed2 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 275e27a6 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.2 ms | 19.1 ms | -0.7% | [-2.2%, +0.8%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.7 ms | 41.2 ms | +3.9% | [-0.1%, +7.8%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 72.7 ms | 72.6 ms | -0.1% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.7 ms | 19.6 ms | -0.6% | [-1.5%, +0.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.8 ms | 41.9 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.6 ms | 80.3 ms | -0.3% | [-0.7%, +0.2%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 139 ms | 139 ms | -0.1% | [-0.3%, +0.0%] | -0.0% | ~ | checksum differs (5555403002 -> 5555478261) |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.2 ms | 75.4 ms | -1.1% | [-2.0%, -0.1%] | -0.0% | ~ | surface/leaf 1.84x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ | checksum differs (5555403002 -> 5555478261) |
| `ClosestSurface/union/closestLeaf/float/host` | 76.4 ms | 76.5 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 156 ms | 157 ms | +0.5% | [+0.4%, +0.5%] | -0.0% | ~ | checksum differs (5555474339 -> 5555549598) |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.8 ms | 80.2 ms | -0.7% | [-1.3%, -0.1%] | -0.0% | ~ | surface/leaf 1.96x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 153 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | checksum differs (5555474339 -> 5555549598) |
| `ClosestSurface/union/closestLeaf/double/host` | 80.7 ms | 81.0 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ | surface/leaf 1.89x |
| `ConnectedComponents/shells/build-coarse/float/host` | 147 ms | 147 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 662 ms | 658 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 152 ms | 154 ms | +1.0% | [+0.7%, +1.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 678 ms | 676 ms | -0.3% | [-0.7%, +0.0%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.7 ms | 13.8 ms | +0.6% | [+0.1%, +1.1%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.77 ms | 6.77 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.31 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.9 ms | -0.1% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.12 ms | 7.13 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.31 ms | 1.32 ms | +0.6% | [+0.5%, +0.7%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 39.3 ms | 39.6 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.4 ms | 21.1 ms | -1.2% | [-1.7%, -0.7%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 560 µs | 559 µs | -0.1% | [-2.1%, +1.9%] | +0.0% | ~ | whole/own 70.87x |
| `DomainObject/partsOwn/labelAt/float/host` | 302 µs | 301 µs | -0.1% | [-0.7%, +0.4%] | +0.0% | ~ | whole/own 70.07x |
| `DomainObject/partsWhole/labels/double/host` | 39.2 ms | 39.3 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 22.6 ms | 22.5 ms | -0.3% | [-1.4%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 579 µs | 576 µs | -0.5% | [-2.4%, +1.3%] | +0.0% | ~ | whole/own 68.16x |
| `DomainObject/partsOwn/labelAt/double/host` | 314 µs | 316 µs | +0.8% | [+0.1%, +1.5%] | +0.0% | ~ | whole/own 71.22x |
| `Fused/csg/signedDistance/float/host` | 4.48 ms | 4.49 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | tape/fused 2.88x |
| `Fused/smooth/signedDistance/float/host` | 12.2 ms | 12.2 ms | -0.7% | [-1.5%, +0.1%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/float/host` | 976 µs | 962 µs | -1.4% | [-3.5%, +0.8%] | - | ~ | tape/fused 16.90x |
| `Fused/drilled-mesh/signedDistance/float/host` | 45.9 ms | 46.0 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ | tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.1 ms | 46.1 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.51 ms | 4.61 ms | +2.3% | [+0.2%, +4.4%] | - | ~ | tape/fused 2.87x |
| `Fused/smooth/signedDistance/double/host` | 12.7 ms | 12.7 ms | -0.1% | [-0.9%, +0.6%] | - | ~ | tape/fused 2.09x |
| `Fused/chain16/signedDistance/double/host` | 3.88 ms | 3.88 ms | +0.2% | [-0.9%, +1.3%] | - | ~ | tape/fused 4.19x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.5 ms | 52.1 ms | -0.9% | [-1.4%, -0.4%] | +0.0% | ~ | tape/fused 1.02x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.0 ms | 52.9 ms | +1.8% | [+1.5%, +2.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.2 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.6 ms | 15.8 ms | +1.4% | [+0.1%, +2.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 318 ms | 318 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 234 ms | +1.2% | [+0.0%, +2.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.2 ms | 90.3 ms | +0.0% | [+0.0%, +0.1%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.3 ms | 81.1 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ | tape/fused 2.89x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.7 ms | 28.8 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.2 ms | 17.4 ms | +1.5% | [-1.0%, +4.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 356 ms | 354 ms | -0.4% | [-0.9%, +0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 245 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 97.9 ms | 97.0 ms | -0.9% | [-1.4%, -0.5%] | +0.0% | ~ | tape/fused 3.65x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.7 ms | 86.7 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshTape/mesh/firstHit/float/host` | 48.2 ms | 48.4 ms | +0.3% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.4 ms | 48.5 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.7 ms | 19.5 ms | -1.0% | [-1.8%, -0.1%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.7 ms | 80.4 ms | -0.3% | [-0.5%, +0.0%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 49.8 ms | 49.7 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 25.2 ms | 25.6 ms | +1.6% | [-0.9%, +4.0%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/float/host` | 83.6 ms | 84.2 ms | +0.8% | [-0.4%, +2.0%] | +0.0% | ~ | mesh/view 0.57x |
| `MeshTape/view/frame/float/host` | 26.2 ms | 26.2 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | mesh/view 0.74x |
| `MeshTape/mesh/firstHit/double/host` | 52.6 ms | 53.0 ms | +0.7% | [+0.2%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.2 ms | 53.0 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.6 ms | 20.3 ms | -1.4% | [-2.8%, +0.0%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 86.4 ms | 86.6 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 54.9 ms | 54.8 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/double/host` | 26.8 ms | 26.8 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 90.1 ms | 90.3 ms | +0.2% | [-0.5%, +1.0%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.5 ms | 29.3 ms | -0.7% | [-1.8%, +0.5%] | +0.0% | ~ | mesh/view 0.69x |
| `Ray/mesh/firstHit/float/host` | 48.5 ms | 48.4 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.9 ms | 45.8 ms | -0.4% | [-1.4%, +0.7%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.3 ms | 40.3 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 77.7 ms | 77.8 ms | +0.1% | [-0.6%, +0.7%] | +0.0% | ~ | triangles/polygons 0.62x |
| `Ray/mesh-polygons/intersects/float/host` | 79.0 ms | 65.1 ms | -17.6% | [-29.8%, -0.2%] | +0.0% | faster |  |
| `Ray/csg-fused/firstHit/float/host` | 5.25 ms | 5.26 ms | +0.2% | [-0.4%, +0.7%] | - | ~ | tape/fused 1.46x |
| `Ray/csg-tape/firstHit/float/host` | 7.80 ms | 7.69 ms | -1.5% | [-5.4%, +2.6%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 52.9 ms | 52.8 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ | hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.4 ms | 51.2 ms | -0.4% | [-1.4%, +0.5%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 44.8 ms | 44.8 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 88.2 ms | 87.5 ms | -0.8% | [-1.4%, -0.2%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/double/host` | 73.4 ms | 72.7 ms | -0.9% | [-2.6%, +0.8%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.52 ms | 5.45 ms | -1.2% | [-2.2%, -0.2%] | - | ~ | tape/fused 1.46x |
| `Ray/csg-tape/firstHit/double/host` | 7.93 ms | 7.98 ms | +0.6% | [-0.1%, +1.3%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.1 ms | 17.1 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | marched/traced 6.96x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 119 ms | 119 ms | -0.1% | [-0.1%, -0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 21.7 ms | 22.0 ms | +1.2% | [+0.8%, +1.5%] | +0.0% | ~ | marched/traced 6.56x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 144 ms | 144 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.1 ms | 35.3 ms | +0.4% | [-0.0%, +0.9%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.1 ms | 19.0 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | marched/traced 6.56x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 125 ms | +0.3% | [-0.6%, +1.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.6 ms | 23.6 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | marched/traced 6.37x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 151 ms | 150 ms | -0.4% | [-1.3%, +0.5%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 37.9 ms | 37.6 ms | -0.9% | [-1.2%, -0.6%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.4 ms | 48.6 ms | +0.4% | [-0.4%, +1.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.3 ms | 48.2 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.74 ms | 7.44 ms | -3.9% | [-6.4%, -1.3%] | +0.0% | faster |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.16 ms | 6.15 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | hit/crossing 1.21x (was 1.26x) |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 177 ms | 177 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 156 ms | 158 ms | +0.9% | [+0.8%, +0.9%] | +0.0% | ~ | hit/crossing 1.12x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.8 ms | 68.6 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.4 ms | 56.5 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayCrossing/mesh/firstHit/double/host` | 52.8 ms | 53.0 ms | +0.4% | [+0.3%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 52.5 ms | 52.7 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.88 ms | 7.88 ms | -0.1% | [-0.7%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.33 ms | 6.28 ms | -0.9% | [-1.9%, +0.2%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 200 ms | 199 ms | -0.5% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 178 ms | 178 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ | hit/crossing 1.12x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 77.7 ms | 77.4 ms | -0.4% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.4 ms | 64.5 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.1 ms | 11.1 ms | -0.0% | [-0.9%, +0.8%] | +0.0% | ~ | marched/traced 4.66x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.5 ms | 51.6 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 7.96 ms | 7.98 ms | +0.4% | [+0.1%, +1.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 2.00 ms | 1.99 ms | -0.5% | [-1.2%, +0.2%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.78 ms | 6.74 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.6 ms | 11.8 ms | +1.6% | [-0.1%, +3.3%] | +0.0% | ~ | marched/traced 5.11x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.5 ms | 60.5 ms | -0.0% | [-1.4%, +1.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.60 ms | 8.62 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.06 ms | 2.05 ms | -0.6% | [-1.5%, +0.3%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.05 ms | 7.06 ms | +0.1% | [-0.5%, +0.8%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 239 ms | 239 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | marched/traced 1.37x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 328 ms | 328 ms | -0.1% | [-1.0%, +0.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 237 ms | 237 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 249 ms | 252 ms | +0.9% | [-0.1%, +2.0%] | +0.0% | ~ | marched/traced 1.46x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 365 ms | 367 ms | +0.3% | [+0.0%, +0.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 249 ms | 248 ms | -0.2% | [-1.2%, +0.8%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.34 ms | 7.33 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.8 ms | 11.8 ms | -0.3% | [-0.7%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 265 ms | 329 ms | +23.9% | [-0.1%, +47.8%] | +0.0% | ~ | one-pass/each 0.04x (was 0.04x) |
| `Regions/particles/domainLabels/float/host` | 12.5 ms | 12.5 ms | -0.3% | [-1.1%, +0.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.3 ms | 30.4 ms | +0.3% | [-0.2%, +0.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.1 ms | 22.1 ms | -0.0% | [-1.0%, +1.0%] | +0.0% | ~ | regions/hit 1.37x |
| `Regions/particles/region/double/host` | 7.64 ms | 7.63 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.3 ms | 12.2 ms | -0.8% | [-1.8%, +0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 282 ms | 282 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 13.1 ms | +0.9% | [-0.1%, +1.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.5 ms | 32.4 ms | -0.6% | [-0.7%, -0.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 23.4 ms | 23.6 ms | +0.7% | [+0.5%, +1.0%] | +0.0% | ~ | regions/hit 1.37x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.2 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.4 ms | 13.2 ms | -1.7% | [-3.2%, -0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.7 ms | 19.7 ms | +0.1% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.0 ms | -1.0% | [-2.0%, +0.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.1 ms | 13.9 ms | -1.9% | [-4.1%, +0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.5 ms | 20.5 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 70.7 ms | 70.7 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 72.9 ms | 72.9 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 74.7 ms | 74.4 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 294 ms | 295 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 295 ms | 294 ms | -0.1% | [-0.2%, -0.0%] | -0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 86.5 ms | 85.4 ms | -1.3% | [-2.4%, -0.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 341 ms | 342 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 344 ms | 344 ms | -0.1% | [-0.4%, +0.2%] | -0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.5 ms | 89.4 ms | -0.1% | [-0.1%, +0.0%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.8 ms | 73.0 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.4 ms | 61.4 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.3 ms | 34.1 ms | -0.7% | [-0.9%, -0.6%] | +0.0% | ~ | surface/hit 1.80x |
| `SurfaceParts/boxes/closestSurface/double/host` | 143 ms | 143 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.6 ms | 90.5 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.4 ms | 81.7 ms | +1.7% | [+0.3%, +3.0%] | +0.0% | ~ | surface/leaf 1.75x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 68.3 ms | 68.1 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 39.1 ms | 38.6 ms | -1.1% | [-1.7%, -0.5%] | +0.0% | ~ | surface/hit 1.76x |
| `Tape/csg/signedDistance/float/host` | 12.9 ms | 12.9 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.56 ms | 4.49 ms | -1.6% | [-3.9%, +0.8%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.9 ms | 24.9 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.9 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.74 ms | 1.74 ms | +0.3% | [-0.9%, +1.5%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 133 µs | 129 µs | -3.3% | [-8.4%, +1.9%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.9 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.66 ms | 5.66 ms | +0.0% | [-0.0%, +0.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.1 ms | 16.3 ms | +1.0% | [+0.2%, +1.8%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.69 ms | 4.63 ms | -1.3% | [-3.0%, +0.4%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.2 ms | +1.3% | [+0.6%, +1.9%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.61 ms | 4.58 ms | -0.7% | [-1.6%, +0.3%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.5 ms | 26.5 ms | +0.1% | [-0.9%, +1.1%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.9 ms | 41.6 ms | -0.8% | [-1.6%, -0.1%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.76 ms | 1.77 ms | +0.8% | [-0.3%, +1.9%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 256 µs | 283 µs | +10.4% | [-0.3%, +15.1%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.8 ms | 29.7 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.74 ms | 7.75 ms | +0.2% | [-0.3%, +0.7%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.3 ms | 16.3 ms | +0.2% | [-1.2%, +1.7%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.82 ms | 7.72 ms | -1.2% | [-1.6%, -0.8%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.8 ms | 41.8 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 218 ms | 217 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.5 ms | 42.5 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 214 ms | 214 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.76 ms | 7.76 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.4 ms | 12.4 ms | +0.4% | [-0.4%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 408 µs | 408 µs | +0.0% | [-1.1%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 919 µs | 913 µs | -0.6% | [-1.8%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.77 ms | 3.78 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.26 ms | 8.26 ms | +0.1% | [+0.0%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.2 ms | 13.2 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 429 µs | 420 µs | -2.2% | [-3.4%, -0.9%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 948 µs | 947 µs | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.08 ms | 4.09 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 894.5 s → 905.0 s (+1.2%), the largest peak 1635 MB → 1675 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.7 s | 9.7 s | +0.1% | 635 MB | 640 MB | +0.7% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.4% | 531 MB | 532 MB | +0.2% | ~ |
| `BVHUnion` | 19.2 s | 19.3 s | +1.0% | 973 MB | 974 MB | +0.1% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | +0.1% | 587 MB | 593 MB | +1.0% | ~ |
| `ClosestPrimitive` | 31.6 s | 32.1 s | +1.3% | 1318 MB | 1319 MB | +0.1% | ~ |
| `ClosestSurface` | 29.6 s | 30.2 s | +2.0% | 1323 MB | 1325 MB | +0.1% | ~ |
| `ConnectedComponents` | 16.6 s | 17.0 s | +2.0% | 914 MB | 915 MB | +0.1% | ~ |
| `Domain` | 19.4 s | 19.8 s | +2.0% | 1041 MB | 1041 MB | +0.0% | ~ |
| `DomainObject` | 17.2 s | 17.7 s | +2.6% | 944 MB | 945 MB | +0.1% | ~ |
| `EBGrid` | 14.4 s | 14.8 s | +2.9% | 829 MB | 830 MB | +0.1% | ~ |
| `Fused` | 25.8 s | 26.4 s | +2.6% | 1292 MB | 1293 MB | +0.1% | ~ |
| `LaunchTuning` | 40.8 s | 41.9 s | +2.7% | 1330 MB | 1329 MB | -0.0% | ~ |
| `Mesh` | 15.6 s | 15.9 s | +1.4% | 833 MB | 833 MB | -0.0% | ~ |
| `MeshCSG` | 42.7 s | 43.7 s | +2.3% | 1352 MB | 1352 MB | +0.0% | ~ |
| `MeshClosestPoint` | 14.2 s | 14.7 s | +3.3% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.0 s | 7.2 s | +3.4% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshReconcile` | 7.0 s | 7.0 s | +1.2% | 588 MB | 588 MB | +0.1% | ~ |
| `MeshTape` | 45.9 s | 45.6 s | -0.5% | 1382 MB | 1384 MB | +0.1% | ~ |
| `PointCloud` | 7.4 s | 7.4 s | -0.8% | 586 MB | 586 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 3.9 s | -1.1% | 496 MB | 497 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.3 s | 3.4 s | +3.0% | 470 MB | 471 MB | +0.2% | ~ |
| `Profiles` | 4.8 s | 4.9 s | +1.4% | 523 MB | 524 MB | +0.1% | ~ |
| `QueryOrder` | 11.6 s | 11.6 s | -0.3% | 755 MB | 756 MB | +0.1% | ~ |
| `Ray` | 39.4 s | 40.4 s | +2.4% | 1338 MB | 1338 MB | +0.0% | ~ |
| `RayCSG` | 35.9 s | 36.2 s | +0.7% | 1267 MB | 1264 MB | -0.3% | ~ |
| `RayCrossing` | 49.6 s | 50.1 s | +1.1% | 1525 MB | 1526 MB | +0.1% | ~ |
| `RayParticles` | 53.1 s | 54.4 s | +2.5% | 1541 MB | 1542 MB | +0.0% | ~ |
| `RayShell` | 42.4 s | 42.1 s | -0.7% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 33.1 s | 32.9 s | -0.7% | 1298 MB | 1298 MB | -0.1% | ~ |
| `Render` | 39.8 s | 40.7 s | +2.1% | 1321 MB | 1321 MB | -0.0% | ~ |
| `RenderSection` | 32.9 s | 32.7 s | -0.5% | 1270 MB | 1271 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.8 s | 8.7 s | -1.4% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.8 s | 9.0 s | +2.1% | 587 MB | 587 MB | +0.1% | ~ |
| `SphereCloudBVH` | 5.0 s | 4.8 s | -3.0% | 550 MB | 550 MB | +0.0% | ~ |
| `SphereCloudRays` | 31.2 s | 31.3 s | +0.2% | 1296 MB | 1298 MB | +0.1% | ~ |
| `SphereContacts` | 4.4 s | 4.4 s | -0.9% | 515 MB | 516 MB | +0.1% | ~ |
| `SurfaceParts` | 45.3 s | 45.6 s | +0.7% | 1635 MB | 1675 MB | +2.5% | ~ |
| `Tape` | 18.3 s | 18.6 s | +1.6% | 1006 MB | 1007 MB | +0.1% | ~ |
| `TapeBVHUnion` | 16.5 s | 16.7 s | +1.2% | 886 MB | 887 MB | +0.1% | ~ |
| `Weld` | 29.9 s | 30.0 s | +0.5% | 1280 MB | 1280 MB | +0.0% | ~ |
| **all, in both** | 894.5 s | 905.0 s | +1.2% | 1635 MB | 1675 MB | +2.5% | ~ |


Flagged after 2 rounds, and judged on 10 (3 cases): ClosestPrimitive/drilled-mesh/closestPrimitive/float/host, RayParticles/armadillo-shell-fused/step/float/host, Tape/sphere-handwritten/signedDistance/double/host

These probes compiled to the same code on both sides and were not run (178 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/ClosestSurface/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: 4903aed2
base-fingerprint: 63a2928be219065f5085d7ee161a574ed03414ee
head: 275e27a6
head-fingerprint: a6cd3dc472d99005301fc5a44ec63470685833ae
cases: 286
rounds: 2
reps: 3
date: 2026-12-13
-->

## Device comparison (CUDA): yellow

**Accepted:** Accepted due to changed design.

`275e27a6` against `4903aed2` (4903aed2a18873be2897ab7eff941ff063957c00), 2026-12-13.

**VERDICT: no regression, but 4 checksums changed: check those answers (see Flagged above)**

Performance comparison: 0 major, 0 minor, 2 faster, 0 differ, 0 lost, 286 cases

- base: 4903aed2 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 275e27a6 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 351 µs | 350 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 10.5x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.44 ms | 1.44 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 5.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.3 ms | 59.4 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 3.3x faster than the host (was 3.7x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.43 ms | 5.43 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 523 ms | 523 ms | +0.1% | [-0.8%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 20.4 ms | 20.0 ms | -2.4% | [-2.5%, -2.3%] | - | ~ | device 4.1x faster than the host; checksum differs (2.916520777e+10 -> 2.916560323e+10) |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.34 ms | 8.37 ms | +0.4% | [+0.3%, +0.4%] | - | ~ | device 5.2x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.7 ms | +0.3% | [+0.2%, +0.3%] | - | ~ | device 7.9x faster than the host; checksum differs (2.916520777e+10 -> 2.916560323e+10) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.22 ms | 6.22 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 146 ms | 145 ms | -0.4% | [-1.2%, +0.3%] | - | ~ | device 0.5x faster than the host; checksum differs (2.916534383e+10 -> 2.91657393e+10) |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 59.9 ms | 60.0 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.42x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.9 ms | 72.0 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 1.7x faster than the host; checksum differs (2.916534383e+10 -> 2.91657393e+10) |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.01 ms | 4.01 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 3.5x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.77 ms | 2.78 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 2.6x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 115 µs | 112 µs | -2.4% | [-4.6%, -0.0%] | - | ~ | device 13.2x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.35 ms | 7.39 ms | +0.5% | [-1.5%, +2.6%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.67 ms | 3.69 ms | +0.5% | [+0.2%, +0.8%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 114 µs | 114 µs | +0.4% | [-3.1%, +3.9%] | - | ~ | device 13.0x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 3.6x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.93 ms | 8.94 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 264 µs | 264 µs | -0.1% | [-0.6%, +0.3%] | - | ~ | device 2.5x faster than the host; whole/own 46.56x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 153 µs | 154 µs | +0.6% | [-0.1%, +1.3%] | - | ~ | device 2.3x faster than the host; whole/own 57.96x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 20.4 ms | 20.4 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 12.1 ms | 12.1 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 2.0x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 416 µs | 417 µs | +0.3% | [-2.0%, +4.6%] | - | ~ | device 1.7x faster than the host; whole/own 49.02x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 241 µs | 240 µs | -0.5% | [-0.8%, -0.2%] | - | ~ | device 1.5x faster than the host (was 1.6x); whole/own 50.55x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.0% | [-0.4%, +0.4%] | - | ~ | device 24.3x faster than the host (was 23.5x); tape/fused 4.76x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.9 µs | 50.0 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 43.4x faster than the host; tape/fused 7.69x |
| `Fused/chain16/signedDistance/float/hostdevice` | 48.1 µs | 48.1 µs | -0.0% | [-1.1%, +1.1%] | - | ~ | device 9.3x faster than the host; tape/fused 10.61x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.3 ms | 17.3 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 6.8x faster than the host; tape/fused 1.81x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.3 ms | 31.3 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 3.8x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 277 ms | 276 ms | -0.4% | [-1.0%, +0.2%] | - | ~ | device 0.4x faster than the host; tape/fused 1.02x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 284 ms | 280 ms | -1.2% | [-2.9%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.29 ms | 8.19 ms | -1.2% | [-2.1%, -0.4%] | +0.0% | ~ | device 10.8x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.27 ms | 8.26 ms | -0.1% | [-0.9%, +0.8%] | +0.0% | ~ | device 10.7x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.11 ms | 8.19 ms | +0.9% | [-0.1%, +1.9%] | +0.0% | ~ | device 10.9x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.18 ms | 8.17 ms | -0.1% | [-1.2%, +1.0%] | +0.0% | ~ | device 10.9x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 696 µs | 695 µs | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | device 3.7x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.79 ms | 1.79 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.04 ms | 1.04 ms | +0.3% | [-0.2%, +0.7%] | +0.0% | ~ | device 2.5x faster than the host; default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 810 µs | 815 µs | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ | device 3.1x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 734 µs | 737 µs | +0.3% | [-0.2%, +0.9%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 810 µs | 813 µs | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.91x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 732 µs | 738 µs | +0.8% | [+0.4%, +1.2%] | +0.0% | ~ | device 12.0x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 724 µs | 731 µs | +1.0% | [+0.5%, +1.6%] | +0.0% | ~ | device 12.0x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 161 ms | 160 ms | -0.6% | [-3.0%, +1.8%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 162 ms | 160 ms | -1.1% | [-2.5%, +0.4%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 161 ms | 156 ms | -2.6% | [-3.2%, -2.0%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 161 ms | 164 ms | +1.7% | [+0.4%, +3.0%] | +0.0% | ~ | device 0.5x faster than the host; default/this 0.98x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.40 ms | 1.40 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.79 ms | 2.79 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.95 ms | 1.96 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.72x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.56 ms | 1.57 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.26 ms | 7.23 ms | -0.4% | [-0.8%, -0.1%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.27 ms | 7.26 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.22 ms | 7.25 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.26 ms | 7.30 ms | +0.5% | [+0.1%, +1.0%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.05 ms | +0.4% | [-0.6%, +1.3%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.43 ms | 3.44 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.29 ms | 6.30 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 4.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.7 ms | 63.9 ms | +0.3% | [-1.2%, +1.8%] | - | ~ | device 3.2x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.8 ms | 94.1 ms | -0.7% | [-1.4%, -0.1%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 240 ms | 243 ms | +1.2% | [-1.2%, +3.6%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.8 ms | 24.8 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 2.0x faster than the host; tape/fused 2.58x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.8 ms | 26.8 ms | +0.1% | [-0.5%, +0.6%] | - | ~ | device 2.2x faster than the host; tape/fused 3.51x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.8 ms | 64.9 ms | -1.4% | [-3.7%, +1.1%] | - | ~ | device 3.9x faster than the host (was 4.2x); tape/fused 3.74x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.0 ms | 21.1 ms | +0.1% | [-3.4%, +3.8%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.1 ms | 39.2 ms | +0.2% | [-1.6%, +1.9%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.9 ms | 42.5 ms | +1.5% | [-1.5%, +4.5%] | - | ~ | device 0.7x faster than the host (was 0.8x) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 546 ms | 527 ms | -3.5% | [-7.6%, +0.7%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 856 ms | 845 ms | -1.3% | [-2.5%, -0.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.98 s | 1.99 s | +0.4% | [-2.0%, +2.9%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 198 ms | 192 ms | -3.1% | [-5.6%, -0.6%] | - | faster | device 0.3x faster than the host (was 0.2x); tape/fused 2.74x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 302 ms | 302 ms | +0.2% | [-2.6%, +3.1%] | - | ~ | device 0.2x faster than the host; tape/fused 2.79x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 601 ms | 571 ms | -5.0% | [-11.6%, +2.6%] | - | ~ | device 0.5x faster than the host (was 0.4x); tape/fused 3.48x (was 3.29x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.32 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.31 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 15.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.14 ms | +0.7% | [+0.3%, +1.1%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.54 ms | 3.54 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.54 ms | 4.54 ms | -0.1% | [-1.1%, +0.9%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.79 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.80 ms | 5.80 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.5 ms | 30.2 ms | -1.0% | [-1.6%, -0.4%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.3 ms | 30.3 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.8 ms | 26.0 ms | +0.5% | [-0.3%, +1.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.3 ms | 43.4 ms | +0.4% | [+0.2%, +0.7%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.69x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.5 ms | 30.5 ms | -0.2% | [-0.9%, +0.6%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 33.0 ms | 33.0 ms | -0.2% | [-1.3%, +1.0%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.3 ms | 43.4 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 35.9 ms | 36.1 ms | +0.6% | [-0.1%, +1.3%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 707 µs | 704 µs | -0.4% | [-1.5%, +0.6%] | - | ~ | device 17.3x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.32 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 15.1x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 653 µs | 659 µs | +0.8% | [+0.1%, +1.5%] | - | ~ | device 17.2x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.23 ms | 1.23 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 15.2x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 621 µs | 624 µs | +0.4% | [-0.2%, +1.0%] | - | ~ | device 15.8x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.15 ms | 1.16 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 14.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.20 ms | 1.20 ms | +0.6% | [-0.1%, +1.3%] | - | ~ | device 11.7x faster than the host; triangles/polygons 0.58x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.50 ms | 2.49 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 11.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.19 ms | 2.18 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 600 µs | 616 µs | +2.8% | [-0.4%, +5.9%] | - | ~ | device 2.4x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 701 µs | 702 µs | +0.1% | [-8.8%, +9.9%] | - | ~ | device 2.6x faster than the host; tape/fused 1.24x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 694 µs | 694 µs | -0.1% | [-0.7%, +0.5%] | - | ~ | device 3.6x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 866 µs | 869 µs | +0.3% | [-0.5%, +1.2%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.8 ms | 18.8 ms | -0.1% | [-1.0%, +0.8%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.2 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 0.7x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.0 ms | 18.1 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.1 ms | 29.2 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.8 ms | 15.9 ms | +0.5% | [-0.2%, +1.2%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 26.0 ms | 25.9 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.3 ms | 17.1 ms | -1.3% | [-1.8%, -0.9%] | - | ~ | device 0.9x faster than the host; triangles/polygons 1.10x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.4 ms | 25.5 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.19x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 14.9 ms | 15.0 ms | +0.5% | [+0.1%, +1.0%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 23.0 ms | 23.0 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 1.3x faster than the host; tape/fused 1.12x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.38 ms | 2.38 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 0.8x faster than the host; tape/fused 1.05x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.40 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.9x faster than the host; marched/traced 3.55x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 3.00 ms | 3.00 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 2.6x faster than the host; marched/traced 4.62x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.01 ms | 9.01 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.30 ms | 2.29 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 3.8x faster than the host; marched/traced 12.60x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 5.84 ms | 5.86 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 2.7x faster than the host; marched/traced 9.24x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 28.8 ms | 28.9 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 54.0 ms | 54.1 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 2.1x faster than the host (was 2.2x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.50 ms | 5.49 ms | -0.2% | [-0.6%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.21 ms | 9.24 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.19 ms | 6.17 ms | -0.2% | [-1.0%, +0.6%] | - | ~ | device 1.1x faster than the host; marched/traced 25.98x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 0.7x faster than the host; marched/traced 24.29x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 160 ms | 160 ms | +0.3% | [-1.4%, +2.9%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 258 ms | 258 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.88 ms | 4.88 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.8x faster than the host; marched/traced 22.93x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.4 ms | 12.3 ms | -0.5% | [-0.7%, -0.3%] | - | ~ | device 1.3x faster than the host; marched/traced 17.49x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 112 ms | 112 ms | -0.4% | [-1.6%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 215 ms | 215 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 19.4 ms | +0.7% | [-0.3%, +1.7%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 26.8 ms | 26.7 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 1.0x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 706 µs | 700 µs | -0.8% | [-1.3%, -0.2%] | - | ~ | device 17.4x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.33 ms | +1.1% | [+1.0%, +1.2%] | - | ~ | device 15.1x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 700 µs | 696 µs | -0.6% | [-1.9%, +0.7%] | - | ~ | device 17.4x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.32 ms | 1.32 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 15.2x faster than the host; hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 700 µs | 701 µs | +0.2% | [-0.2%, +0.7%] | - | ~ | device 3.6x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 875 µs | 874 µs | -0.1% | [-0.8%, +0.6%] | - | ~ | device 3.4x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 622 µs | 624 µs | +0.3% | [+0.0%, +0.5%] | - | ~ | device 3.2x faster than the host; hit/crossing 1.12x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 645 µs | 641 µs | -0.6% | [-1.2%, +0.1%] | - | ~ | device 3.6x faster than the host; hit/crossing 1.36x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.79 ms | 4.80 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 10.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.3 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.20 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.0x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.11 ms | 9.12 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 6.8x faster than the host; hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.1 ms | 58.7 ms | +1.0% | [-0.5%, +2.5%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.7 ms | 83.5 ms | +1.0% | [+0.9%, +1.2%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 49.2 ms | 48.9 ms | -0.6% | [-1.4%, +0.3%] | - | ~ | device 2.9x faster than the host; hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 63.4 ms | 63.7 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 2.5x faster than the host (was 2.6x); hit/crossing 1.31x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.8 ms | 18.8 ms | -0.0% | [-0.8%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.3 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.6 ms | -0.6% | [-1.7%, +0.5%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.2 ms | 30.3 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.39 ms | -0.4% | [-0.8%, -0.1%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.5% | [-1.2%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.11 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.16 ms | 1.15 ms | -0.1% | [-0.8%, +0.5%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.16x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.8 ms | 68.8 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 130 ms | 130 ms | -0.6% | [-1.1%, -0.1%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.2 ms | 62.1 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 117 ms | 119 ms | +1.9% | [+1.2%, +2.6%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.09x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 482 ms | 472 ms | -2.1% | [-6.2%, +2.1%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 697 ms | 709 ms | +1.7% | [-0.3%, +3.7%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 377 ms | 403 ms | +6.8% | [-0.8%, +15.3%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.17x (was 1.28x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 534 ms | 529 ms | -1.0% | [-2.7%, +0.7%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.34x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.64 ms | 3.64 ms | +0.1% | [-2.4%, +2.6%] | - | ~ | device 1.2x faster than the host; marched/traced 3.29x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.74 ms | 4.82 ms | +1.7% | [+1.1%, +2.3%] | - | ~ | device 0.9x faster than the host; marched/traced 5.51x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.0 ms | -0.9% | [-1.6%, -0.2%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.6 ms | 26.6 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.25 ms | 1.27 ms | +1.4% | [-0.6%, +3.5%] | - | ~ | device 2.4x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.85 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 95.5 µs | 96.1 µs | +0.6% | [-0.9%, +2.1%] | - | ~ | device 15.3x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 155 µs | 154 µs | -0.7% | [-2.8%, +1.4%] | - | ~ | device 10.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 822 µs | 824 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 958 µs | 960 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.0 ms | 35.2 ms | +0.4% | [-1.9%, +2.8%] | - | ~ | device 0.1x faster than the host; marched/traced 3.48x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.9 ms | 36.6 ms | -0.7% | [-1.8%, +0.4%] | - | ~ | device 0.1x faster than the host; marched/traced 6.35x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 122 ms | 123 ms | +0.7% | [-0.5%, +1.9%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 231 ms | 232 ms | +0.4% | [-0.7%, +1.5%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.4 ms | 16.5 ms | +0.4% | [-3.1%, +3.9%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.7 ms | 22.0 ms | +1.7% | [+0.3%, +3.0%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.12 ms | 1.16 ms | +3.5% | [-0.5%, +7.6%] | - | ~ | device 1.2x faster than the host (was 1.3x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.52 ms | 2.52 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.00 ms | 5.98 ms | -0.3% | [-0.7%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.70 ms | 6.76 ms | +0.8% | [+0.4%, +1.3%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.3 ms | 23.3 ms | -0.3% | [-1.7%, +1.2%] | - | ~ | device 2.1x faster than the host; marched/traced 2.70x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.4 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 1.9x faster than the host; marched/traced 3.72x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.7 ms | 62.9 ms | +0.3% | [-0.6%, +1.1%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 104 ms | 106 ms | +1.2% | [-0.6%, +3.0%] | - | ~ | device 2.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.9 ms | 13.9 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.5 ms | 17.4 ms | -0.5% | [-1.6%, +0.7%] | - | ~ | device 3.1x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 312 ms | 311 ms | -0.3% | [-2.8%, +2.2%] | - | ~ | device 0.2x faster than the host; marched/traced 1.80x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 357 ms | 359 ms | +0.4% | [-0.6%, +1.5%] | - | ~ | device 0.2x faster than the host; marched/traced 2.75x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 557 ms | 561 ms | +0.6% | [-0.2%, +1.5%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 975 ms | 986 ms | +1.1% | [+0.2%, +2.1%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 191 ms | 188 ms | -1.2% | [-2.5%, +0.0%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 238 ms | 240 ms | +1.0% | [+0.4%, +1.6%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.79 ms | 2.77 ms | -0.5% | [-0.5%, -0.4%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.62 ms | 3.62 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 3.6x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 88.0 ms | 88.7 ms | +0.8% | [-0.2%, +1.7%] | - | ~ | device 3.3x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.66 ms | 3.65 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | device 3.7x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.36 ms | 7.37 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 3.4x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.71 ms | 5.72 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 3.1x faster than the host; regions/hit 1.29x |
| `Regions/particles/region/double/hostdevice` | 3.51 ms | 3.52 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.94 ms | 5.95 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 141 ms | 140 ms | -0.7% | [-1.1%, -0.3%] | - | ~ | device 2.1x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.93 ms | 5.98 ms | +0.8% | [+0.5%, +1.1%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.9 ms | 15.8 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 13.0 ms | 13.0 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 1.3x faster than the host; regions/hit 1.22x |
| `Render/csg/frame/float/hostdevice` | 2.56 ms | 2.56 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.55 ms | 2.55 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.15 ms | 2.15 ms | +0.1% | [-0.9%, +1.1%] | - | ~ | device 7.9x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.70 ms | 5.69 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.70 ms | 5.70 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.9 ms | 26.0 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.4 ms | 16.4 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 2.9x faster than the host (was 2.4x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.0 ms | 35.0 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | device 1.1x faster than the host (was 1.3x) |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.00 ms | 3.01 ms | +0.5% | [-0.4%, +1.3%] | +0.0% | ~ | device 7.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.72 ms | 4.72 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | -0.2% | [-0.2%, -0.1%] | +0.0% | ~ | device 5.1x faster than the host; tape/fused 1.38x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.2 ms | 24.2 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.1 ms | 23.1 ms | -0.1% | [-0.3%, +0.1%] | -0.0% | ~ | device 3.7x faster than the host (was 4.1x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.6 ms | 30.6 ms | +0.0% | [-0.1%, +0.2%] | -0.0% | ~ | device 3.3x faster than the host (was 3.0x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.2 ms | 44.0 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.6 ms | 45.5 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 122 ms | 123 ms | +0.8% | [-1.3%, +3.0%] | +0.0% | ~ | device 0.7x faster than the host; tape/fused 1.05x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 129 ms | 124 ms | -3.2% | [-4.8%, -1.5%] | +0.0% | faster | device 0.8x faster than the host (was 0.8x); tape/fused 1.07x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 128 ms | 129 ms | +1.0% | [-2.2%, +4.4%] | -0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 135 ms | 133 ms | -2.1% | [-3.4%, -0.7%] | -0.0% | ~ | device 0.7x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.30 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 11.4x faster than the host (was 12.7x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.91 ms | 5.91 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 9.9x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.2 ms | 96.6 ms | +0.3% | [-1.8%, +2.5%] | - | ~ | device 3.5x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 62.9 ms | 62.8 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 3.2x faster than the host; surface/leaf 1.54x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.9 ms | 29.8 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 5.4x faster than the host (was 6.4x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 10.0 ms | 10.0 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 6.9x faster than the host; surface/hit 2.98x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.0 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 39.0 ms | 38.9 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 788 ms | 788 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 527 ms | 527 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.50x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 316 ms | 316 ms | +0.2% | [-2.6%, +3.0%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 128 ms | 128 ms | -0.2% | [-3.5%, +3.1%] | - | ~ | device 0.6x faster than the host; surface/hit 2.48x |
| `Tape/csg/signedDistance/float/hostdevice` | 228 µs | 229 µs | +0.3% | [+0.0%, +0.6%] | - | ~ | device 10.6x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 48.0 µs | 47.9 µs | -0.2% | [-0.9%, +0.5%] | - | ~ | device 23.3x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 384 µs | 384 µs | +0.1% | [-0.4%, +0.5%] | - | ~ | device 11.9x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.55 ms | 1.55 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 9.2x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 76.5 µs | 75.6 µs | -1.1% | [-1.9%, -0.3%] | - | ~ | device 6.8x faster than the host |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.4 µs | 48.3 µs | +2.0% | [+1.0%, +3.0%] | - | ~ | device 4.8x faster than the host |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 656 µs | 657 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 10.7x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.2% | [-0.6%, +0.1%] | - | ~ | device 11.7x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 510 µs | 510 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.2 µs | 48.2 µs | -0.0% | [-0.4%, +0.4%] | - | ~ | device 26.8x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 859 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.66 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.7x faster than the host (was 2.8x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | -0.2% | [-0.3%, -0.0%] | - | ~ | device 2.2x faster than the host (was 1.9x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.77 ms | 2.78 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.13 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.0x faster than the host (was 0.9x) |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.59 ms | 1.59 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 8.2x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.81 ms | 3.81 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.51 ms | -0.1% | [-0.3%, -0.0%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.7 ms | 17.7 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.43 ms | 3.42 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.46 ms | 4.43 ms | -0.7% | [-0.9%, -0.4%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 202 µs | 200 µs | -0.8% | [-1.1%, -0.4%] | - | ~ | device 2.2x faster than the host (was 1.9x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 806 µs | 807 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 1.1x faster than the host (was 1.1x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.28 ms | 2.28 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.32 ms | 5.32 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.5x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.98 ms | 6.97 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 263 µs | 264 µs | +0.5% | [+0.3%, +0.7%] | - | ~ | device 1.5x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.20 ms | 1.21 ms | +0.4% | [+0.3%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.43 ms | 3.43 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5920.6 s → 5929.1 s (+0.1%), the largest peak 6171 MB → 6171 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.9 s | 13.9 s | -0.3% | 659 MB | 659 MB | +0.0% | ~ |
| `BVHRefit` | 7.6 s | 7.6 s | +0.1% | 566 MB | 566 MB | +0.1% | ~ |
| `BVHUnion` | 26.0 s | 26.3 s | +1.0% | 1082 MB | 1082 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.8 s | -0.1% | 676 MB | 677 MB | +0.0% | ~ |
| `ClosestPrimitive` | 113.0 s | 112.1 s | -0.8% | 1527 MB | 1527 MB | +0.0% | ~ |
| `ClosestSurface` | 145.9 s | 147.7 s | +1.2% | 1415 MB | 1415 MB | +0.0% | ~ |
| `ConnectedComponents` | 23.0 s | 22.9 s | -0.4% | 1084 MB | 1084 MB | +0.1% | ~ |
| `Domain` | 56.5 s | 57.0 s | +0.8% | 1132 MB | 1132 MB | +0.0% | ~ |
| `DomainObject` | 55.0 s | 54.9 s | -0.1% | 1092 MB | 1092 MB | +0.0% | ~ |
| `EBGrid` | 20.9 s | 21.0 s | +0.4% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 54.6 s | 54.9 s | +0.5% | 1312 MB | 1312 MB | +0.0% | ~ |
| `LaunchTuning` | 523.5 s | 524.4 s | +0.2% | 3542 MB | 3542 MB | +0.0% | ~ |
| `Mesh` | 22.4 s | 22.3 s | -0.2% | 864 MB | 864 MB | +0.0% | ~ |
| `MeshCSG` | 411.3 s | 409.5 s | -0.4% | 5374 MB | 5372 MB | -0.0% | ~ |
| `MeshClosestPoint` | 19.7 s | 20.1 s | +1.7% | 816 MB | 816 MB | +0.0% | ~ |
| `MeshIngest` | 11.5 s | 11.5 s | -0.1% | 590 MB | 591 MB | +0.0% | ~ |
| `MeshReconcile` | 11.0 s | 11.1 s | +1.2% | 568 MB | 568 MB | +0.0% | ~ |
| `MeshTape` | 776.8 s | 779.6 s | +0.4% | 6171 MB | 6171 MB | +0.0% | ~ |
| `PointCloud` | 13.3 s | 13.0 s | -2.0% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.9 s | +0.2% | 566 MB | 566 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 6.9 s | 7.0 s | +0.9% | 566 MB | 566 MB | +0.0% | ~ |
| `Profiles` | 11.3 s | 11.5 s | +2.0% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.5 s | 16.6 s | +0.5% | 747 MB | 747 MB | +0.0% | ~ |
| `Ray` | 189.6 s | 188.7 s | -0.4% | 3454 MB | 3454 MB | -0.0% | ~ |
| `RayCSG` | 219.3 s | 218.0 s | -0.6% | 3641 MB | 3641 MB | -0.0% | ~ |
| `RayCrossing` | 454.6 s | 452.6 s | -0.4% | 3721 MB | 3722 MB | +0.0% | ~ |
| `RayParticles` | 519.5 s | 521.7 s | +0.4% | 5252 MB | 5252 MB | +0.0% | ~ |
| `RayShell` | 320.3 s | 321.4 s | +0.4% | 5014 MB | 5014 MB | +0.0% | ~ |
| `Regions` | 362.3 s | 363.9 s | +0.4% | 3852 MB | 3852 MB | -0.0% | ~ |
| `Render` | 267.1 s | 268.4 s | +0.5% | 5347 MB | 5347 MB | +0.0% | ~ |
| `RenderSection` | 285.6 s | 287.4 s | +0.6% | 5701 MB | 5699 MB | -0.0% | ~ |
| `ShapeFamilies` | 25.6 s | 24.7 s | -3.5% | 628 MB | 628 MB | +0.0% | ~ |
| `Shapes` | 24.3 s | 24.4 s | +0.4% | 641 MB | 641 MB | +0.0% | ~ |
| `SphereCloudBVH` | 9.4 s | 9.7 s | +3.1% | 566 MB | 567 MB | +0.0% | ~ |
| `SphereCloudRays` | 176.9 s | 176.6 s | -0.2% | 3695 MB | 3695 MB | -0.0% | ~ |
| `SphereContacts` | 9.0 s | 9.0 s | +0.3% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 373.9 s | 375.9 s | +0.5% | 3985 MB | 3985 MB | +0.0% | ~ |
| `Tape` | 60.9 s | 61.1 s | +0.3% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 43.4 s | 43.5 s | +0.1% | 1065 MB | 1066 MB | +0.1% | ~ |
| `Weld` | 218.7 s | 217.4 s | -0.6% | 3898 MB | 3899 MB | +0.0% | ~ |
| **all, in both** | 5920.6 s | 5929.1 s | +0.1% | 6171 MB | 6171 MB | +0.0% | ~ |

Device kernels: 246 in both, 4 changed (4 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7840 → 7856 | 76/200 → 76/208 | **spills** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, SphereCloudBVH<double,…` | 168 → 168 | 7872 → 7872 | 76/200 → 76/208 | **spills** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, BVHUnion<float, 4ul, Sph…` | 168 → 168 | 4800 → 4800 | 48/164 → 48/172 | **spills** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, SphereCloudBVH<float, 4u…` | 168 → 168 | 4816 → 4816 | 48/164 → 48/172 | **spills** |


Flagged after 2 rounds, and judged on 10 (2 cases): DomainObject/partsOwn/labels/double/hostdevice, RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice

These probes compiled to the same code on both sides and were not run (172 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/ClosestSurface/main.cpp

<!-- END receipt cuda -->
