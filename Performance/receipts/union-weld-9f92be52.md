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
base: b7a5d5ce
base-fingerprint: 9aa9e0cd7cab74945b8d02a3041ebbf10fbadcda
head: 7bbb0402
head-fingerprint: 9f92be52d2d0791dfdd523d9968f13055220d107
cases: 252
rounds: 2
reps: 3
date: 2026-12-17
-->

## Host comparison: yellow

**Accepted:** "I accept it as a side effect of the feature." (the maintainer, on every flagged case of the welded union)

`7bbb0402` against `b7a5d5ce` (b7a5d5ce21f2416d3e9332762d2c88c45158709d), 2026-12-17.

**VERDICT: 4 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 4 minor, 10 faster, 0 differ, 0 lost, 252 cases

- base: b7a5d5ce (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 7bbb0402 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.5 ms | 18.8 ms | -3.5% | [-4.2%, -2.7%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.7 ms | 40.2 ms | +1.3% | [+1.2%, +1.4%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 73.5 ms | 73.2 ms | -0.4% | [-0.7%, +0.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.4 ms | 19.8 ms | +2.3% | [+2.0%, +2.7%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 43.2 ms | 41.6 ms | -3.8% | [-6.6%, -0.8%] | +0.0% | faster |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 81.6 ms | 81.8 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 140 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.5 ms | 77.2 ms | +0.9% | [-0.1%, +2.0%] | +0.0% | ~ | surface/leaf 1.81x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 147 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 77.0 ms | 77.0 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 164 ms | 157 ms | -3.9% | [-7.5%, -0.0%] | +0.0% | faster |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 81.3 ms | 80.5 ms | -1.0% | [-1.1%, -0.9%] | +0.0% | ~ | surface/leaf 1.96x |
| `ClosestSurface/union/closestSurface/double/host` | 154 ms | 154 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.9 ms | 81.1 ms | -1.0% | [-1.7%, -0.3%] | +0.0% | ~ | surface/leaf 1.90x |
| `ConnectedComponents/shells/build-coarse/float/host` | 149 ms | 145 ms | -2.5% | [-3.4%, -1.6%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 666 ms | 650 ms | -2.3% | [-2.4%, -2.2%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 154 ms | 150 ms | -2.3% | [-3.0%, -1.5%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 687 ms | 670 ms | -2.5% | [-2.6%, -2.5%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.8 ms | 13.6 ms | -1.4% | [-1.5%, -1.2%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.79 ms | 6.66 ms | -1.9% | [-2.0%, -1.7%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.32 ms | 1.34 ms | +1.6% | [+0.1%, +3.2%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.4 ms | 14.0 ms | +4.0% | [+3.1%, +4.5%] | +0.0% | minor |  |
| `Domain/particles/labelAt/double/host` | 7.03 ms | 7.19 ms | +2.3% | [+1.6%, +3.0%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.31 ms | 1.32 ms | +1.2% | [+0.0%, +2.4%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 39.5 ms | 38.1 ms | -3.7% | [-3.9%, -3.4%] | +0.0% | faster |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.4 ms | 21.4 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 561 µs | 550 µs | -1.9% | [-4.1%, +0.4%] | +0.0% | ~ | whole/own 69.22x |
| `DomainObject/partsOwn/labelAt/float/host` | 300 µs | 292 µs | -2.9% | [-3.0%, -2.7%] | +0.0% | ~ | whole/own 73.33x (was 71.06x) |
| `DomainObject/partsWhole/labels/double/host` | 39.5 ms | 39.5 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 22.6 ms | 21.4 ms | -5.4% | [-5.6%, -5.2%] | +0.0% | faster |  |
| `DomainObject/partsOwn/labels/double/host` | 579 µs | 576 µs | -0.5% | [-2.4%, +1.5%] | +0.0% | ~ | whole/own 68.63x |
| `DomainObject/partsOwn/labelAt/double/host` | 322 µs | 317 µs | -1.6% | [-3.1%, -0.1%] | +0.0% | ~ | whole/own 67.60x (was 70.32x) |
| `Fused/csg/signedDistance/float/host` | 4.50 ms | 4.54 ms | +0.9% | [-0.4%, +2.2%] | - | ~ | tape/fused 2.85x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | -0.3% | [-0.8%, +0.2%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/float/host` | 982 µs | 971 µs | -1.1% | [-1.7%, -0.5%] | - | ~ | tape/fused 16.62x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.2 ms | 46.3 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.7 ms | 46.6 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.65 ms | 5.84 ms | +25.5% | [-3.4%, +55.5%] | - | ~ | tape/fused 2.26x (was 2.82x) |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.7 ms | -0.3% | [-0.7%, +0.0%] | - | ~ | tape/fused 2.08x |
| `Fused/chain16/signedDistance/double/host` | 3.96 ms | 3.94 ms | -0.3% | [-0.9%, +0.2%] | - | ~ | tape/fused 4.17x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.9 ms | 53.2 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 53.6 ms | 53.7 ms | +0.2% | [-0.6%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.7 ms | 26.4 ms | -1.2% | [-3.0%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.7 ms | 15.9 ms | +1.2% | [+0.6%, +1.9%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 322 ms | 341 ms | +5.9% | [-0.8%, +12.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 233 ms | 232 ms | -0.7% | [-0.9%, -0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 91.0 ms | 90.7 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ | tape/fused 3.76x (was 3.54x) |
| `MeshCSG/smooth-fused/frame/float/host` | 82.1 ms | 81.5 ms | -0.7% | [-1.2%, -0.2%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 29.1 ms | 29.3 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.6 ms | 17.4 ms | -1.1% | [-2.2%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 362 ms | 363 ms | +0.4% | [+0.0%, +0.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 248 ms | 249 ms | +0.4% | [+0.4%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 97.9 ms | 98.1 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | tape/fused 3.70x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.3 ms | 88.3 ms | +1.1% | [+0.4%, +1.8%] | +0.0% | ~ | tape/fused 2.81x |
| `MeshTape/mesh/firstHit/float/host` | 49.0 ms | 49.3 ms | +0.6% | [+0.3%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.7 ms | 49.0 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.7 ms | 19.7 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 81.6 ms | 88.1 ms | +7.9% | [-0.4%, +16.2%] | +0.0% | ~ | mesh/tape 0.56x (was 0.60x) |
| `MeshTape/tape/firstCrossing/float/host` | 50.5 ms | 50.7 ms | +0.5% | [-0.0%, +1.1%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/float/host` | 25.9 ms | 25.4 ms | -2.2% | [-5.1%, +0.9%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 84.0 ms | 83.9 ms | -0.1% | [-0.2%, -0.0%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/float/host` | 26.5 ms | 26.5 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ | mesh/view 0.74x |
| `MeshTape/mesh/firstHit/double/host` | 53.6 ms | 53.6 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.7 ms | 53.9 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.5 ms | 20.6 ms | +0.7% | [+0.1%, +1.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 87.8 ms | 87.7 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 56.2 ms | 55.9 ms | -0.6% | [-1.4%, +0.2%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 27.4 ms | 27.6 ms | +0.5% | [-0.8%, +1.9%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 91.7 ms | 91.6 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.8 ms | 29.4 ms | -1.0% | [-2.2%, +0.1%] | +0.0% | ~ | mesh/view 0.70x |
| `Ray/mesh/firstHit/float/host` | 48.6 ms | 48.8 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ | hand/api 0.95x |
| `Ray/mesh/firstHit-handrolled/float/host` | 46.1 ms | 46.1 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.7 ms | 40.6 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 79.4 ms | 79.6 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ | triangles/polygons 0.61x |
| `Ray/mesh-polygons/intersects/float/host` | 66.5 ms | 66.8 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.29 ms | 5.27 ms | -0.4% | [-2.4%, +1.6%] | - | ~ | tape/fused 1.44x |
| `Ray/csg-tape/firstHit/float/host` | 7.54 ms | 7.57 ms | +0.4% | [-0.5%, +1.4%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.7 ms | 53.6 ms | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ | hand/api 0.98x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.6 ms | 52.3 ms | +1.4% | [+1.2%, +1.6%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 45.2 ms | 45.8 ms | +1.4% | [+0.6%, +2.1%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 90.7 ms | 90.7 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 74.7 ms | 74.8 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.48 ms | 5.56 ms | +1.4% | [-0.3%, +3.0%] | - | ~ | tape/fused 1.42x |
| `Ray/csg-tape/firstHit/double/host` | 7.96 ms | 7.90 ms | -0.8% | [-1.7%, +0.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.6 ms | 16.9 ms | -3.8% | [-4.7%, -2.9%] | - | faster | marched/traced 6.87x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 119 ms | 116 ms | -2.0% | [-2.0%, -1.9%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 21.8 ms | 21.7 ms | -0.7% | [-1.4%, +0.1%] | +0.0% | ~ | marched/traced 6.86x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 150 ms | 149 ms | -0.5% | [-3.6%, +2.8%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.3 ms | 35.3 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.1 ms | 22.6 ms | +18.5% | [-0.4%, +37.5%] | - | ~ | marched/traced 5.50x (was 6.55x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 124 ms | -0.6% | [-1.3%, +0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.2 ms | 23.0 ms | -1.0% | [-1.3%, -0.7%] | +0.0% | ~ | marched/traced 6.77x (was 6.48x) |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 150 ms | 156 ms | +3.5% | [+3.2%, +4.3%] | +0.0% | minor |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 37.9 ms | 37.9 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.6 ms | 49.2 ms | +1.2% | [+0.4%, +2.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.6 ms | 49.3 ms | +1.5% | [+1.1%, +1.8%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.60 ms | 7.85 ms | +3.3% | [+1.2%, +14.3%] | +0.0% | minor |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.12 ms | 6.21 ms | +1.4% | [+0.3%, +2.6%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 194 ms | 179 ms | -7.6% | [-13.7%, -0.5%] | +0.0% | faster |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 158 ms | 159 ms | +0.9% | [+0.6%, +1.2%] | +0.0% | ~ | hit/crossing 1.12x (was 1.23x) |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.9 ms | 69.3 ms | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.7 ms | 56.8 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 53.9 ms | 53.7 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 53.6 ms | 53.7 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.89 ms | 7.86 ms | -0.4% | [-1.7%, +0.9%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.41 ms | 6.29 ms | -1.9% | [-4.8%, +1.2%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 205 ms | 203 ms | -0.9% | [-1.5%, -0.3%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 182 ms | 181 ms | -0.4% | [-0.9%, +0.2%] | +0.0% | ~ | hit/crossing 1.12x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 78.9 ms | 78.8 ms | -0.2% | [-1.0%, +0.7%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 65.0 ms | 65.5 ms | +0.8% | [+0.4%, +1.3%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.2 ms | 11.2 ms | -0.8% | [-2.6%, +1.1%] | +0.0% | ~ | marched/traced 4.67x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 52.1 ms | 52.1 ms | -0.0% | [-0.7%, +0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.00 ms | 7.97 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 2.00 ms | 2.01 ms | +0.6% | [-0.3%, +1.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.72 ms | 6.67 ms | -0.7% | [-3.0%, +1.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.9 ms | 11.7 ms | -1.1% | [-1.2%, -0.9%] | +0.0% | ~ | marched/traced 5.31x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 61.9 ms | 62.4 ms | +0.7% | [-0.2%, +1.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.74 ms | 8.68 ms | -0.6% | [-1.6%, +0.4%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.05 ms | 2.09 ms | +1.8% | [-1.6%, +5.3%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.05 ms | 7.05 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 239 ms | 236 ms | -1.2% | [-1.5%, -0.9%] | +0.0% | ~ | marched/traced 1.39x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 336 ms | 329 ms | -2.1% | [-4.2%, +0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 238 ms | 235 ms | -1.1% | [-1.3%, -0.8%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 251 ms | 251 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | marched/traced 1.48x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 373 ms | 372 ms | -0.2% | [-0.3%, +0.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 249 ms | 250 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.31 ms | 7.23 ms | -1.0% | [-1.3%, -0.8%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.8 ms | 11.8 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 265 ms | 274 ms | +3.4% | [+3.3%, +3.6%] | +0.0% | minor | one-pass/each 0.04x (was 0.04x) |
| `Regions/particles/domainLabels/float/host` | 12.7 ms | 12.4 ms | -2.5% | [-3.6%, -1.3%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.8 ms | 30.3 ms | -1.7% | [-2.4%, -1.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.2 ms | 22.3 ms | +0.2% | [-0.9%, +1.4%] | +0.0% | ~ | regions/hit 1.36x |
| `Regions/particles/region/double/host` | 7.65 ms | 7.74 ms | +1.3% | [+1.0%, +1.5%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.4 ms | 12.2 ms | -1.6% | [-1.8%, -1.4%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 282 ms | 280 ms | -0.6% | [-0.9%, -0.2%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 13.0 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.6 ms | 32.4 ms | -0.6% | [-1.0%, -0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 23.9 ms | 23.7 ms | -1.0% | [-1.6%, -0.4%] | +0.0% | ~ | regions/hit 1.37x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.2 ms | -0.5% | [-1.4%, +0.5%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.0 ms | -1.3% | [-1.8%, -0.8%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 20.0 ms | 19.7 ms | -1.4% | [-1.7%, -1.0%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.2 ms | 14.0 ms | -0.9% | [-1.6%, -0.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.9 ms | +0.5% | [-0.6%, +1.6%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.7 ms | 20.9 ms | +0.9% | [-0.5%, +2.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.3 ms | 66.2 ms | -3.0% | [-3.4%, -2.7%] | +0.0% | faster |  |
| `RenderSection/assembly/frame-section/double/host` | 71.2 ms | 67.9 ms | -4.6% | [-4.7%, -4.5%] | +0.0% | faster |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.5 ms | 16.5 ms | +0.4% | [-1.2%, +2.1%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 11.8 ms | 12.0 ms | +1.1% | [+0.6%, +1.6%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.24 ms | 3.25 ms | +0.4% | [-2.1%, +2.9%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 16.9 ms | 16.8 ms | -0.4% | [-1.8%, +1.1%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.2 ms | 17.2 ms | +0.0% | [-1.1%, +1.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.4 ms | -0.1% | [-0.6%, +0.5%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.0 ms | -0.3% | [-0.5%, +0.0%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 975 µs | 961 µs | -1.5% | [-2.1%, -0.8%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.02 ms | 2.02 ms | +0.2% | [+0.2%, +0.3%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.0 ms | 27.1 ms | +0.4% | [-0.3%, +1.1%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.13 ms | 5.15 ms | +0.3% | [-0.4%, +1.1%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 36.4 ms | 36.9 ms | +1.2% | [+0.5%, +2.0%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.8 ms | 16.7 ms | -0.6% | [-2.0%, +0.9%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.1 ms | 12.1 ms | +0.2% | [-2.0%, +2.5%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.26 ms | 3.28 ms | +0.6% | [+0.3%, +0.9%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.7 ms | 27.7 ms | +0.1% | [-0.3%, +0.6%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 29.0 ms | 29.0 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.5 ms | 12.6 ms | +0.8% | [-0.5%, +2.1%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.3 ms | 16.3 ms | -0.4% | [-1.6%, +0.7%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.14 ms | 1.13 ms | -0.9% | [-2.2%, +0.4%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.48 ms | 2.47 ms | -0.4% | [-0.8%, -0.0%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.7 ms | 34.3 ms | +1.6% | [+0.1%, +3.2%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.8 ms | -0.8% | [-1.1%, -0.4%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.2 ms | 40.4 ms | +0.5% | [+0.2%, +0.8%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.1 ms | 33.0 ms | -0.4% | [-0.5%, -0.2%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 4.99 ms | 5.03 ms | +1.0% | [+0.2%, +1.8%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.19 ms | 4.19 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.3 ms | 17.4 ms | +0.2% | [-0.4%, +0.7%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.33 ms | 4.36 ms | +0.7% | [+0.5%, +0.9%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.12 ms | 4.16 ms | +0.9% | [-0.0%, +1.8%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.23 ms | 2.25 ms | +0.9% | [-0.2%, +2.0%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.44 ms | 1.44 ms | +0.2% | [-0.2%, +0.7%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.06 ms | 2.04 ms | -1.2% | [-2.9%, +0.5%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 25.6 ms | 25.8 ms | +0.6% | [-0.5%, +1.7%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.5 ms | 46.3 ms | -0.5% | [-0.5%, -0.4%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.44 ms | 5.39 ms | -1.1% | [-2.1%, -0.0%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.47 ms | 4.45 ms | -0.4% | [-0.7%, +0.0%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.6 ms | 22.5 ms | -0.6% | [-1.9%, +0.7%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.55 ms | 4.53 ms | -0.4% | [-1.4%, +0.5%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.24 ms | 5.23 ms | -0.3% | [-1.5%, +1.0%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.49 ms | 2.51 ms | +0.9% | [-0.4%, +2.2%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.77 ms | 1.77 ms | +0.2% | [+0.1%, +0.3%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.08 ms | 2.05 ms | -1.5% | [-2.8%, -0.2%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 31.1 ms | 31.3 ms | +0.6% | [-0.2%, +1.5%] | - | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 75.4 ms | 75.4 ms | +0.0% | [-0.7%, +0.8%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 298 ms | 300 ms | +0.7% | [+0.4%, +1.0%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 300 ms | 299 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 87.7 ms | 88.2 ms | +0.6% | [-0.1%, +1.3%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 352 ms | 353 ms | +0.3% | [-0.4%, +1.1%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 355 ms | 353 ms | -0.5% | [-0.8%, -0.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 144 ms | +0.2% | [+0.0%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.5 ms | 89.6 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ | surface/leaf 1.61x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 131 ms | 131 ms | -0.6% | [-0.6%, -0.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 73.5 ms | 73.4 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 62.1 ms | 62.2 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 39.4 ms | 41.1 ms | +4.5% | [-21.2%, +37.2%] | +0.0% | ~ | surface/hit 1.51x (was 1.58x) |
| `SurfaceParts/boxes/closestSurface/double/host` | 143 ms | 144 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.9 ms | 91.3 ms | +0.4% | [+0.2%, +0.6%] | +0.0% | ~ | surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 146 ms | 146 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 81.7 ms | 82.1 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 69.7 ms | 69.7 ms | +0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 40.0 ms | 39.8 ms | -0.5% | [-1.5%, +0.5%] | +0.0% | ~ | surface/hit 1.75x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 12.9 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.57 ms | 4.57 ms | +0.0% | [-0.6%, +0.6%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.8 ms | 25.2 ms | +1.7% | [+1.4%, +1.9%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.9 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.77 ms | 1.77 ms | +0.3% | [-1.2%, +1.8%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 137 µs | 129 µs | -5.8% | [-13.0%, +2.0%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 30.0 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.73 ms | 5.69 ms | -0.6% | [-2.0%, +0.9%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.1 ms | -0.6% | [-2.0%, +0.8%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.67 ms | 4.67 ms | -0.0% | [-0.6%, +0.6%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.2 ms | +0.7% | [-0.4%, +1.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.67 ms | 4.61 ms | -1.5% | [-5.2%, +2.4%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.3 ms | 26.5 ms | +0.6% | [-0.1%, +1.3%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.9 ms | 41.7 ms | -0.5% | [-0.9%, -0.2%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.79 ms | 1.79 ms | +0.2% | [-0.3%, +0.6%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 301 µs | 277 µs | -8.0% | [-18.7%, +3.7%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.9 ms | 29.9 ms | -0.2% | [-0.9%, +0.5%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.86 ms | 7.79 ms | -0.9% | [-1.9%, +0.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.4 ms | 16.4 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.74 ms | 7.81 ms | +0.9% | [+0.1%, +1.6%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 42.0 ms | 42.0 ms | -0.0% | [-0.5%, +0.5%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 217 ms | 201 ms | -7.1% | [-7.2%, -7.1%] | +0.0% | faster |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.7 ms | 42.6 ms | -0.4% | [-0.8%, +0.0%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 213 ms | 218 ms | +2.6% | [+2.0%, +3.1%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.80 ms | 7.76 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.4 ms | 12.1 ms | -2.3% | [-2.6%, -2.0%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 413 µs | 417 µs | +1.0% | [+0.6%, +1.3%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 914 µs | 921 µs | +0.9% | [-0.2%, +1.9%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.87 ms | 3.84 ms | -0.7% | [-2.3%, +0.8%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.30 ms | 8.32 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.3 ms | 13.2 ms | -0.2% | [-1.4%, +1.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 418 µs | 426 µs | +2.1% | [-0.1%, +4.4%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 955 µs | 972 µs | +1.8% | [+0.7%, +2.8%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.10 ms | 4.08 ms | -0.4% | [-1.4%, +0.7%] | +0.0% | ~ |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh/firstHit/float/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/host` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh/firstHit/double/host` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 902.5 s → 945.3 s (+4.7%), the largest peak 1673 MB → 1663 MB; 1 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 9.8 s | -0.5% | 639 MB | 640 MB | +0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.5% | 532 MB | 533 MB | +0.0% | ~ |
| `BVHUnion` | 19.5 s | 19.4 s | -0.3% | 974 MB | 974 MB | -0.0% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.9 s | -0.3% | 594 MB | 595 MB | +0.2% | ~ |
| `ClosestPrimitive` | 31.9 s | 39.1 s | +22.6% | 1319 MB | 1483 MB | +12.4% | **minor** |
| `ClosestSurface` | 29.9 s | 32.0 s | +7.0% | 1324 MB | 1323 MB | -0.0% | ~ |
| `ConnectedComponents` | 16.7 s | 17.7 s | +6.2% | 915 MB | 947 MB | +3.5% | ~ |
| `Domain` | 19.5 s | 20.7 s | +6.2% | 1041 MB | 1075 MB | +3.3% | ~ |
| `DomainObject` | 17.2 s | 18.4 s | +6.8% | 944 MB | 976 MB | +3.3% | ~ |
| `EBGrid` | 14.5 s | 14.7 s | +1.1% | 829 MB | 830 MB | +0.1% | ~ |
| `Fused` | 25.9 s | 27.5 s | +6.3% | 1293 MB | 1340 MB | +3.6% | ~ |
| `LaunchTuning` | 40.8 s | 42.8 s | +4.9% | 1329 MB | 1329 MB | +0.0% | ~ |
| `Mesh` | 15.8 s | 16.1 s | +1.8% | 833 MB | 834 MB | +0.1% | ~ |
| `MeshCSG` | 43.2 s | 45.6 s | +5.5% | 1354 MB | 1368 MB | +1.0% | ~ |
| `MeshClosestPoint` | 14.2 s | 14.4 s | +1.1% | 832 MB | 833 MB | +0.1% | ~ |
| `MeshIngest` | 7.0 s | 7.2 s | +2.6% | 586 MB | 586 MB | +0.1% | ~ |
| `MeshReconcile` | 7.0 s | 7.0 s | -0.3% | 588 MB | 588 MB | +0.0% | ~ |
| `MeshTape` | 46.1 s | 47.1 s | +2.3% | 1385 MB | 1398 MB | +0.9% | ~ |
| `PointCloud` | 7.6 s | 7.6 s | -0.2% | 586 MB | 586 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -2.5% | 497 MB | 497 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | +0.3% | 471 MB | 471 MB | +0.1% | ~ |
| `Profiles` | 4.7 s | 4.8 s | +0.6% | 524 MB | 524 MB | +0.1% | ~ |
| `QueryOrder` | 11.5 s | 11.6 s | +0.6% | 756 MB | 757 MB | +0.1% | ~ |
| `Ray` | 40.3 s | 41.8 s | +3.9% | 1339 MB | 1343 MB | +0.3% | ~ |
| `RayCSG` | 36.8 s | 38.1 s | +3.6% | 1265 MB | 1266 MB | +0.1% | ~ |
| `RayCrossing` | 50.9 s | 53.2 s | +4.5% | 1527 MB | 1593 MB | +4.3% | ~ |
| `RayParticles` | 53.8 s | 56.6 s | +5.2% | 1544 MB | 1640 MB | +6.2% | ~ |
| `RayShell` | 42.1 s | 43.1 s | +2.5% | 1320 MB | 1321 MB | +0.1% | ~ |
| `Regions` | 33.1 s | 34.5 s | +4.0% | 1296 MB | 1293 MB | -0.2% | ~ |
| `Render` | 40.1 s | 42.1 s | +5.0% | 1321 MB | 1321 MB | -0.0% | ~ |
| `RenderSection` | 32.8 s | 34.3 s | +4.5% | 1273 MB | 1281 MB | +0.6% | ~ |
| `ShapeFamilies` | 8.7 s | 8.8 s | +0.8% | 584 MB | 584 MB | +0.1% | ~ |
| `Shapes` | 8.7 s | 8.8 s | +1.0% | 585 MB | 585 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.0 s | 5.0 s | -0.9% | 550 MB | 582 MB | +5.8% | ~ |
| `SphereCloudRays` | 31.6 s | 33.5 s | +5.8% | 1297 MB | 1296 MB | -0.1% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -1.2% | 515 MB | 515 MB | -0.0% | ~ |
| `SurfaceParts` | 45.9 s | 48.3 s | +5.0% | 1673 MB | 1663 MB | -0.6% | ~ |
| `Tape` | 18.8 s | 19.7 s | +5.2% | 1008 MB | 1040 MB | +3.2% | ~ |
| `TapeBVHUnion` | 16.4 s | 17.7 s | +8.0% | 888 MB | 920 MB | +3.6% | ~ |
| `Weld` | 30.2 s | 32.3 s | +6.9% | 1281 MB | 1293 MB | +0.9% | ~ |
| `WeldedUnion` | - | 30.8 s | | - | 1255 MB | | new |
| **all, in both** | 902.5 s | 945.3 s | +4.7% | 1673 MB | 1663 MB | -0.6% | ~ |


Flagged after 2 rounds, and judged on 10 (6 cases): Domain/particles/labels/double/host, MeshTape/mesh/firstCrossing/double/host, RayCSG/scene-tape/firstHit-marched/double/host, RayCrossing/csg-tape/firstHit/float/host, Regions/particles/regionByRegion/float/host, ShapeFamilies/gyroid/signedDistance/float/host

These probes compiled to the same code on both sides and were not run (134 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), SphereCloudBVH (6), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/WeldedUnion/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: b7a5d5ce
base-fingerprint: 9aa9e0cd7cab74945b8d02a3041ebbf10fbadcda
head: 7bbb0402
head-fingerprint: 9f92be52d2d0791dfdd523d9968f13055220d107
cases: 320
rounds: 2
reps: 3
date: 2026-12-17
-->

## Device comparison (CUDA): yellow

**Accepted:** "I accept it as a side effect of the feature." (the maintainer, on every flagged case of the welded union)

`7bbb0402` against `b7a5d5ce` (b7a5d5ce21f2416d3e9332762d2c88c45158709d), 2026-12-17.

**VERDICT: 5 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 5 minor, 17 faster, 0 differ, 0 lost, 320 cases

- base: b7a5d5ce (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 7bbb0402 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 343 µs | 342 µs | -0.2% | [-0.6%, +0.3%] | - | ~ | device 10.7x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.44 ms | 1.50 ms | +3.8% | [+3.7%, +3.8%] | - | minor | device 5.4x faster than the host (was 5.6x) |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.7 ms | 59.7 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.3x faster than the host (was 3.5x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.32 ms | 1.31 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.44 ms | 5.47 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 524 ms | 526 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 20.0 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 5.3x faster than the host (was 4.4x) |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.39 ms | 8.36 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 4.7x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 8.5x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.24 ms | 6.18 ms | -1.0% | [-1.1%, -0.9%] | - | ~ | device 10.3x faster than the host; surface/leaf 2.53x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 146 ms | 146 ms | +0.1% | [-1.0%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.5 ms | 60.5 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.42x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 72.5 ms | 72.8 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 1.7x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.60x |
| `Domain/particles/labels/float/hostdevice` | 3.99 ms | 4.06 ms | +1.6% | [+1.0%, +2.2%] | - | ~ | device 3.4x faster than the host (was 3.6x) |
| `Domain/particles/labelAt/float/hostdevice` | 2.78 ms | 2.79 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 2.5x faster than the host (was 2.6x) |
| `Domain/particles/surfaceGroups/float/hostdevice` | 113 µs | 115 µs | +1.6% | [+0.7%, +2.5%] | - | ~ | device 12.8x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.20 ms | 7.08 ms | -1.7% | [-2.1%, -1.3%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.73 ms | 3.30 ms | -11.5% | [-11.8%, -11.1%] | - | faster | device 2.2x faster than the host (was 2.0x) |
| `Domain/particles/surfaceGroups/double/hostdevice` | 114 µs | 116 µs | +1.8% | [+0.9%, +2.7%] | - | ~ | device 13.1x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.4 ms | 12.3 ms | -0.9% | [-1.2%, -0.5%] | - | ~ | device 3.5x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 9.03 ms | 9.03 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 260 µs | 268 µs | +3.1% | [+2.5%, +3.4%] | - | minor | device 2.5x faster than the host (was 2.6x); whole/own 46.11x (was 47.95x) |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 162 µs | 172 µs | +6.2% | [+5.7%, +6.8%] | - | minor | device 2.0x faster than the host (was 2.1x); whole/own 52.38x (was 55.60x) |
| `DomainObject/partsWhole/labels/double/hostdevice` | 20.2 ms | 19.3 ms | -4.2% | [-4.7%, -3.6%] | - | faster | device 2.4x faster than the host (was 2.3x) |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 12.2 ms | 10.8 ms | -11.6% | [-12.5%, -10.6%] | - | faster | device 2.3x faster than the host (was 2.0x) |
| `DomainObject/partsOwn/labels/double/hostdevice` | 406 µs | 404 µs | -0.5% | [-1.9%, +1.0%] | - | ~ | device 1.7x faster than the host (was 1.7x); whole/own 47.86x (was 49.71x) |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 241 µs | 229 µs | -4.8% | [-5.0%, -4.6%] | - | faster | device 1.6x faster than the host (was 1.6x); whole/own 46.99x (was 50.60x) |
| `Fused/csg/signedDistance/float/hostdevice` | 48.1 µs | 48.1 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 23.4x faster than the host; tape/fused 4.74x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.8 µs | 49.8 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 44.6x faster than the host; tape/fused 7.74x |
| `Fused/chain16/signedDistance/float/hostdevice` | 48.2 µs | 48.9 µs | +1.5% | [-0.2%, +3.2%] | - | ~ | device 8.8x faster than the host (was 9.6x); tape/fused 10.51x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.5 ms | 17.4 ms | -0.8% | [-1.9%, +0.4%] | - | ~ | device 6.7x faster than the host; tape/fused 1.81x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.5 ms | 31.5 ms | -0.1% | [-1.3%, +1.2%] | - | ~ | device 4.4x faster than the host (was 3.9x) |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 811 µs | +0.2% | [+0.1%, +0.2%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host (was 1.6x); tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 0.6x faster than the host; tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 282 ms | 281 ms | -0.2% | [-1.3%, +0.9%] | - | ~ | device 0.4x faster than the host; tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 282 ms | 283 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.19 ms | 8.31 ms | +1.6% | [-0.1%, +3.2%] | +0.0% | ~ | device 10.7x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.37 ms | 8.33 ms | -0.4% | [-1.2%, +0.4%] | +0.0% | ~ | device 10.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.34 ms | 8.24 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ | device 11.9x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.17 ms | 8.17 ms | +0.1% | [-0.9%, +1.1%] | +0.0% | ~ | device 10.9x faster than the host (was 11.4x); default/this 1.02x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 716 µs | 710 µs | -0.8% | [-1.2%, -0.3%] | +0.0% | ~ | device 3.6x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.82 ms | 1.82 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.08 ms | 1.06 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 841 µs | 837 µs | -0.5% | [-1.5%, +0.4%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 728 µs | 729 µs | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 819 µs | 816 µs | -0.4% | [-1.0%, +0.2%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 734 µs | 732 µs | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 716 µs | 721 µs | +0.7% | [-0.0%, +1.5%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 161 ms | 162 ms | +0.3% | [-0.9%, +1.5%] | +0.0% | ~ | device 0.7x faster than the host (was 0.6x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 161 ms | 163 ms | +1.2% | [-1.3%, +3.7%] | +0.0% | ~ | device 0.5x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 167 ms | 162 ms | -3.3% | [-4.5%, -2.0%] | +0.0% | faster | device 0.5x faster than the host (was 0.5x); default/this 1.00x (was 0.97x) |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 162 ms | 160 ms | -1.5% | [-3.2%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.42 ms | +1.0% | [+0.7%, +1.4%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.87 ms | 2.83 ms | -1.4% | [-2.1%, -0.6%] | +0.0% | ~ | device 0.9x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.98 ms | 1.98 ms | +0.0% | [-0.4%, +0.4%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.72x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.58 ms | 1.62 ms | +2.6% | [+2.4%, +2.7%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.23 ms | 7.21 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.29 ms | 7.27 ms | -0.3% | [-1.0%, +0.4%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.24 ms | 7.23 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.32 ms | 7.30 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.08 ms | +1.0% | [+0.5%, +1.6%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.46 ms | 3.44 ms | -0.5% | [-1.4%, +0.5%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.41 ms | 6.40 ms | -0.2% | [-0.8%, +0.3%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.1 ms | 64.5 ms | +0.6% | [+0.3%, +0.8%] | - | ~ | device 3.9x faster than the host (was 3.1x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 96.0 ms | 96.0 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 2.3x faster than the host (was 2.6x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 242 ms | 239 ms | -1.4% | [-2.8%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 25.1 ms | 25.3 ms | +0.8% | [-0.9%, +2.5%] | - | ~ | device 2.0x faster than the host; tape/fused 2.55x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 26.7 ms | -0.4% | [-1.8%, +1.0%] | - | ~ | device 2.2x faster than the host; tape/fused 3.59x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.5 ms | 65.9 ms | +0.6% | [-0.3%, +1.6%] | - | ~ | device 3.9x faster than the host; tape/fused 3.63x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.8 ms | 20.8 ms | -4.2% | [-6.2%, -2.1%] | - | faster | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.8 ms | 38.8 ms | -2.6% | [-2.7%, -2.4%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.1 ms | 42.8 ms | +1.5% | [-0.6%, +3.2%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 546 ms | 555 ms | +1.6% | [-2.6%, +5.9%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 866 ms | 855 ms | -1.3% | [-3.5%, +1.0%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.95 s | 1.94 s | -0.4% | [-0.4%, -0.3%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 202 ms | 195 ms | -3.6% | [-9.6%, +3.0%] | - | ~ | device 0.3x faster than the host (was 0.2x); tape/fused 2.85x (was 2.70x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 306 ms | 309 ms | +1.0% | [-2.0%, +4.0%] | - | ~ | device 0.2x faster than the host; tape/fused 2.77x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 540 ms | 555 ms | +2.7% | [-1.0%, +6.5%] | - | ~ | device 0.5x faster than the host (was 0.5x); tape/fused 3.50x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.31 ms | 1.31 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.31 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.13 ms | -0.5% | [-1.7%, +0.7%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.52 ms | 3.52 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.76 ms | 2.77 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.57 ms | 4.54 ms | -0.7% | [-1.0%, -0.4%] | - | ~ | device 4.9x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.77 ms | 3.77 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 9.7x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.79 ms | 5.82 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.4 ms | 30.6 ms | +0.5% | [-0.8%, +1.9%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.8 ms | 30.3 ms | -1.5% | [-1.6%, -1.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 26.3 ms | 26.2 ms | -0.2% | [-3.4%, +3.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.6 ms | 43.8 ms | +0.5% | [+0.2%, +0.8%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.8 ms | 30.8 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.98x |
| `MeshTape/tape/frame/double/hostdevice` | 33.6 ms | 33.2 ms | -1.1% | [-1.8%, -0.4%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.9 ms | 44.0 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.3 ms | 36.3 ms | +0.2% | [-0.5%, +0.9%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 704 µs | 706 µs | +0.3% | [-1.1%, +1.6%] | - | ~ | device 17.2x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.32 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 15.1x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 654 µs | 661 µs | +1.1% | [-0.2%, +2.4%] | - | ~ | device 17.7x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.23 ms | 1.24 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 16.0x faster than the host (was 15.3x) |
| `Ray/mesh/intersects-morton/float/hostdevice` | 630 µs | 629 µs | -0.1% | [-1.9%, +1.8%] | - | ~ | device 15.7x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.15 ms | 1.16 ms | +0.7% | [+0.2%, +1.1%] | - | ~ | device 14.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.19 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 11.9x faster than the host; triangles/polygons 0.59x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.49 ms | 2.48 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.08 ms | +0.7% | [+0.4%, +1.1%] | - | ~ | device 11.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.17 ms | 2.18 ms | +0.3% | [-0.1%, +0.6%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 598 µs | 630 µs | +5.3% | [-0.3%, +6.0%] | - | ~ | device 2.4x faster than the host (was 2.5x); tape/fused 1.12x (was 1.20x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 692 µs | 663 µs | -4.2% | [-9.7%, +2.0%] | - | ~ | device 2.7x faster than the host (was 2.6x); tape/fused 1.33x (was 1.28x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 717 µs | 706 µs | -1.5% | [-1.6%, -1.3%] | - | ~ | device 3.6x faster than the host (was 3.5x) |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 884 µs | 879 µs | -0.6% | [-1.4%, +0.3%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.6 ms | 18.7 ms | +0.2% | [-0.7%, +1.0%] | - | ~ | device 0.7x faster than the host; hand/api 0.98x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.4 ms | 30.3 ms | -0.5% | [-1.0%, +0.1%] | - | ~ | device 0.7x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.1 ms | 18.3 ms | +1.0% | [+0.2%, +1.8%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.2 ms | 29.3 ms | +0.1% | [-1.0%, +1.2%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 16.0 ms | 16.0 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `Ray/mesh/intersects-random/double/hostdevice` | 26.1 ms | 25.9 ms | -0.8% | [-1.5%, -0.1%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.3 ms | 17.3 ms | -0.0% | [-1.4%, +1.4%] | - | ~ | device 0.8x faster than the host; triangles/polygons 1.08x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.8 ms | 25.6 ms | -0.7% | [-1.3%, -0.0%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.18x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.2 ms | 14.9 ms | -2.2% | [-2.6%, -1.7%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 23.1 ms | 23.3 ms | +1.0% | [-0.2%, +2.3%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | -0.5% | [-1.1%, +0.2%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | +0.2% | [-0.6%, +1.1%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.52 ms | 2.51 ms | -0.3% | [-1.1%, +0.4%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.55 ms | 2.55 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.5x faster than the host (was 2.9x); marched/traced 3.54x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 3.00 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 2.3x faster than the host (was 2.6x); marched/traced 4.62x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.99 ms | 9.01 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 4.9x faster than the host (was 4.2x) |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 3.6x faster than the host (was 3.1x) |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.37 ms | 2.34 ms | -1.4% | [-1.7%, -1.1%] | - | ~ | device 3.7x faster than the host; marched/traced 12.71x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.03 ms | 5.97 ms | -1.0% | [-1.2%, -0.8%] | - | ~ | device 2.6x faster than the host (was 2.6x); marched/traced 9.47x (was 9.15x) |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.4 ms | 29.7 ms | +1.3% | [+0.4%, +2.2%] | - | ~ | device 2.3x faster than the host (was 2.3x) |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 55.2 ms | 56.5 ms | +2.4% | [+2.3%, +2.6%] | - | ~ | device 2.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.83 ms | 5.73 ms | -1.6% | [-1.8%, -1.4%] | - | ~ | device 2.8x faster than the host (was 2.7x) |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.74 ms | 9.64 ms | -1.0% | [-1.3%, -0.6%] | - | ~ | device 3.0x faster than the host (was 2.9x) |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.20 ms | 6.21 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 1.2x faster than the host; marched/traced 25.68x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 0.7x faster than the host; marched/traced 24.29x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 163 ms | 159 ms | -2.4% | [-4.2%, -0.7%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 256 ms | 258 ms | +0.6% | [-0.6%, +1.8%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.96 ms | 4.96 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.7x faster than the host; marched/traced 22.62x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.5 ms | 12.7 ms | +1.1% | [+1.1%, +1.1%] | - | ~ | device 1.2x faster than the host; marched/traced 16.89x (was 17.54x) |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 112 ms | +0.7% | [-2.5%, +4.1%] | - | ~ | device 0.6x faster than the host (was 0.6x) |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 220 ms | 214 ms | -2.7% | [-4.0%, -1.3%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.5 ms | 19.4 ms | -0.6% | [-1.4%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 27.1 ms | 27.0 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 1.0x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 703 µs | 706 µs | +0.3% | [-0.3%, +1.0%] | - | ~ | device 17.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.31 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 15.7x faster than the host (was 15.2x) |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 700 µs | 705 µs | +0.8% | [-0.3%, +1.8%] | - | ~ | device 17.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.32 ms | 1.31 ms | -0.6% | [-1.2%, +0.1%] | - | ~ | device 15.7x faster than the host (was 15.1x); hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 745 µs | 710 µs | -4.6% | [-4.8%, -4.4%] | - | faster | device 3.6x faster than the host (was 3.4x) |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 895 µs | 879 µs | -1.9% | [-2.2%, -1.5%] | - | ~ | device 3.5x faster than the host (was 3.3x) |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 626 µs | 621 µs | -0.8% | [-1.0%, -0.7%] | - | ~ | device 3.2x faster than the host; hit/crossing 1.14x (was 1.19x) |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 649 µs | 642 µs | -1.1% | [-1.7%, -0.5%] | - | ~ | device 3.6x faster than the host; hit/crossing 1.37x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.81 ms | 4.79 ms | -0.4% | [-0.6%, -0.3%] | - | ~ | device 10.1x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.4 ms | 10.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 6.8x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.22 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 10.0x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.07 ms | 9.14 ms | +0.7% | [+0.6%, +0.9%] | - | ~ | device 6.8x faster than the host; hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.1 ms | 57.8 ms | +1.2% | [+0.6%, +1.8%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.2 ms | 84.3 ms | +1.4% | [+0.3%, +2.4%] | - | ~ | device 2.5x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 48.1 ms | 48.5 ms | +0.7% | [+0.1%, +1.2%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.19x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 63.8 ms | 63.2 ms | -0.9% | [-1.4%, -0.4%] | - | ~ | device 2.7x faster than the host; hit/crossing 1.33x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.8 ms | 18.8 ms | -0.1% | [-1.2%, +0.9%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.5 ms | 30.5 ms | +0.0% | [-0.8%, +0.8%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.7 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.4 ms | 30.3 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 0.7x faster than the host (was 0.7x); hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.40 ms | -0.5% | [-0.9%, -0.2%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.51 ms | +0.2% | [-0.4%, +0.9%] | - | ~ | device 1.2x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.13 ms | +1.5% | [+1.1%, +1.9%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.24x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.18 ms | 1.17 ms | -0.8% | [-1.4%, -0.3%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.16x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 69.0 ms | 69.5 ms | +0.8% | [+0.5%, +1.2%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 130 ms | 130 ms | -0.4% | [-1.1%, +0.3%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.8 ms | 62.7 ms | -0.0% | [-0.5%, +0.4%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 119 ms | 119 ms | +0.4% | [-0.6%, +1.5%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.09x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 466 ms | 467 ms | +0.3% | [-1.8%, +2.4%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 722 ms | 715 ms | -0.9% | [-1.4%, -0.5%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 387 ms | 397 ms | +2.4% | [-5.6%, +10.8%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.18x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 541 ms | 538 ms | -0.6% | [-1.4%, +0.2%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.33x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.62 ms | 3.54 ms | -2.1% | [-4.1%, +0.0%] | - | ~ | device 1.2x faster than the host; marched/traced 3.39x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.80 ms | 4.72 ms | -1.6% | [-2.2%, -1.1%] | - | ~ | device 0.9x faster than the host; marched/traced 5.61x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.0 ms | -0.7% | [-1.2%, -0.1%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.6 ms | 26.5 ms | -0.5% | [-1.0%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.24 ms | 1.24 ms | -0.3% | [-1.1%, +0.5%] | - | ~ | device 2.5x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.84 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 99.7 µs | 98.1 µs | -1.6% | [-4.1%, +1.0%] | - | ~ | device 15.1x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 154 µs | 152 µs | -0.9% | [-1.6%, -0.1%] | - | ~ | device 10.9x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 825 µs | 823 µs | -0.3% | [-0.7%, +0.2%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 968 µs | 955 µs | -1.3% | [-1.7%, -1.0%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.6 ms | 34.9 ms | -2.1% | [-3.6%, -0.5%] | - | ~ | device 0.1x faster than the host; marched/traced 3.50x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.6 ms | 37.0 ms | +1.1% | [-0.4%, +2.7%] | - | ~ | device 0.1x faster than the host; marched/traced 6.27x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 123 ms | 122 ms | -1.1% | [-4.5%, +2.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 233 ms | 232 ms | -0.2% | [-1.9%, +1.6%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.6 ms | 16.0 ms | -3.4% | [-8.1%, +1.4%] | - | ~ | device 0.2x faster than the host (was 0.2x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 22.1 ms | 22.1 ms | +0.3% | [-0.4%, +0.9%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.14 ms | 1.17 ms | +2.8% | [-2.3%, +8.2%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.50 ms | 2.49 ms | -0.2% | [-1.2%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.03 ms | 5.97 ms | -1.1% | [-1.8%, -0.3%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.71 ms | 6.73 ms | +0.3% | [-0.3%, +1.0%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.5 ms | 23.5 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 2.1x faster than the host; marched/traced 2.68x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.8 ms | 28.6 ms | -0.8% | [-1.2%, -0.4%] | - | ~ | device 1.9x faster than the host; marched/traced 3.73x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 63.2 ms | 63.0 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 106 ms | 106 ms | +0.3% | [-0.4%, +0.9%] | - | ~ | device 2.2x faster than the host (was 2.4x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 14.0 ms | 13.8 ms | -1.3% | [-1.9%, -0.7%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.6 ms | 17.7 ms | +0.6% | [-0.4%, +1.6%] | - | ~ | device 3.1x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 310 ms | 316 ms | +1.8% | [-0.3%, +4.0%] | - | ~ | device 0.2x faster than the host; marched/traced 1.83x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 350 ms | 343 ms | -2.0% | [-2.7%, -1.2%] | - | ~ | device 0.2x faster than the host; marched/traced 2.91x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 564 ms | 579 ms | +2.6% | [+1.0%, +4.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.01 s | 997 ms | -1.2% | [-1.4%, -1.0%] | - | ~ | device 0.3x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 192 ms | 192 ms | -0.3% | [-3.0%, +2.7%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 243 ms | 236 ms | -2.8% | [-6.3%, +0.9%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.83 ms | 2.75 ms | -2.9% | [-3.7%, -2.2%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.65 ms | 3.68 ms | +0.9% | [+0.6%, +1.2%] | - | ~ | device 3.5x faster than the host (was 3.6x) |
| `Regions/particles/regionByRegion/float/hostdevice` | 92.0 ms | 95.9 ms | +4.1% | [+3.8%, +4.9%] | - | minor | device 3.1x faster than the host (was 3.2x); one-pass/each 0.04x (was 0.04x) |
| `Regions/particles/domainLabels/float/hostdevice` | 3.67 ms | 3.71 ms | +0.9% | [+0.2%, +1.6%] | - | ~ | device 3.6x faster than the host (was 3.7x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.57 ms | 7.51 ms | -0.9% | [-0.9%, -0.8%] | - | ~ | device 3.4x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 6.02 ms | 5.98 ms | -0.6% | [-1.0%, -0.3%] | - | ~ | device 3.0x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.42 ms | 3.56 ms | +3.9% | [+3.6%, +4.3%] | - | minor | device 2.1x faster than the host (was 2.2x) |
| `Regions/particles/regionDistances/double/hostdevice` | 5.91 ms | 5.68 ms | -3.9% | [-4.1%, -3.8%] | - | faster | device 2.3x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 134 ms | 128 ms | -4.3% | [-5.0%, -3.5%] | - | faster | device 2.5x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 6.05 ms | 5.84 ms | -3.4% | [-3.7%, -3.1%] | - | faster | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.9 ms | 15.9 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 13.1 ms | 13.1 ms | -0.2% | [-0.3%, +0.0%] | - | ~ | device 1.3x faster than the host; regions/hit 1.22x |
| `Render/csg/frame/float/hostdevice` | 2.57 ms | 2.57 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.9x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.57 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.14 ms | +0.4% | [-0.3%, +1.1%] | - | ~ | device 7.9x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.69 ms | 5.72 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.70 ms | 5.71 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 26.0 ms | 25.8 ms | -0.9% | [-2.1%, +0.2%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.8 ms | 16.6 ms | -1.2% | [-1.3%, -1.0%] | - | ~ | device 2.2x faster than the host (was 2.6x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.6 ms | 35.7 ms | +0.5% | [-0.4%, +1.4%] | - | ~ | device 1.3x faster than the host (was 1.1x) |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 393 µs | 393 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 17.1x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | -0.0% | [-0.2%, +0.2%] | - | ~ | device 22.6x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.2 µs | 48.2 µs | +0.0% | [-0.2%, +0.3%] | - | ~ | device 26.0x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 18.6x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | +0.1% | [+0.0%, +0.3%] | - | ~ | device 17.6x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.4 µs | 48.6 µs | +0.5% | [+0.3%, +0.8%] | - | ~ | device 64.9x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.8 µs | 90.8 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 40.5x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 48.0 µs | 47.9 µs | -0.2% | [-0.3%, -0.1%] | - | ~ | device 9.7x faster than the host |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.3 µs | 48.2 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 17.7x faster than the host (was 17.0x) |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 31.7x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.0 µs | 48.1 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 38.0x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.26 ms | 2.26 ms | +0.2% | [-0.7%, +1.0%] | - | ~ | device 3.6x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 906 µs | 907 µs | +0.1% | [+0.1%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 380 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.6x faster than the host |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 886 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 0.9x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.5 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.01 ms | 3.01 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | device 7.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.75 ms | 4.74 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 5.1x faster than the host; tape/fused 1.39x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.1 ms | -0.1% | [-0.1%, +0.0%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.28x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.4 ms | 23.1 ms | -1.1% | [-2.0%, -0.2%] | +0.0% | ~ | device 4.1x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.8 ms | 30.9 ms | +0.1% | [-1.4%, +1.5%] | +0.0% | ~ | device 3.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.5 ms | 44.4 ms | -0.3% | [-0.7%, +0.2%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 46.2 ms | 46.0 ms | -0.4% | [-1.2%, +0.4%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 127 ms | 122 ms | -3.9% | [-4.3%, -3.6%] | +0.0% | faster | device 0.8x faster than the host (was 0.7x); tape/fused 1.04x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 131 ms | 125 ms | -4.2% | [-4.6%, -3.8%] | +0.0% | faster | device 0.8x faster than the host (was 0.8x); tape/fused 1.06x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 130 ms | 127 ms | -2.5% | [-3.0%, -2.0%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 135 ms | 133 ms | -1.8% | [-3.1%, -0.4%] | +0.0% | ~ | device 0.7x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.28 ms | 9.32 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 11.4x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.91 ms | 5.91 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 10.0x faster than the host; surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.9 ms | 98.4 ms | +1.6% | [+0.8%, +2.3%] | - | ~ | device 3.9x faster than the host (was 4.0x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.2 ms | 63.7 ms | +0.9% | [+0.7%, +1.2%] | - | ~ | device 3.2x faster than the host (was 3.3x); surface/leaf 1.54x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 30.0 ms | 29.9 ms | -0.3% | [-1.7%, +1.1%] | - | ~ | device 5.6x faster than the host (was 5.2x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 10.0 ms | 10.0 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 6.9x faster than the host; surface/hit 2.98x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.5 ms | 59.6 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 39.4 ms | 39.2 ms | -0.5% | [-1.2%, +0.1%] | - | ~ | device 1.6x faster than the host (was 1.5x); surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 789 ms | 786 ms | -0.4% | [-1.0%, +0.3%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 532 ms | 529 ms | -0.5% | [-1.8%, +0.9%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 319 ms | 317 ms | -0.6% | [-1.2%, -0.0%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 129 ms | 128 ms | -0.8% | [-1.5%, -0.2%] | - | ~ | device 0.6x faster than the host; surface/hit 2.49x |
| `Tape/csg/signedDistance/float/hostdevice` | 228 µs | 228 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 10.7x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 48.0 µs | 47.9 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 23.5x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 382 µs | 386 µs | +1.0% | [+0.8%, +1.1%] | - | ~ | device 11.9x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.55 ms | 1.59 ms | +2.8% | [+2.5%, +3.2%] | - | ~ | device 9.0x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.3 µs | 75.7 µs | +0.5% | [+0.2%, +0.7%] | - | ~ | device 6.7x faster than the host |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.5 µs | 47.4 µs | -0.3% | [-0.6%, +0.0%] | - | ~ | device 4.7x faster than the host |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 653 µs | 658 µs | +0.7% | [+0.6%, +0.7%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 12.1x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 510 µs | 514 µs | +0.6% | [+0.6%, +0.7%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.3 µs | 48.1 µs | -0.4% | [-0.9%, -0.0%] | - | ~ | device 27.2x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 858 µs | 858 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.5x faster than the host (was 1.5x) |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.73 ms | -0.2% | [-0.3%, -0.2%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 193 µs | 192 µs | -0.5% | [-0.7%, -0.3%] | - | ~ | device 2.9x faster than the host (was 2.7x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 2.0x faster than the host (was 2.1x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.77 ms | 2.78 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.13 ms | 2.13 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.59 ms | 1.63 ms | +2.3% | [+1.9%, +2.7%] | - | ~ | device 8.1x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.81 ms | 3.82 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.51 ms | 6.52 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.47 ms | 3.13 ms | -9.9% | [-10.0%, -9.7%] | - | faster | device 2.6x faster than the host (was 2.3x) |
| `Weld/particles/regionDistances/float/hostdevice` | 4.32 ms | 4.38 ms | +1.3% | [+0.7%, +1.8%] | - | ~ | device 3.1x faster than the host (was 3.2x) |
| `Weld/blocks/region/float/hostdevice` | 208 µs | 195 µs | -6.1% | [-6.7%, -5.5%] | - | faster | device 2.0x faster than the host (was 2.0x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 811 µs | 791 µs | -2.5% | [-3.7%, -1.3%] | - | ~ | device 1.1x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.40 ms | 2.18 ms | -8.9% | [-9.4%, -8.5%] | - | faster | device 1.8x faster than the host (was 1.7x) |
| `Weld/particles/region/double/hostdevice` | 5.41 ms | 4.97 ms | -8.1% | [-8.4%, -7.8%] | - | faster | device 1.6x faster than the host (was 1.5x) |
| `Weld/particles/regionDistances/double/hostdevice` | 7.02 ms | 7.19 ms | +2.3% | [+1.6%, +3.1%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `Weld/blocks/region/double/hostdevice` | 274 µs | 265 µs | -3.4% | [-3.9%, -2.8%] | - | faster | device 1.5x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.19 ms | 1.20 ms | +1.4% | [+0.8%, +2.0%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.50 ms | 3.48 ms | -0.5% | [-0.6%, -0.4%] | - | ~ | device 1.2x faster than the host |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh/firstHit/float/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh-gaps/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh-random/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-list-gaps/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-fused-gaps/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `WeldedUnion/blocks-bvh/firstHit/double/hostdevice` | - | - | - | - | - | new |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6082.7 s → 7015.7 s (+15.3%), the largest peak 6248 MB → 6829 MB; 19 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 14.0 s | -0.1% | 660 MB | 661 MB | +0.1% | ~ |
| `BVHRefit` | 7.6 s | 7.7 s | +1.2% | 567 MB | 568 MB | +0.2% | ~ |
| `BVHUnion` | 26.6 s | 26.6 s | +0.1% | 1083 MB | 1083 MB | +0.1% | ~ |
| `BVHUnionMixed` | 12.0 s | 11.8 s | -1.5% | 678 MB | 678 MB | +0.1% | ~ |
| `ClosestPrimitive` | 113.8 s | 175.2 s | +54.0% | 1528 MB | 1629 MB | +6.6% | **MAJOR** |
| `ClosestSurface` | 146.0 s | 201.8 s | +38.2% | 1416 MB | 1754 MB | +23.8% | **MAJOR** |
| `ConnectedComponents` | 22.8 s | 23.8 s | +4.6% | 1085 MB | 1092 MB | +0.7% | ~ |
| `Domain` | 56.8 s | 68.0 s | +19.7% | 1133 MB | 1140 MB | +0.7% | **minor** |
| `DomainObject` | 55.9 s | 66.6 s | +19.1% | 1093 MB | 1101 MB | +0.7% | **minor** |
| `EBGrid` | 20.8 s | 20.9 s | +0.3% | 807 MB | 808 MB | +0.1% | ~ |
| `Fused` | 55.8 s | 61.7 s | +10.4% | 1313 MB | 1321 MB | +0.6% | **minor** |
| `LaunchTuning` | 528.5 s | 583.6 s | +10.4% | 3565 MB | 4039 MB | +13.3% | **minor** |
| `Mesh` | 22.8 s | 23.1 s | +1.6% | 864 MB | 865 MB | +0.1% | ~ |
| `MeshCSG` | 413.7 s | 444.9 s | +7.5% | 5406 MB | 5936 MB | +9.8% | ~ |
| `MeshClosestPoint` | 19.9 s | 20.1 s | +0.9% | 817 MB | 818 MB | +0.1% | ~ |
| `MeshIngest` | 11.5 s | 11.7 s | +1.0% | 592 MB | 592 MB | +0.1% | ~ |
| `MeshReconcile` | 11.2 s | 11.6 s | +3.2% | 569 MB | 570 MB | +0.1% | ~ |
| `MeshTape` | 793.0 s | 889.4 s | +12.2% | 6248 MB | 6829 MB | +9.3% | **minor** |
| `PointCloud` | 13.4 s | 13.2 s | -1.7% | 621 MB | 622 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 7.9 s | 8.1 s | +3.5% | 567 MB | 568 MB | +0.2% | ~ |
| `PointCloudHashGridBuild` | 7.1 s | 7.5 s | +5.5% | 567 MB | 568 MB | +0.2% | ~ |
| `Profiles` | 11.7 s | 11.7 s | -0.3% | 567 MB | 568 MB | +0.2% | ~ |
| `QueryOrder` | 16.5 s | 16.5 s | +0.2% | 748 MB | 749 MB | +0.1% | ~ |
| `Ray` | 191.2 s | 205.3 s | +7.4% | 3429 MB | 3869 MB | +12.9% | **minor** |
| `RayCSG` | 221.0 s | 236.2 s | +6.9% | 3750 MB | 4223 MB | +12.6% | **minor** |
| `RayCrossing` | 452.5 s | 492.3 s | +8.8% | 3732 MB | 4157 MB | +11.4% | **minor** |
| `RayParticles` | 572.5 s | 774.4 s | +35.3% | 5344 MB | 5859 MB | +9.6% | **MAJOR** |
| `RayShell` | 355.4 s | 462.3 s | +30.1% | 5095 MB | 5624 MB | +10.4% | **MAJOR** |
| `Regions` | 368.1 s | 407.1 s | +10.6% | 3912 MB | 4389 MB | +12.2% | **minor** |
| `Render` | 271.9 s | 283.7 s | +4.3% | 5383 MB | 5925 MB | +10.1% | **minor** |
| `RenderSection` | 299.9 s | 324.9 s | +8.4% | 5962 MB | 6538 MB | +9.7% | ~ |
| `ShapeFamilies` | 24.4 s | 22.7 s | -7.0% | 629 MB | 630 MB | +0.1% | ~ |
| `Shapes` | 24.9 s | 23.0 s | -7.4% | 642 MB | 643 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.3 s | 9.4 s | +1.0% | 567 MB | 568 MB | +0.2% | ~ |
| `SphereCloudRays` | 180.1 s | 198.8 s | +10.4% | 3701 MB | 4137 MB | +11.8% | **minor** |
| `SphereContacts` | 8.8 s | 8.9 s | +1.3% | 567 MB | 568 MB | +0.1% | ~ |
| `SurfaceParts` | 381.7 s | 449.3 s | +17.7% | 4016 MB | 4524 MB | +12.7% | **minor** |
| `Tape` | 63.8 s | 73.4 s | +15.1% | 1127 MB | 1134 MB | +0.6% | **minor** |
| `TapeBVHUnion` | 45.3 s | 51.6 s | +13.9% | 1067 MB | 1075 MB | +0.7% | **minor** |
| `Weld` | 222.6 s | 272.8 s | +22.6% | 3967 MB | 4460 MB | +12.4% | **minor** |
| `WeldedUnion` | - | 201.1 s | | - | 3856 MB | | new |
| **all, in both** | 6082.7 s | 7015.7 s | +15.3% | 6248 MB | 6829 MB | +9.3% | **minor** |

Device kernels: 246 in both, 108 changed (44 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 6 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, Fused::Node<Fused::Combin…` | 168 → 168 | 4688 → 5584 | 16/96 → 16/96 | **stack** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, TriMeshSDF<float, 4ul, 4u…` | 168 → 168 | 4688 → 5568 | 16/92 → 16/92 | **stack** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float> >, Vec3T<float> const, Le…` | 168 → 168 | 4688 → 5600 | 16/92 → 16/92 | **stack** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, BVHUnion<float, 4ul, Sph…` | 168 → 168 | 4672 → 5552 | 4/12 → 4/12 | **stack** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, BVHUnion<float, 4ul, Sph…` | 168 → 168 | 4800 → 5664 | 48/172 → 48/172 | **stack** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, SphereCloudBVH<float, 4u…` | 168 → 168 | 4672 → 5536 | 4/12 → 4/12 | **stack** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, SphereCloudBVH<float, 4u…` | 168 → 168 | 4816 → 5648 | 48/172 → 48/172 | **stack** |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)0>, Vec3T<double> const,…` | 168 → 168 | 4608 → 6976 | 228/272 → 228/272 | **stack** |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)1>, Vec3T<double> const,…` | 168 → 168 | 4240 → 6624 | 8/8 → 8/8 | **stack** |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 3136 → 4896 | 172/232 → 180/232 | **spills stack** |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, A…` | 168 → 168 | 2896 → 4672 | 8/8 → 8/8 | **stack** |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)0>, Vec3T<double> const,…` | 168 → 168 | 4352 → 6720 | 228/272 → 228/272 | **stack** |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)1>, Vec3T<double> const,…` | 168 → 168 | 4240 → 6624 | 8/8 → 8/8 | **stack** |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 3008 → 4768 | 172/232 → 180/232 | **spills stack** |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, A…` | 168 → 168 | 2896 → 4672 | 8/8 → 8/8 | **stack** |
| `Fused` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 4640 → 7024 | 20/20 → 20/20 | **stack** |
| `Fused` | `void parallelForKernel<128u, 384u, Apply<Distance<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 3104 → 4864 | 4/12 → 4/12 | **stack** |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 128 → 128 | 12480 → 12656 | 130/148 → 142/148 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 21296 → 21424 | 2972/2556 → 3004/2620 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15408 → 15536 | 3376/2368 → 3416/2416 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)0>, Vec3T<double> const,…` | 168 → 168 | 4240 → 6624 | 8/8 → 8/8 | **stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)1>, Vec3T<double> const,…` | 168 → 168 | 4320 → 6704 | 340/352 → 340/352 | **stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)2>, Vec3T<double> const,…` | 168 → 168 | 4288 → 6672 | 40/24 → 40/24 | **stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)3>, Vec3T<double> const,…` | 168 → 168 | 4368 → 6736 | 228/272 → 228/272 | **stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, R…` | 168 → 168 | 2896 → 4672 | 8/8 → 8/8 | **stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, R…` | 168 → 168 | 2976 → 4736 | 228/268 → 236/268 | **spills stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)2>, Vec3T<float> const, R…` | 168 → 168 | 2928 → 4720 | 28/16 → 32/16 | **spills stack** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)3>, Vec3T<float> const, R…` | 168 → 168 | 3008 → 4768 | 172/232 → 180/232 | **spills stack** |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 21168 → 21360 | 2980/2596 → 3012/2612 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<PointQuery<float, Tape<float, BVHUnion<float, 4ul…` | 168 → 168 | 4752 → 5584 | 36/148 → 36/148 | **stack** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<PointQuery<float, Tape<float, BVHUnion<float, 4ul…` | 168 → 168 | 4736 → 5584 | 28/140 → 28/140 | **stack** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<PointQuery<float, Tape<float, TriMeshSDF<float, 4…` | 168 → 168 | 4736 → 5616 | 36/148 → 36/148 | **stack** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<PointQuery<float, Tape<float, TriMeshSDF<float, 4…` | 168 → 168 | 4736 → 5584 | 28/140 → 28/140 | **stack** |
| `Tape` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double>, 16ul>, Vec3T<doubl…` | 168 → 168 | 4640 → 7008 | 40/44 → 40/44 | **stack** |
| `Tape` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double>, 1ul>, Vec3T<double…` | 168 → 168 | 4608 → 6992 | 16/20 → 16/20 | **stack** |
| `Tape` | `void parallelForKernel<128u, 384u, Apply<Distance<float, Tape<float>, 16ul>, Vec3T<float> …` | 168 → 168 | 3072 → 4848 | 20/32 → 20/32 | **stack** |
| `Tape` | `void parallelForKernel<128u, 384u, Apply<Distance<float, Tape<float>, 1ul>, Vec3T<float> c…` | 168 → 168 | 3088 → 4864 | 4/12 → 4/12 | **stack** |
| `TapeBVHUnion` | `void parallelForKernel<128u, 384u, Apply<Distance<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 4608 → 6992 | 16/20 → 16/20 | **stack** |
| `TapeBVHUnion` | `void parallelForKernel<128u, 384u, Apply<Distance<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 3088 → 4864 | 4/12 → 4/12 | **stack** |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)0>, Vec3T<double> const,…` | 168 → 168 | 4464 → 6832 | 8/8 → 8/8 | **stack** |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)1>, Vec3T<double> const,…` | 168 → 168 | 4464 → 6848 | 752/780 → 752/780 | **stack** |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 3024 → 4800 | 8/8 → 8/8 | **stack** |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, A…` | 168 → 168 | 3024 → 4816 | 588/612 → 588/612 | **stack** |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)2>, Vec3T<float> const, A…` | 168 → 168 | 4672 → 5440 | 20/8 → 20/8 | **stack** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, Fused::Node<Fused::Comb…` | 168 → 168 | 7776 → 8384 | 28/116 → 28/116 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, TriMeshSDF<double, 4ul,…` | 168 → 168 | 7760 → 8400 | 32/112 → 32/112 | ~ |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double> >, Vec3T<double> const,…` | 168 → 168 | 7760 → 8368 | 28/96 → 28/96 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7728 → 8336 | 20/20 → 20/20 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7856 → 8432 | 76/208 → 76/208 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, SphereCloudBVH<double,…` | 168 → 168 | 7744 → 8368 | 20/20 → 20/20 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, SphereCloudBVH<double,…` | 168 → 168 | 7872 → 8432 | 76/208 → 76/208 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17568 → 17632 | 202/244 → 202/244 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12288 → 12416 | 130/148 → 130/148 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 80 → 80 | 17920 → 17984 | 318/520 → 318/520 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 80 → 80 | 12752 → 12816 | 142/148 → 142/148 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 128 → 128 | 17728 → 17792 | 202/244 → 202/244 | ~ |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> cons…` | 40 → 40 | 18160 → 18224 | 682/1048 → 682/1048 | ~ |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const, …` | 40 → 40 | 13024 → 13056 | 270/448 → 270/416 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17664 → 17728 | 206/244 → 206/244 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12384 → 12512 | 130/148 → 130/148 | ~ |

48 more changed kernels are in the records.


Flagged after 2 rounds, and judged on 10 (7 cases): ClosestPrimitive/parts/closestPrimitive/float/hostdevice, DomainObject/partsOwn/labels/float/hostdevice, DomainObject/partsOwn/labelAt/float/hostdevice, MeshCSG/union-tape/frame/double/hostdevice, Ray/csg-fused/firstHit-morton/float/hostdevice, Regions/particles/regionByRegion/float/hostdevice, Regions/particles/region/double/hostdevice

These probes compiled to the same code on both sides and were not run (148 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), Shapes (20), SphereCloudBVH (8), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/WeldedUnion/main.cpp

<!-- END receipt cuda -->
