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
head: ea3fcc13
head-fingerprint: d756967083623757a9bc9b2f8484b33309dbdf0f
cases: 206
rounds: 2
reps: 3
date: 2026-12-03
-->

## Host comparison: green

**Accepted:** -

`ea3fcc13` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-03.

**VERDICT: no regression (0 major, 0 minor across 206 cases)**

Performance comparison: 0 major, 0 minor, 10 faster, 0 differ, 0 lost, 206 cases

- base: db8db8d0 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: ea3fcc13 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.5 ms | 18.7 ms | -4.0% | [-4.9%, -3.1%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.4 ms | 39.6 ms | +0.6% | [-0.0%, +1.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 73.0 ms | 72.9 ms | -0.2% | [-0.2%, -0.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 20.5 ms | 19.6 ms | -4.6% | [-5.4%, -3.6%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 46.1 ms | 41.8 ms | -9.2% | [-14.3%, -3.4%] | +0.0% | faster |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.5 ms | 80.6 ms | +0.1% | [-0.8%, +1.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 139 ms | 140 ms | +0.3% | [-0.6%, +1.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 76.4 ms | 76.0 ms | -0.5% | [-2.0%, +1.1%] | +0.0% | ~ | surface/leaf 1.84x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 77.0 ms | 76.5 ms | -0.6% | [-0.7%, -0.6%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 157 ms | 157 ms | +0.4% | [+0.2%, +0.6%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.6 ms | 80.6 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | surface/leaf 1.95x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 153 ms | +0.4% | [+0.3%, +0.4%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.0 ms | 82.2 ms | +1.5% | [+0.5%, +2.5%] | +0.0% | ~ | surface/leaf 1.87x |
| `ConnectedComponents/shells/build-coarse/float/host` | 148 ms | 148 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 660 ms | 659 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 154 ms | 153 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 688 ms | 683 ms | -0.7% | [-1.3%, -0.2%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.8 ms | 13.6 ms | -1.2% | [-2.7%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.76 ms | 6.78 ms | +0.4% | [-0.0%, +0.7%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.32 ms | 1.31 ms | -0.7% | [-1.6%, +0.2%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 14.1 ms | 13.6 ms | -3.5% | [-3.6%, -3.4%] | +0.0% | faster |  |
| `Domain/particles/labelAt/double/host` | 7.13 ms | 7.04 ms | -1.2% | [-1.7%, -0.7%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.31 ms | 1.31 ms | -0.6% | [-2.1%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 39.5 ms | 39.5 ms | +0.0% | [-0.8%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.4 ms | 21.2 ms | -0.9% | [-1.6%, -0.3%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 560 µs | 557 µs | -0.5% | [-2.2%, +1.1%] | +0.0% | ~ | whole/own 70.95x |
| `DomainObject/partsOwn/labelAt/float/host` | 302 µs | 300 µs | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ | whole/own 70.67x |
| `DomainObject/partsWhole/labels/double/host` | 39.5 ms | 39.5 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 22.4 ms | 22.7 ms | +1.2% | [+0.8%, +1.5%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 584 µs | 585 µs | +0.2% | [-0.7%, +1.1%] | +0.0% | ~ | whole/own 67.56x |
| `DomainObject/partsOwn/labelAt/double/host` | 318 µs | 315 µs | -1.0% | [-1.9%, -0.1%] | +0.0% | ~ | whole/own 72.17x |
| `Fused/csg/signedDistance/float/host` | 4.48 ms | 4.51 ms | +0.7% | [+0.4%, +1.0%] | - | ~ | tape/fused 2.87x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.4 ms | +1.2% | [-0.1%, +2.4%] | - | ~ | tape/fused 2.00x |
| `Fused/chain16/signedDistance/float/host` | 971 µs | 971 µs | -0.0% | [-0.5%, +0.5%] | - | ~ | tape/fused 16.70x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.2 ms | 46.0 ms | -0.5% | [-0.8%, -0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.5 ms | 46.3 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.55 ms | 4.61 ms | +1.5% | [+0.5%, +2.5%] | - | ~ | tape/fused 3.21x (was 2.91x) |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.8 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | tape/fused 2.07x |
| `Fused/chain16/signedDistance/double/host` | 3.90 ms | 3.83 ms | -1.8% | [-3.8%, +0.2%] | - | ~ | tape/fused 4.26x |
| `Fused/drilled-mesh/signedDistance/double/host` | 53.4 ms | 53.2 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ | tape/fused 1.02x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 53.3 ms | 54.3 ms | +2.0% | [-0.3%, +4.3%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.5 ms | 26.2 ms | -1.3% | [-1.8%, -0.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.7 ms | 15.7 ms | -0.1% | [-1.2%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 320 ms | 319 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 231 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.6 ms | 90.6 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 82.1 ms | 81.1 ms | -1.2% | [-1.7%, -0.7%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 33.6 ms | 29.1 ms | -13.3% | [-22.7%, -1.2%] | +0.0% | faster |  |
| `MeshCSG/union-tape/frame/double/host` | 17.1 ms | 17.3 ms | +1.3% | [+0.4%, +3.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 357 ms | 359 ms | +0.7% | [+0.1%, +1.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 247 ms | 246 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 97.4 ms | 97.2 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ | tape/fused 3.70x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.0 ms | 86.9 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 48.5 ms | 48.7 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.6 ms | 48.8 ms | +0.3% | [-0.6%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.5 ms | 19.5 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.9 ms | 80.4 ms | -0.6% | [-0.7%, -0.6%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/float/host` | 50.4 ms | 49.6 ms | -1.6% | [-1.7%, -1.4%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 25.2 ms | +0.8% | [+0.6%, +1.0%] | +0.0% | ~ | mesh/tape 0.77x |
| `MeshTape/view/firstHit/float/host` | 84.0 ms | 83.6 ms | -0.4% | [-1.1%, +0.3%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.8 ms | 26.2 ms | -2.3% | [-4.8%, +0.4%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 53.6 ms | 53.8 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.4 ms | 53.0 ms | -0.8% | [-2.1%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.6 ms | 20.7 ms | +0.6% | [-1.7%, +3.0%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 87.2 ms | 87.2 ms | +0.0% | [-0.8%, +0.9%] | +0.0% | ~ | mesh/tape 0.62x |
| `MeshTape/tape/firstCrossing/double/host` | 55.0 ms | 55.2 ms | +0.5% | [-0.4%, +1.4%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 27.2 ms | 26.9 ms | -0.9% | [-2.3%, +0.4%] | +0.0% | ~ | mesh/tape 0.77x |
| `MeshTape/view/firstHit/double/host` | 90.0 ms | 95.0 ms | +5.6% | [-1.0%, +12.2%] | +0.0% | ~ | mesh/view 0.57x (was 0.60x) |
| `MeshTape/view/frame/double/host` | 29.3 ms | 29.6 ms | +1.0% | [+0.1%, +1.9%] | +0.0% | ~ | mesh/view 0.70x |
| `Profiles/nozzle-turned/signedDistance/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/double/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | - | - | - | - | - | new |  |
| `Ray/mesh/firstHit/float/host` | 48.5 ms | 48.6 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ | hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.8 ms | 45.8 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.7 ms | 40.5 ms | -0.5% | [-1.5%, +0.5%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 78.7 ms | 78.5 ms | -0.3% | [-1.3%, +0.8%] | +0.0% | ~ | triangles/polygons 0.62x |
| `Ray/mesh-polygons/intersects/float/host` | 65.3 ms | 65.4 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.25 ms | 5.22 ms | -0.5% | [-2.0%, +1.1%] | - | ~ | tape/fused 1.47x |
| `Ray/csg-tape/firstHit/float/host` | 7.74 ms | 7.68 ms | -0.9% | [-4.4%, +2.9%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.7 ms | 53.5 ms | -0.3% | [-1.0%, +0.5%] | +0.0% | ~ | hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.8 ms | 51.3 ms | -1.1% | [-2.0%, -0.2%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 45.5 ms | 45.4 ms | -0.3% | [-1.8%, +1.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 93.7 ms | 94.2 ms | +0.5% | [-11.4%, +13.8%] | +0.0% | ~ | triangles/polygons 0.57x |
| `Ray/mesh-polygons/intersects/double/host` | 73.5 ms | 73.6 ms | +0.1% | [-1.1%, +1.3%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.51 ms | 5.50 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | tape/fused 1.47x |
| `Ray/csg-tape/firstHit/double/host` | 7.96 ms | 8.05 ms | +1.2% | [+0.1%, +2.3%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.5 ms | 17.1 ms | -2.1% | [-2.2%, -1.9%] | - | ~ | marched/traced 7.02x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 121 ms | 120 ms | -0.5% | [-3.4%, +2.5%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 22.1 ms | 22.2 ms | +0.6% | [-3.2%, +4.5%] | +0.0% | ~ | marched/traced 6.64x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 145 ms | 147 ms | +1.5% | [+0.1%, +2.9%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.5 ms | 35.5 ms | +0.0% | [-1.1%, +1.1%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.7 ms | 19.1 ms | +2.2% | [+1.9%, +2.4%] | - | ~ | marched/traced 6.52x (was 6.74x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 126 ms | 125 ms | -1.2% | [-1.5%, -1.0%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.3 ms | 23.4 ms | +0.7% | [+0.3%, +1.1%] | +0.0% | ~ | marched/traced 6.39x (was 7.27x) |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 169 ms | 150 ms | -11.4% | [-18.7%, -2.8%] | +0.0% | faster |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 38.3 ms | 38.4 ms | +0.4% | [-3.2%, +4.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 49.8 ms | 50.0 ms | +0.3% | [-5.4%, +6.4%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.6 ms | 49.8 ms | +2.4% | [-0.6%, +5.5%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.45 ms | 7.66 ms | +2.7% | [+1.5%, +3.9%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.02 ms | 6.09 ms | +1.2% | [-0.1%, +2.5%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 178 ms | 178 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 161 ms | 157 ms | -2.9% | [-5.5%, -0.1%] | +0.0% | ~ | hit/crossing 1.14x (was 1.10x) |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 69.3 ms | 69.0 ms | -0.4% | [-0.7%, -0.2%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 64.9 ms | 56.6 ms | -12.7% | [-22.3%, -0.3%] | +0.0% | faster | hit/crossing 1.22x (was 1.07x) |
| `RayCrossing/mesh/firstHit/double/host` | 53.1 ms | 53.3 ms | +0.3% | [-0.5%, +1.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 53.4 ms | 53.2 ms | -0.2% | [-1.3%, +0.8%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.89 ms | 7.88 ms | -0.0% | [-0.9%, +0.9%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.29 ms | 6.28 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 201 ms | 200 ms | -0.4% | [-1.2%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 182 ms | 183 ms | +0.1% | [-4.2%, +4.6%] | +0.0% | ~ | hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 79.2 ms | 78.0 ms | -1.6% | [-4.8%, +1.8%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.8 ms | 65.3 ms | +0.7% | [-0.6%, +2.1%] | +0.0% | ~ | hit/crossing 1.19x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.2 ms | 11.2 ms | -0.4% | [-1.8%, +1.1%] | +0.0% | ~ | marched/traced 4.64x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 52.2 ms | 51.7 ms | -0.8% | [-1.6%, -0.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.03 ms | 7.97 ms | -0.8% | [-2.0%, +0.5%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 2.01 ms | 2.01 ms | -0.1% | [-1.0%, +1.8%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.86 ms | 6.75 ms | -1.6% | [-2.4%, -0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.8 ms | 11.7 ms | -1.3% | [-2.2%, -0.3%] | +0.0% | ~ | marched/traced 5.15x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 61.7 ms | 60.1 ms | -2.7% | [-3.4%, -1.9%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.97 ms | 8.93 ms | -0.5% | [-7.4%, +7.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.03 ms | 2.08 ms | +2.4% | [+0.8%, +3.9%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.09 ms | 7.14 ms | +0.7% | [-0.8%, +2.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 243 ms | 242 ms | -0.4% | [-3.8%, +3.1%] | +0.0% | ~ | marched/traced 1.39x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 339 ms | 337 ms | -0.5% | [-5.3%, +4.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 241 ms | 253 ms | +4.8% | [-2.8%, +12.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 253 ms | 255 ms | +0.7% | [-1.4%, +2.9%] | +0.0% | ~ | marched/traced 1.48x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 375 ms | 377 ms | +0.5% | [-2.6%, +3.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 251 ms | 251 ms | -0.2% | [-1.6%, +1.3%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.54 ms | 7.54 ms | +0.0% | [-4.9%, +5.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.8 ms | -0.9% | [-1.3%, -0.5%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 268 ms | 268 ms | +0.0% | [-1.5%, +1.5%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.6 ms | 12.5 ms | -0.6% | [-1.9%, +0.7%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 31.5 ms | 31.3 ms | -0.6% | [-4.7%, +3.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.5 ms | 22.0 ms | -1.9% | [-5.0%, +1.3%] | +0.0% | ~ | regions/hit 1.42x |
| `Regions/particles/region/double/host` | 7.65 ms | 7.63 ms | -0.3% | [-0.4%, -0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.5 ms | 12.4 ms | -0.7% | [-1.8%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 289 ms | 288 ms | -0.1% | [-3.8%, +3.6%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.0 ms | 13.1 ms | +0.7% | [-0.4%, +1.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 33.0 ms | 33.1 ms | +0.3% | [-5.0%, +6.0%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 24.4 ms | 23.8 ms | -2.4% | [-5.0%, +0.3%] | +0.0% | ~ | regions/hit 1.39x |
| `Render/csg/frame/float/host` | 13.4 ms | 13.3 ms | -0.5% | [-4.6%, +3.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.0 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 20.0 ms | 20.6 ms | +2.9% | [-1.1%, +7.0%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.3 ms | 13.9 ms | -2.6% | [-4.8%, -0.4%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.8 ms | -1.1% | [-1.5%, -0.7%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 21.0 ms | 21.0 ms | -0.2% | [-2.8%, +2.6%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 73.4 ms | 71.8 ms | -2.2% | [-6.0%, +1.7%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 75.4 ms | 77.5 ms | +2.9% | [-5.4%, +11.6%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 79.3 ms | 76.7 ms | -3.2% | [-10.5%, +4.9%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 297 ms | 306 ms | +3.2% | [-0.4%, +6.8%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 305 ms | 307 ms | +0.7% | [-2.3%, +3.9%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 88.1 ms | 89.1 ms | +1.1% | [-3.5%, +5.7%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 356 ms | 353 ms | -0.9% | [-5.6%, +4.0%] | +0.0% | ~ | tape/fused 0.99x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 345 ms | 349 ms | +0.9% | [+0.9%, +1.0%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 144 ms | 143 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 90.2 ms | 89.6 ms | -0.7% | [-1.4%, +0.0%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 131 ms | 135 ms | +2.5% | [-1.2%, +6.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 74.4 ms | 73.9 ms | -0.6% | [-4.3%, +3.2%] | +0.0% | ~ | surface/leaf 1.82x (was 1.76x) |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 62.5 ms | 63.4 ms | +1.4% | [-2.3%, +5.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.7 ms | 35.6 ms | +2.4% | [-3.2%, +8.2%] | +0.0% | ~ | surface/hit 1.78x |
| `SurfaceParts/boxes/closestSurface/double/host` | 148 ms | 148 ms | +0.0% | [-4.5%, +4.7%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 91.0 ms | 90.6 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ | surface/leaf 1.63x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 145 ms | 145 ms | -0.1% | [-1.3%, +6.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 84.3 ms | 81.1 ms | -3.8% | [-7.2%, -0.2%] | +0.0% | faster | surface/leaf 1.79x (was 1.72x) |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 70.1 ms | 68.8 ms | -1.8% | [-2.3%, -1.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 39.9 ms | 39.4 ms | -1.2% | [-2.5%, +0.1%] | +0.0% | ~ | surface/hit 1.75x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 12.9 ms | -0.3% | [-1.3%, +0.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.58 ms | 4.50 ms | -1.8% | [-4.5%, +1.0%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.8 ms | 24.8 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.8 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.74 ms | 1.74 ms | -0.4% | [-1.5%, +0.7%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 137 µs | 139 µs | +1.3% | [-4.4%, +7.4%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 30.0 ms | 30.0 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.66 ms | 5.66 ms | -0.1% | [-0.7%, +0.4%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.1 ms | 16.2 ms | +0.9% | [-0.1%, +1.9%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.75 ms | 6.03 ms | +26.9% | [-4.3%, +59.4%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.3 ms | 14.8 ms | +11.8% | [-0.9%, +24.4%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.63 ms | 4.60 ms | -0.5% | [-0.6%, -0.3%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.5 ms | 26.5 ms | -0.3% | [-0.6%, +0.0%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 42.0 ms | 45.7 ms | +8.8% | [-1.1%, +18.8%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 2.25 ms | 1.75 ms | -22.1% | [-36.6%, +0.4%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 274 µs | 277 µs | +1.1% | [-6.6%, +9.4%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.8 ms | 30.0 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.86 ms | 7.75 ms | -1.4% | [-2.3%, -0.5%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.4 ms | 16.3 ms | -0.4% | [-2.1%, +1.3%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.69 ms | 7.67 ms | -0.3% | [-2.7%, +2.1%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 42.3 ms | 42.0 ms | -0.9% | [-1.5%, -0.2%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 220 ms | 217 ms | -1.3% | [-2.3%, -0.4%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 44.4 ms | 42.8 ms | -3.6% | [-6.0%, -1.1%] | +0.0% | faster |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 214 ms | 215 ms | +0.2% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.73 ms | 7.78 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.4 ms | 12.4 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 411 µs | 414 µs | +0.6% | [-1.0%, +2.2%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 1.13 ms | 924 µs | -18.3% | [-30.6%, -0.7%] | +0.0% | faster |  |
| `Weld/blocks/regionChanges/float/host` | 3.80 ms | 3.81 ms | +0.3% | [-0.8%, +1.3%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.27 ms | 8.27 ms | +0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.2 ms | 13.2 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 425 µs | 420 µs | -1.1% | [-2.0%, -0.3%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 952 µs | 955 µs | +0.4% | [-0.4%, +1.3%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.08 ms | 4.07 ms | -0.1% | [-1.2%, +1.1%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1049.3 s → 911.2 s (-13.2%), the largest peak 1620 MB → 1621 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 9.9 s | -0.6% | 606 MB | 619 MB | +2.0% | ~ |
| `BVHRefit` | 4.5 s | 4.4 s | -3.1% | 518 MB | 521 MB | +0.5% | ~ |
| `BVHUnion` | 19.8 s | 20.1 s | +1.5% | 964 MB | 967 MB | +0.3% | ~ |
| `BVHUnionMixed` | 7.9 s | 7.8 s | -0.6% | 585 MB | 605 MB | +3.4% | ~ |
| `ClosestPrimitive` | 33.2 s | 32.5 s | -2.0% | 1314 MB | 1316 MB | +0.1% | ~ |
| `ClosestSurface` | 30.3 s | 30.4 s | +0.2% | 1340 MB | 1322 MB | -1.3% | ~ |
| `ConnectedComponents` | 16.8 s | 16.9 s | +0.5% | 879 MB | 908 MB | +3.3% | ~ |
| `Domain` | 19.6 s | 19.8 s | +1.2% | 1024 MB | 1022 MB | -0.3% | ~ |
| `DomainObject` | 17.9 s | 17.5 s | -2.2% | 914 MB | 931 MB | +1.9% | ~ |
| `EBGrid` | 15.3 s | 15.0 s | -2.1% | 824 MB | 827 MB | +0.3% | ~ |
| `Fused` | 26.6 s | 27.2 s | +2.3% | 1274 MB | 1294 MB | +1.6% | ~ |
| `LaunchTuning` | 42.9 s | 42.1 s | -2.0% | 1320 MB | 1326 MB | +0.4% | ~ |
| `Mesh` | 16.5 s | 16.2 s | -1.7% | 827 MB | 830 MB | +0.4% | ~ |
| `MeshCSG` | 49.8 s | 44.5 s | -10.5% | 1320 MB | 1332 MB | +0.9% | ~ |
| `MeshClosestPoint` | 15.0 s | 14.4 s | -3.7% | 825 MB | 829 MB | +0.4% | ~ |
| `MeshIngest` | 7.6 s | 7.2 s | -5.0% | 620 MB | 586 MB | -5.5% | ~ |
| `MeshReconcile` | 7.0 s | 7.2 s | +2.7% | 626 MB | 589 MB | -5.9% | ~ |
| `MeshTape` | 56.0 s | 47.5 s | -15.1% | 1353 MB | 1365 MB | +0.9% | ~ |
| `PointCloud` | 7.5 s | 7.9 s | +5.7% | 588 MB | 609 MB | +3.6% | ~ |
| `PointCloudBVHBuild` | 3.9 s | 4.3 s | +10.1% | 482 MB | 486 MB | +0.7% | ~ |
| `PointCloudHashGridBuild` | 3.5 s | 3.7 s | +6.8% | 457 MB | 460 MB | +0.6% | ~ |
| `Profiles` | - | 5.2 s | | - | 514 MB | | new |
| `QueryOrder` | 11.5 s | 12.0 s | +4.7% | 733 MB | 737 MB | +0.5% | ~ |
| `Ray` | 51.4 s | 40.5 s | -21.2% | 1327 MB | 1336 MB | +0.7% | ~ |
| `RayCSG` | 51.7 s | 36.8 s | -28.8% | 1259 MB | 1267 MB | +0.6% | ~ |
| `RayCrossing` | 61.6 s | 50.4 s | -18.1% | 1470 MB | 1509 MB | +2.6% | ~ |
| `RayParticles` | 69.3 s | 54.6 s | -21.1% | 1490 MB | 1523 MB | +2.2% | ~ |
| `RayShell` | 52.7 s | 41.9 s | -20.5% | 1315 MB | 1318 MB | +0.2% | ~ |
| `Regions` | 45.0 s | 33.2 s | -26.2% | 1263 MB | 1285 MB | +1.8% | ~ |
| `Render` | 50.5 s | 40.7 s | -19.5% | 1318 MB | 1322 MB | +0.3% | ~ |
| `RenderSection` | 42.8 s | 33.1 s | -22.8% | 1231 MB | 1244 MB | +1.0% | ~ |
| `ShapeFamilies` | 11.2 s | 9.0 s | -19.2% | 585 MB | 587 MB | +0.3% | ~ |
| `Shapes` | 9.4 s | 9.1 s | -3.5% | 585 MB | 588 MB | +0.5% | ~ |
| `SphereCloudBVH` | 5.2 s | 5.0 s | -4.0% | 534 MB | 538 MB | +0.7% | ~ |
| `SphereCloudRays` | 38.2 s | 31.9 s | -16.4% | 1228 MB | 1280 MB | +4.2% | ~ |
| `SphereContacts` | 4.8 s | 4.5 s | -7.9% | 501 MB | 504 MB | +0.8% | ~ |
| `SurfaceParts` | 54.9 s | 45.9 s | -16.4% | 1620 MB | 1621 MB | +0.1% | ~ |
| `Tape` | 20.4 s | 18.7 s | -8.3% | 963 MB | 987 MB | +2.5% | ~ |
| `TapeBVHUnion` | 18.7 s | 17.0 s | -9.2% | 849 MB | 871 MB | +2.5% | ~ |
| `Weld` | 38.6 s | 30.2 s | -21.6% | 1239 MB | 1258 MB | +1.5% | ~ |
| **all, in both** | 1049.3 s | 911.2 s | -13.2% | 1620 MB | 1621 MB | +0.1% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (3 cases): MeshCSG/union-tape/frame/double/host, RayParticles/armadillo/step/float/host, SurfaceParts/mesh-groups/closestSurface/double/host

These probes compiled to the same code on both sides and were not run (170 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/Profiles/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: red
base: db8db8d0
base-fingerprint: 0171d39930bf9f60146eed9c68a0211762667f49
head: ea3fcc13
head-fingerprint: d756967083623757a9bc9b2f8484b33309dbdf0f
cases: 294
rounds: 2
reps: 3
date: 2026-12-03
-->

## Device comparison (CUDA): red

**Accepted:** #1 (the float cases: tape, Regions, Weld, ClosestPrimitive): "the #1. regression is accepted as a side-effect of the feature". #2 (LaunchTuning/csg-tape/firstHit-b128-r0/double): "accept as documented risk and the default launches are flat".

`ea3fcc13` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-03.

**VERDICT: MAJOR regression in 5 cases; do not merge until it is fixed or accepted (see Flagged above)**

Performance comparison: 5 major, 14 minor, 13 faster, 0 differ, 0 lost, 294 cases

- base: db8db8d0 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: ea3fcc13 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 318 µs | 351 µs | +10.4% | [+9.9%, +11.5%] | - | **MAJOR** | device 10.4x faster than the host (was 11.5x) |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.42 ms | 1.45 ms | +1.8% | [-2.7%, +6.2%] | - | ~ | device 5.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 57.7 ms | 55.3 ms | -4.2% | [-8.3%, +0.2%] | - | ~ | device 3.6x faster than the host (was 3.4x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.08 ms | 1.09 ms | +0.7% | [+0.4%, +1.1%] | - | ~ | device 3.5x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 4.50 ms | 4.50 ms | -0.0% | [-0.9%, +0.8%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 524 ms | 518 ms | -1.1% | [-2.7%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 18.9 ms | 19.0 ms | +0.3% | [-6.2%, +7.4%] | - | ~ | device 4.4x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 7.03 ms | 6.98 ms | -0.8% | [-0.9%, -0.6%] | - | ~ | device 5.6x faster than the host; surface/leaf 2.72x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 14.8 ms | 15.0 ms | +1.3% | [-7.7%, +11.3%] | - | ~ | device 8.3x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.20 ms | 6.22 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.41x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 126 ms | 126 ms | +0.0% | [-1.7%, +1.7%] | - | ~ | device 0.6x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 49.3 ms | 49.3 ms | +0.0% | [-2.5%, +2.6%] | - | ~ | device 0.9x faster than the host; surface/leaf 2.56x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 59.6 ms | 59.5 ms | -0.1% | [-3.6%, +3.5%] | - | ~ | device 2.2x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 23.2 ms | 23.2 ms | -0.0% | [-4.0%, +4.1%] | - | ~ | device 2.8x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 3.46 ms | 3.71 ms | +7.3% | [-8.2%, +25.4%] | - | ~ | device 3.8x faster than the host (was 4.1x) |
| `Domain/particles/labelAt/float/hostdevice` | 2.88 ms | 2.69 ms | -6.8% | [-15.5%, +2.6%] | - | ~ | device 2.7x faster than the host (was 2.5x) |
| `Domain/particles/surfaceGroups/float/hostdevice` | 108 µs | 110 µs | +1.2% | [-4.3%, +6.9%] | - | ~ | device 13.5x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.82 ms | 7.24 ms | -7.4% | [-8.3%, -6.5%] | - | faster | device 2.0x faster than the host (was 1.8x) |
| `Domain/particles/labelAt/double/hostdevice` | 3.58 ms | 3.72 ms | +4.0% | [-0.6%, +8.8%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 116 µs | 115 µs | -0.9% | [-2.9%, +1.2%] | - | ~ | device 13.1x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.6 ms | 12.1 ms | -3.5% | [-4.0%, -3.0%] | - | faster | device 3.7x faster than the host (was 3.6x) |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 9.76 ms | 9.26 ms | -5.2% | [-5.4%, -5.0%] | - | faster | device 2.5x faster than the host (was 2.4x) |
| `DomainObject/partsOwn/labels/float/hostdevice` | 300 µs | 257 µs | -14.4% | [-23.0%, -3.7%] | - | faster | device 2.5x faster than the host (was 2.2x); whole/own 47.16x (was 41.82x) |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 178 µs | 165 µs | -7.2% | [-10.8%, -3.4%] | - | faster | device 2.1x faster than the host (was 1.9x); whole/own 55.94x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.5 ms | 19.8 ms | +1.7% | [-2.9%, +6.3%] | - | ~ | device 2.4x faster than the host (was 2.7x) |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.1 ms | 11.6 ms | +4.0% | [+3.3%, +4.9%] | - | minor | device 2.1x faster than the host (was 2.2x) |
| `DomainObject/partsOwn/labels/double/hostdevice` | 366 µs | 368 µs | +0.4% | [-0.5%, +1.3%] | - | ~ | device 1.9x faster than the host (was 1.8x); whole/own 53.79x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 283 µs | 211 µs | -25.4% | [-40.4%, -1.9%] | - | faster | device 1.8x faster than the host (was 1.4x); whole/own 54.89x (was 39.36x) |
| `Fused/csg/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | +0.0% | [-0.9%, +1.0%] | - | ~ | device 24.5x faster than the host (was 23.5x); tape/fused 4.40x |
| `Fused/smooth/signedDistance/float/hostdevice` | 47.7 µs | 52.0 µs | +9.1% | [-0.5%, +18.6%] | - | ~ | device 41.9x faster than the host (was 45.3x); tape/fused 6.78x (was 7.30x) |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.6 µs | 47.9 µs | +0.6% | [+0.2%, +1.1%] | - | ~ | device 8.9x faster than the host (was 9.8x); tape/fused 10.64x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.7 ms | 17.7 ms | +0.0% | [-1.6%, +1.8%] | - | ~ | device 6.6x faster than the host; tape/fused 1.68x (was 1.78x) |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.5 ms | 29.7 ms | -5.6% | [-10.8%, -0.4%] | - | faster | device 4.0x faster than the host (was 4.2x) |
| `Fused/csg/signedDistance/double/hostdevice` | 665 µs | 665 µs | +0.0% | [-1.4%, +1.5%] | - | ~ | device 1.9x faster than the host; tape/fused 1.29x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.0%, +9.5%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 1.92 ms | 1.92 ms | +0.1% | [-17.3%, +21.0%] | - | ~ | device 0.6x faster than the host; tape/fused 1.11x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 262 ms | 261 ms | -0.2% | [-1.8%, +1.5%] | - | ~ | device 0.5x faster than the host; tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 261 ms | 261 ms | -0.1% | [-1.4%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 7.40 ms | 7.33 ms | -0.9% | [-4.4%, +2.6%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.35 ms | 8.41 ms | +0.7% | [-1.1%, +2.6%] | +0.0% | ~ | device 12.8x faster than the host (was 11.7x); default/this 0.87x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.25 ms | 8.20 ms | -0.6% | [-1.5%, +0.2%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.89x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.22 ms | 8.22 ms | -0.1% | [-1.5%, +1.4%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.89x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 689 µs | 690 µs | +0.2% | [-0.1%, +2.2%] | +0.0% | ~ | device 3.7x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.75 ms | 1.80 ms | +2.7% | [+2.6%, +3.0%] | +0.0% | ~ | device 1.4x faster than the host (was 1.5x); default/this 0.38x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.10 ms | 1.03 ms | -5.9% | [-8.8%, -2.9%] | +0.0% | faster | device 2.5x faster than the host (was 2.4x); default/this 0.67x (was 0.63x) |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 809 µs | 808 µs | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ | device 3.2x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 728 µs | 737 µs | +1.2% | [+0.1%, +2.3%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 817 µs | 821 µs | +0.5% | [-1.5%, +2.5%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 734 µs | 741 µs | +0.8% | [+0.3%, +1.4%] | +0.0% | ~ | device 12.0x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 728 µs | 731 µs | +0.3% | [-1.6%, +2.3%] | +0.0% | ~ | device 11.9x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 141 ms | 137 ms | -2.8% | [-4.2%, -1.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 137 ms | 138 ms | +0.3% | [-1.5%, +2.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x (was 1.03x) |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 136 ms | 139 ms | +2.3% | [+1.2%, +3.4%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.98x (was 1.04x) |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 138 ms | 137 ms | -1.3% | [-1.9%, -0.8%] | +0.0% | ~ | device 0.7x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.25 ms | 1.25 ms | -0.0% | [-2.2%, +2.3%] | +0.0% | ~ | device 2.1x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 1.44 ms | 2.79 ms | +93.3% | [+92.9%, +108.2%] | +0.0% | **MAJOR** | device 1.0x faster than the host (was 1.8x); default/this 0.45x (was 0.86x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.91 ms | 1.94 ms | +1.8% | [-2.0%, +5.9%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.64x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.50 ms | 1.53 ms | +2.3% | [-0.4%, +5.1%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.82x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.00 ms | 7.26 ms | +3.7% | [-0.1%, +7.9%] | +0.0% | ~ | device 1.2x faster than the host (was 1.3x) |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.31 ms | 7.31 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x (was 0.96x) |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.24 ms | 7.25 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x (was 0.97x) |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.31 ms | 7.30 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x (was 0.96x) |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.04 ms | -1.1% | [-1.6%, -0.6%] | - | ~ | device 5.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.45 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.22 ms | 6.29 ms | +1.1% | [+0.9%, +1.3%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 59.7 ms | 58.0 ms | -2.8% | [-12.5%, +8.1%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 84.6 ms | 84.7 ms | +0.1% | [-1.1%, +1.3%] | - | ~ | device 2.8x faster than the host (was 2.5x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 224 ms | 224 ms | +0.3% | [-0.3%, +1.0%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 22.5 ms | 22.7 ms | +0.7% | [-17.0%, +22.4%] | - | ~ | device 2.2x faster than the host; tape/fused 2.56x (was 2.65x) |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 22.7 ms | 23.0 ms | +1.3% | [+0.2%, +2.4%] | - | ~ | device 2.5x faster than the host; tape/fused 3.68x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 56.1 ms | 55.9 ms | -0.4% | [-1.9%, +1.0%] | - | ~ | device 4.5x faster than the host; tape/fused 4.02x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 18.5 ms | -3.7% | [-22.8%, +21.0%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 32.0 ms | 32.5 ms | +1.6% | [-0.1%, +3.4%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.5 ms | 41.7 ms | +0.6% | [-6.1%, +10.1%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 549 ms | 530 ms | -3.3% | [-11.0%, +5.1%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 863 ms | 853 ms | -1.2% | [-1.3%, -1.1%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.96 s | 1.96 s | +0.1% | [-2.5%, +2.7%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 170 ms | 173 ms | +1.4% | [-1.3%, +4.1%] | - | ~ | device 0.3x faster than the host; tape/fused 3.07x (was 3.22x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 292 ms | 289 ms | -1.1% | [-2.5%, +0.3%] | - | ~ | device 0.2x faster than the host; tape/fused 2.95x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 540 ms | 538 ms | -0.4% | [-1.6%, +0.7%] | - | ~ | device 0.5x faster than the host; tape/fused 3.65x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.17 ms | 1.16 ms | -0.9% | [-1.1%, -0.7%] | - | ~ | device 17.8x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.31 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 15.8x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.15 ms | 2.12 ms | -1.4% | [-2.1%, -0.6%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.54 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 10.1x faster than the host; mesh/tape 0.33x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.78 ms | 2.77 ms | -0.3% | [-0.4%, -0.3%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.49 ms | 4.52 ms | +0.6% | [+0.5%, +0.7%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.75 ms | 3.78 ms | +0.7% | [+0.3%, +1.1%] | - | ~ | device 9.6x faster than the host; mesh/view 0.31x |
| `MeshTape/view/frame/float/hostdevice` | 5.76 ms | 5.78 ms | +0.5% | [-0.1%, +1.1%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.3 ms | 30.4 ms | +0.3% | [-0.5%, +1.1%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 24.9 ms | 25.0 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 0.9x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 21.3 ms | 21.3 ms | +0.1% | [-1.0%, +1.1%] | - | ~ | device 0.8x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 35.9 ms | 36.0 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 1.0x faster than the host; mesh/tape 0.84x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 25.1 ms | 25.2 ms | +0.2% | [+0.0%, +0.5%] | - | ~ | device 0.9x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 27.6 ms | 27.4 ms | -0.6% | [-1.1%, -0.0%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 35.8 ms | 35.8 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 1.0x faster than the host; mesh/view 0.85x |
| `MeshTape/view/frame/double/hostdevice` | 29.9 ms | 29.8 ms | -0.3% | [-0.9%, +0.2%] | - | ~ | device 0.8x faster than the host; mesh/view 0.72x |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | - | - | - | - | - | new |  |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 598 µs | 602 µs | +0.7% | [+0.1%, +1.4%] | - | ~ | device 20.2x faster than the host; hand/api 1.10x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.16 ms | 1.16 ms | -0.4% | [-0.4%, -0.3%] | - | ~ | device 17.3x faster than the host; hand/api 1.07x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 653 µs | 660 µs | +1.1% | [+0.8%, +1.3%] | - | ~ | device 17.2x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.23 ms | 1.24 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 15.5x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 630 µs | 619 µs | -1.7% | [-2.7%, -0.7%] | - | ~ | device 15.9x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.15 ms | 1.16 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 14.5x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.19 ms | +0.4% | [+0.0%, +0.7%] | - | ~ | device 11.9x faster than the host; triangles/polygons 0.50x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.48 ms | 2.49 ms | +0.5% | [+0.0%, +0.9%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.46x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | -0.4% | [-1.0%, +0.1%] | - | ~ | device 11.8x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.19 ms | 2.18 ms | -0.1% | [-0.7%, +0.6%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 599 µs | 631 µs | +5.3% | [-2.4%, +6.0%] | - | ~ | device 2.4x faster than the host (was 2.5x); tape/fused 1.13x (was 1.22x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 701 µs | 736 µs | +4.9% | [-0.4%, +10.8%] | - | ~ | device 2.5x faster than the host (was 2.6x); tape/fused 1.19x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 729 µs | 713 µs | -2.2% | [-4.2%, -0.2%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 841 µs | 874 µs | +3.9% | [+3.4%, +4.2%] | - | minor | device 3.4x faster than the host (was 3.5x) |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.1 ms | 18.7 ms | +3.5% | [-0.4%, +7.6%] | - | ~ | device 0.7x faster than the host (was 0.7x); hand/api 0.80x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 26.5 ms | 28.1 ms | +5.8% | [-0.2%, +12.7%] | - | ~ | device 0.7x faster than the host (was 0.8x); hand/api 0.95x (was 0.91x) |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 14.9 ms | 14.9 ms | +0.5% | [-0.3%, +1.4%] | - | ~ | device 0.8x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 24.1 ms | 26.6 ms | +10.4% | [-1.1%, +22.1%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `Ray/mesh/intersects-morton/double/hostdevice` | 13.0 ms | 13.1 ms | +1.0% | [+0.2%, +1.7%] | - | ~ | device 0.8x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 23.7 ms | 23.7 ms | -0.1% | [-16.7%, +19.9%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 14.2 ms | 14.2 ms | +0.5% | [+0.0%, +1.0%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.31x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 21.0 ms | 21.1 ms | +0.5% | [+0.2%, +0.7%] | - | ~ | device 1.2x faster than the host; triangles/polygons 1.33x (was 1.26x) |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 12.6 ms | 12.3 ms | -2.6% | [-3.6%, -1.6%] | - | ~ | device 1.0x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 19.0 ms | 18.9 ms | -0.2% | [-0.9%, +0.4%] | - | ~ | device 1.2x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.03 ms | 1.03 ms | +0.2% | [-0.3%, +0.8%] | - | ~ | device 1.5x faster than the host; tape/fused 1.20x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 1.95 ms | 1.97 ms | +0.7% | [+0.6%, +0.9%] | - | ~ | device 1.0x faster than the host; tape/fused 1.07x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.24 ms | 1.24 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | device 2.2x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.09 ms | 2.11 ms | +0.8% | [-0.2%, +1.9%] | - | ~ | device 1.5x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.45 ms | 2.48 ms | +1.4% | [+0.1%, +2.8%] | - | ~ | device 3.1x faster than the host; marched/traced 3.32x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.91 ms | 2.93 ms | +0.5% | [-1.7%, +2.8%] | - | ~ | device 2.7x faster than the host; marched/traced 4.37x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.22 ms | 8.24 ms | +0.2% | [-17.3%, +21.4%] | - | ~ | device 4.6x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 12.7 ms | 12.8 ms | +0.5% | [-15.3%, +19.2%] | - | ~ | device 3.4x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.29 ms | 2.28 ms | -0.4% | [-1.3%, +0.5%] | - | ~ | device 3.8x faster than the host; marched/traced 12.26x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 5.55 ms | 5.76 ms | +3.7% | [+2.2%, +5.2%] | - | minor | device 2.7x faster than the host (was 2.8x); marched/traced 8.93x (was 9.32x) |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 27.9 ms | 27.9 ms | +0.1% | [-6.3%, +6.8%] | - | ~ | device 2.4x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 51.8 ms | 51.4 ms | -0.7% | [-1.5%, +0.2%] | - | ~ | device 2.2x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.33 ms | 5.52 ms | +3.6% | [+0.4%, +7.1%] | - | minor | device 2.9x faster than the host (was 3.0x) |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 8.96 ms | 9.24 ms | +3.2% | [+1.3%, +5.4%] | - | minor | device 3.1x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 5.31 ms | 5.39 ms | +1.5% | [+0.7%, +2.2%] | - | ~ | device 1.3x faster than the host (was 1.3x); marched/traced 26.18x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 9.74 ms | 8.89 ms | -8.8% | [-16.5%, +0.4%] | - | ~ | device 0.8x faster than the host (was 0.8x); marched/traced 27.19x (was 24.69x) |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 141 ms | 141 ms | +0.0% | [-0.9%, +1.0%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 241 ms | 242 ms | +0.4% | [+0.2%, +0.7%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.37 ms | 4.46 ms | +2.2% | [+1.2%, +3.2%] | - | ~ | device 1.9x faster than the host; marched/traced 21.28x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 11.4 ms | 11.5 ms | +0.8% | [+0.4%, +1.2%] | - | ~ | device 1.3x faster than the host; marched/traced 17.61x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 95.1 ms | 95.0 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 203 ms | 203 ms | -0.3% | [-1.2%, +0.7%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 16.1 ms | 16.1 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 22.6 ms | 22.6 ms | +0.2% | [-1.0%, +1.3%] | - | ~ | device 1.2x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 597 µs | 603 µs | +1.0% | [-0.0%, +2.0%] | - | ~ | device 20.2x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.17 ms | 1.17 ms | -0.4% | [-1.0%, +0.2%] | - | ~ | device 17.1x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 702 µs | 710 µs | +1.1% | [+0.2%, +1.9%] | - | ~ | device 17.1x faster than the host; hit/crossing 0.85x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.32 ms | 1.31 ms | -0.6% | [-1.4%, +0.1%] | - | ~ | device 15.2x faster than the host; hit/crossing 0.89x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 683 µs | 707 µs | +3.5% | [+3.1%, +5.4%] | - | minor | device 3.6x faster than the host (was 3.7x) |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 838 µs | 866 µs | +3.3% | [+2.8%, +3.7%] | - | minor | device 3.5x faster than the host (was 3.6x) |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 677 µs | 621 µs | -8.3% | [-16.6%, +1.4%] | - | ~ | device 3.2x faster than the host (was 2.9x); hit/crossing 1.14x (was 1.01x) |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 671 µs | 659 µs | -1.7% | [-4.8%, +1.5%] | - | ~ | device 3.5x faster than the host; hit/crossing 1.31x (was 1.25x) |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.78 ms | 4.79 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 10.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.4 ms | +0.6% | [+0.6%, +0.7%] | - | ~ | device 6.8x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.21 ms | 4.21 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 10.0x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.16 ms | 9.14 ms | -0.2% | [-0.8%, +0.3%] | - | ~ | device 6.8x faster than the host; hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 50.6 ms | 53.3 ms | +5.3% | [-3.5%, +14.3%] | - | ~ | device 3.3x faster than the host (was 3.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 75.2 ms | 75.1 ms | -0.1% | [-1.0%, +0.7%] | - | ~ | device 2.5x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 43.2 ms | 40.9 ms | -5.4% | [-7.3%, -3.3%] | - | faster | device 3.5x faster than the host (was 3.4x); hit/crossing 1.30x (was 1.17x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 57.9 ms | 57.7 ms | -0.3% | [-0.8%, +0.1%] | - | ~ | device 3.3x faster than the host (was 3.0x); hit/crossing 1.30x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 15.3 ms | 15.4 ms | +0.4% | [+0.2%, +0.7%] | - | ~ | device 0.8x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 27.6 ms | 27.5 ms | -0.4% | [-17.7%, +20.7%] | - | ~ | device 0.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 15.5 ms | 15.5 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 0.8x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 24.9 ms | 24.9 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 0.8x faster than the host; hit/crossing 1.11x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.24 ms | 1.24 ms | +0.1% | [-1.6%, +1.8%] | - | ~ | device 2.1x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.09 ms | 2.10 ms | +0.6% | [+0.2%, +0.9%] | - | ~ | device 1.5x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.03 ms | 1.03 ms | +0.5% | [-2.1%, +3.2%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.20x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.08 ms | 1.10 ms | +2.2% | [-2.3%, +6.7%] | - | ~ | device 2.2x faster than the host (was 2.3x); hit/crossing 1.90x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 56.7 ms | 56.7 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 0.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 109 ms | 109 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 51.5 ms | 51.3 ms | -0.3% | [-0.5%, -0.2%] | - | ~ | device 0.8x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 99.1 ms | 99.5 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 0.6x faster than the host; hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 462 ms | 459 ms | -0.5% | [-4.8%, +3.8%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 711 ms | 715 ms | +0.5% | [-0.0%, +1.0%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 383 ms | 390 ms | +1.8% | [-3.7%, +4.2%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.18x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 533 ms | 532 ms | -0.2% | [-3.3%, +3.0%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.34x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.66 ms | 3.70 ms | +1.0% | [-3.7%, +5.8%] | - | ~ | device 1.1x faster than the host; marched/traced 3.26x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.79 ms | 4.78 ms | -0.4% | [-1.1%, +0.4%] | - | ~ | device 0.9x faster than the host; marched/traced 5.56x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.0 ms | -0.9% | [-1.7%, -0.1%] | - | ~ | device 4.0x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.8 ms | 26.6 ms | -0.8% | [-1.3%, -0.3%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.25 ms | 1.26 ms | +0.7% | [-1.2%, +2.6%] | - | ~ | device 2.4x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.84 ms | -0.1% | [-1.0%, +0.8%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 101 µs | 100 µs | -0.1% | [-5.0%, +5.1%] | - | ~ | device 14.8x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 155 µs | 154 µs | -0.2% | [-1.5%, +1.2%] | - | ~ | device 10.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 801 µs | 821 µs | +2.5% | [+2.3%, +2.8%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 941 µs | 962 µs | +2.2% | [+2.1%, +2.4%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.0 ms | 34.5 ms | -1.5% | [-5.8%, +3.0%] | - | ~ | device 0.1x faster than the host; marched/traced 3.34x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.5 ms | 36.4 ms | -0.0% | [-1.4%, +1.4%] | - | ~ | device 0.1x faster than the host; marched/traced 6.05x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 114 ms | 115 ms | +1.2% | [-12.3%, +17.3%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 221 ms | 220 ms | -0.3% | [-9.7%, +10.0%] | - | ~ | device 0.3x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 17.3 ms | 17.6 ms | +1.7% | [-1.6%, +5.1%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.8 ms | 21.8 ms | +0.1% | [-0.6%, +0.8%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.16 ms | 1.10 ms | -4.9% | [-8.2%, -1.7%] | - | faster | device 1.4x faster than the host (was 1.3x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.53 ms | 2.53 ms | +0.1% | [-1.9%, +2.3%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.99 ms | +0.3% | [+0.2%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.72 ms | 6.50 ms | -3.3% | [-6.7%, +0.2%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 22.5 ms | 22.1 ms | -1.5% | [-8.5%, +6.2%] | - | ~ | device 2.2x faster than the host; marched/traced 2.64x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 25.9 ms | 25.9 ms | +0.4% | [-16.5%, +20.5%] | - | ~ | device 2.1x faster than the host; marched/traced 3.84x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 58.6 ms | 58.4 ms | -0.3% | [-13.9%, +15.4%] | - | ~ | device 4.3x faster than the host (was 3.8x) |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 100 ms | 99.6 ms | -0.8% | [-12.0%, +11.9%] | - | ~ | device 2.5x faster than the host (was 2.4x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 12.6 ms | 12.6 ms | -0.0% | [-17.3%, +20.8%] | - | ~ | device 4.0x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.3 ms | -0.4% | [-1.0%, +0.3%] | - | ~ | device 3.2x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 305 ms | 293 ms | -4.0% | [-10.4%, +3.1%] | - | ~ | device 0.2x faster than the host (was 0.2x); marched/traced 1.90x (was 1.84x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 352 ms | 344 ms | -2.3% | [-6.9%, +2.6%] | - | ~ | device 0.2x faster than the host; marched/traced 2.88x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 561 ms | 556 ms | -1.0% | [-3.3%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 990 ms | 992 ms | +0.1% | [-1.7%, +2.0%] | - | ~ | device 0.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 171 ms | 177 ms | +3.1% | [-8.8%, +16.0%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 226 ms | 227 ms | +0.4% | [-7.8%, +9.7%] | - | ~ | device 0.3x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.71 ms | 2.55 ms | -6.0% | [-18.2%, +7.5%] | - | ~ | device 3.0x faster than the host (was 2.8x) |
| `Regions/particles/regionDistances/float/hostdevice` | 3.05 ms | 3.41 ms | +11.7% | [-5.3%, +31.9%] | - | ~ | device 3.9x faster than the host (was 4.4x) |
| `Regions/particles/regionByRegion/float/hostdevice` | 78.5 ms | 89.9 ms | +14.5% | [+13.7%, +15.1%] | - | **MAJOR** | device 3.3x faster than the host (was 3.8x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.12 ms | 3.40 ms | +9.1% | [-7.3%, +28.7%] | - | ~ | device 4.2x faster than the host (was 4.4x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 6.84 ms | 7.38 ms | +7.9% | [+7.9%, +8.2%] | - | minor | device 3.4x faster than the host (was 3.7x) |
| `Regions/assembly/firstHit/float/hostdevice` | 5.52 ms | 5.72 ms | +3.5% | [+3.3%, +3.6%] | - | minor | device 3.1x faster than the host (was 3.2x); regions/hit 1.29x (was 1.24x) |
| `Regions/particles/region/double/hostdevice` | 3.75 ms | 3.65 ms | -2.6% | [-5.4%, +0.3%] | - | ~ | device 2.1x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.94 ms | 5.92 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 125 ms | 132 ms | +5.6% | [+4.9%, +6.7%] | - | minor | device 2.3x faster than the host (was 2.4x); one-pass/each 0.04x (was 0.05x) |
| `Regions/particles/domainLabels/double/hostdevice` | 5.71 ms | 5.56 ms | -2.6% | [-15.2%, +11.7%] | - | ~ | device 2.5x faster than the host (was 2.4x) |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 14.9 ms | 15.2 ms | +2.3% | [-7.9%, +13.9%] | - | ~ | device 1.6x faster than the host (was 1.7x) |
| `Regions/assembly/firstHit/double/hostdevice` | 12.5 ms | 12.5 ms | +0.4% | [-6.2%, +7.4%] | - | ~ | device 1.4x faster than the host; regions/hit 1.21x |
| `Render/csg/frame/float/hostdevice` | 2.47 ms | 2.54 ms | +2.9% | [+2.8%, +3.1%] | - | ~ | device 2.8x faster than the host (was 2.9x) |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.45 ms | 2.53 ms | +3.1% | [+2.8%, +3.4%] | - | minor | device 2.8x faster than the host (was 2.9x) |
| `Render/mesh/frame/float/hostdevice` | 1.98 ms | 1.98 ms | +0.2% | [-15.7%, +19.0%] | - | ~ | device 8.6x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.34 ms | 5.36 ms | +0.2% | [-11.2%, +13.2%] | - | ~ | device 1.5x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.34 ms | 5.37 ms | +0.5% | [-11.2%, +13.9%] | - | ~ | device 1.5x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 23.4 ms | 23.6 ms | +0.9% | [-16.9%, +22.7%] | - | ~ | device 0.8x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 15.2 ms | 15.8 ms | +4.5% | [-3.2%, +13.0%] | - | ~ | device 2.5x faster than the host (was 2.6x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 32.3 ms | 33.7 ms | +4.2% | [-3.1%, +12.1%] | - | ~ | device 1.1x faster than the host (was 1.2x) |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.83 ms | 2.83 ms | +0.1% | [-11.9%, +13.8%] | +0.0% | ~ | device 7.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.64 ms | 4.67 ms | +0.6% | [-2.2%, +3.6%] | +0.0% | ~ | device 5.2x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.8 ms | 16.7 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ | device 5.1x faster than the host; tape/fused 1.35x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.3 ms | 24.2 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.25x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.6 ms | 22.7 ms | +0.3% | [-3.8%, +4.6%] | +0.0% | ~ | device 3.8x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.5 ms | 30.3 ms | -0.8% | [-2.2%, +0.6%] | +0.0% | ~ | device 3.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 40.6 ms | 40.4 ms | -0.4% | [-17.9%, +20.8%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 41.8 ms | 41.7 ms | -0.3% | [-18.3%, +21.6%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 116 ms | 113 ms | -2.4% | [-16.3%, +14.1%] | +0.0% | ~ | device 0.8x faster than the host (was 0.8x); tape/fused 1.06x (was 1.03x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 120 ms | 118 ms | -1.5% | [-14.1%, +13.3%] | +0.0% | ~ | device 0.9x faster than the host; tape/fused 1.09x (was 1.04x) |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 119 ms | 120 ms | +1.0% | [-11.2%, +14.8%] | +0.0% | ~ | device 0.8x faster than the host (was 0.8x) |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 125 ms | 128 ms | +2.8% | [-8.8%, +15.5%] | +0.0% | ~ | device 0.8x faster than the host (was 0.8x) |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 8.54 ms | 8.52 ms | -0.2% | [-16.8%, +19.8%] | - | ~ | device 12.4x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.42 ms | 5.90 ms | +8.9% | [-0.3%, +20.1%] | - | ~ | device 9.9x faster than the host (was 10.9x); surface/leaf 1.44x (was 1.58x) |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 97.2 ms | 94.7 ms | -2.6% | [-5.2%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 61.6 ms | 60.9 ms | -1.1% | [-7.0%, +5.1%] | - | ~ | device 3.3x faster than the host (was 3.6x); surface/leaf 1.55x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 28.9 ms | 28.6 ms | -0.9% | [-8.5%, +7.3%] | - | ~ | device 5.2x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.35 ms | 9.35 ms | +0.0% | [-12.5%, +14.3%] | - | ~ | device 7.4x faster than the host (was 8.1x); surface/hit 3.06x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 54.1 ms | -8.4% | [-16.9%, +0.1%] | - | ~ | device 2.4x faster than the host (was 2.0x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 35.6 ms | 35.6 ms | -0.0% | [-16.9%, +20.2%] | - | ~ | device 1.7x faster than the host; surface/leaf 1.52x (was 1.66x) |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 787 ms | 784 ms | -0.5% | [-1.4%, +0.5%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 530 ms | 526 ms | -0.8% | [-1.8%, +0.3%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 311 ms | 314 ms | +0.9% | [-2.4%, +4.2%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 118 ms | 119 ms | +1.4% | [-14.1%, +19.5%] | - | ~ | device 0.6x faster than the host; surface/hit 2.63x |
| `Tape/csg/signedDistance/float/hostdevice` | 211 µs | 210 µs | -0.1% | [-16.0%, +18.7%] | - | ~ | device 11.6x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 49.3 µs | 47.6 µs | -3.4% | [-6.3%, -0.2%] | - | faster | device 24.6x faster than the host (was 23.1x) |
| `Tape/smooth/signedDistance/float/hostdevice` | 348 µs | 352 µs | +1.3% | [-15.4%, +21.2%] | - | ~ | device 13.1x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.46 ms | 1.45 ms | -1.2% | [-14.4%, +14.1%] | - | ~ | device 9.8x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 71.2 µs | 71.4 µs | +0.3% | [-10.7%, +12.7%] | - | ~ | device 7.3x faster than the host (was 7.1x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 48.7 µs | 47.5 µs | -2.4% | [-4.9%, +0.4%] | - | ~ | device 5.0x faster than the host (was 5.1x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 653 µs | 654 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 10.9x faster than the host (was 10.4x) |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 11.9x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 507 µs | 509 µs | +0.4% | [+0.3%, +0.5%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.4 µs | 48.0 µs | -0.8% | [-2.1%, +0.4%] | - | ~ | device 26.8x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 859 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.64 ms | 6.65 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 194 µs | +1.5% | [+0.5%, +2.5%] | - | ~ | device 2.8x faster than the host |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.13 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.62 ms | 1.59 ms | -2.1% | [-2.7%, -1.4%] | - | ~ | device 8.2x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.79 ms | 3.81 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.50 ms | 6.51 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.7 ms | 16.6 ms | -6.6% | [-13.3%, +0.0%] | - | ~ | device 2.6x faster than the host (was 2.4x) |
| `Weld/particles/region/float/hostdevice` | 3.07 ms | 3.60 ms | +17.4% | [+16.6%, +17.9%] | - | **MAJOR** | device 2.3x faster than the host (was 2.7x) |
| `Weld/particles/regionDistances/float/hostdevice` | 3.94 ms | 4.51 ms | +14.5% | [+13.7%, +15.5%] | - | **MAJOR** | device 3.1x faster than the host (was 3.5x) |
| `Weld/blocks/region/float/hostdevice` | 199 µs | 210 µs | +5.4% | [+4.8%, +5.8%] | - | minor | device 1.8x faster than the host (was 2.0x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 895 µs | 832 µs | -6.9% | [-8.4%, -5.4%] | - | faster | device 1.1x faster than the host (was 1.0x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.19 ms | 2.22 ms | +1.5% | [+1.3%, +1.7%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/region/double/hostdevice` | 4.99 ms | 5.45 ms | +9.3% | [+9.0%, +9.8%] | - | minor | device 1.5x faster than the host (was 1.6x) |
| `Weld/particles/regionDistances/double/hostdevice` | 6.99 ms | 7.20 ms | +3.0% | [+2.2%, +3.9%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 261 µs | 270 µs | +3.3% | [+3.0%, +3.8%] | - | minor | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.29 ms | 1.25 ms | -3.0% | [-5.1%, -0.9%] | - | faster | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.48 ms | 3.48 ms | -0.0% | [-1.6%, +1.6%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5155.2 s → 5980.9 s (+16.0%), the largest peak 5393 MB → 6117 MB; 14 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.7 s | 14.0 s | +2.1% | 636 MB | 641 MB | +0.8% | ~ |
| `BVHRefit` | 7.3 s | 7.4 s | +0.6% | 538 MB | 544 MB | +1.2% | ~ |
| `BVHUnion` | 26.1 s | 26.1 s | -0.0% | 1059 MB | 1064 MB | +0.5% | ~ |
| `BVHUnionMixed` | 11.6 s | 11.6 s | -0.2% | 654 MB | 659 MB | +0.8% | ~ |
| `ClosestPrimitive` | 109.2 s | 113.1 s | +3.6% | 1548 MB | 1510 MB | -2.5% | ~ |
| `ClosestSurface` | 140.6 s | 147.9 s | +5.1% | 1424 MB | 1399 MB | -1.8% | ~ |
| `ConnectedComponents` | 22.2 s | 22.8 s | +2.7% | 1050 MB | 1068 MB | +1.8% | ~ |
| `Domain` | 54.1 s | 56.2 s | +3.9% | 1125 MB | 1112 MB | -1.1% | ~ |
| `DomainObject` | 52.6 s | 54.9 s | +4.5% | 1058 MB | 1076 MB | +1.7% | ~ |
| `EBGrid` | 20.2 s | 20.4 s | +0.9% | 784 MB | 789 MB | +0.7% | ~ |
| `Fused` | 53.0 s | 55.6 s | +4.8% | 1278 MB | 1296 MB | +1.4% | ~ |
| `LaunchTuning` | 450.8 s | 530.5 s | +17.7% | 3081 MB | 3542 MB | +15.0% | **minor** |
| `Mesh` | 22.4 s | 22.3 s | -0.3% | 841 MB | 846 MB | +0.6% | ~ |
| `MeshCSG` | 358.8 s | 411.2 s | +14.6% | 4936 MB | 5350 MB | +8.4% | **minor** |
| `MeshClosestPoint` | 20.0 s | 19.4 s | -2.7% | 794 MB | 798 MB | +0.6% | ~ |
| `MeshIngest` | 11.1 s | 11.0 s | -0.9% | 568 MB | 573 MB | +0.9% | ~ |
| `MeshReconcile` | 10.8 s | 11.1 s | +2.7% | 545 MB | 550 MB | +1.0% | ~ |
| `MeshTape` | 666.3 s | 785.2 s | +17.8% | 5393 MB | 6117 MB | +13.4% | **minor** |
| `PointCloud` | 13.0 s | 12.9 s | -0.6% | 597 MB | 602 MB | +0.8% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.6 s | -2.6% | 538 MB | 544 MB | +1.2% | ~ |
| `PointCloudHashGridBuild` | 6.7 s | 6.9 s | +3.3% | 538 MB | 544 MB | +1.2% | ~ |
| `Profiles` | - | 11.4 s | | - | 544 MB | | new |
| `QueryOrder` | 16.5 s | 16.7 s | +1.5% | 725 MB | 730 MB | +0.7% | ~ |
| `Ray` | 166.2 s | 190.3 s | +14.5% | 3004 MB | 3454 MB | +15.0% | **minor** |
| `RayCSG` | 195.8 s | 221.2 s | +13.0% | 3266 MB | 3641 MB | +11.5% | **minor** |
| `RayCrossing` | 388.8 s | 462.0 s | +18.8% | 3256 MB | 3722 MB | +14.3% | **minor** |
| `RayParticles` | 415.0 s | 529.0 s | +27.5% | 4711 MB | 5252 MB | +11.5% | **MAJOR** |
| `RayShell` | 239.5 s | 323.3 s | +35.0% | 4478 MB | 5015 MB | +12.0% | **MAJOR** |
| `Regions` | 317.7 s | 369.5 s | +16.3% | 3344 MB | 3852 MB | +15.2% | **minor** |
| `Render` | 234.6 s | 278.7 s | +18.8% | 4746 MB | 5318 MB | +12.1% | **minor** |
| `RenderSection` | 251.1 s | 290.2 s | +15.6% | 5156 MB | 5837 MB | +13.2% | **minor** |
| `ShapeFamilies` | 23.9 s | 25.5 s | +6.9% | 605 MB | 610 MB | +0.8% | ~ |
| `Shapes` | 24.3 s | 24.8 s | +2.2% | 618 MB | 623 MB | +0.8% | ~ |
| `SphereCloudBVH` | 9.4 s | 8.9 s | -5.6% | 538 MB | 544 MB | +1.2% | ~ |
| `SphereCloudRays` | 156.3 s | 179.0 s | +14.5% | 3257 MB | 3695 MB | +13.4% | **minor** |
| `SphereContacts` | 8.0 s | 8.9 s | +11.7% | 538 MB | 544 MB | +1.2% | ~ |
| `SurfaceParts` | 332.3 s | 377.5 s | +13.6% | 3400 MB | 3985 MB | +17.2% | **minor** |
| `Tape` | 58.8 s | 61.8 s | +5.2% | 1091 MB | 1109 MB | +1.6% | ~ |
| `TapeBVHUnion` | 42.5 s | 45.3 s | +6.7% | 1032 MB | 1050 MB | +1.7% | ~ |
| `Weld` | 196.5 s | 220.1 s | +12.0% | 3409 MB | 3898 MB | +14.4% | **minor** |
| **all, in both** | 5155.2 s | 5980.9 s | +16.0% | 5393 MB | 6117 MB | +13.4% | **minor** |

Device kernels: 242 in both, 107 changed (52 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 4 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, Fused::Node<Fused::Comb…` | 168 → 168 | 10512 → 7776 | 16/36 → 28/116 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double, TriMeshSDF<double, 4ul,…` | 168 → 168 | 10496 → 7760 | 20/36 → 32/112 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<double, Tape<double> >, Vec3T<double> const,…` | 168 → 168 | 10528 → 7760 | 16/36 → 28/96 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, Fused::Node<Fused::Combin…` | 168 → 168 | 7120 → 4688 | 4/20 → 16/96 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float, TriMeshSDF<float, 4ul, 4u…` | 168 → 168 | 7088 → 4688 | 4/20 → 16/92 | **spills** |
| `ClosestPrimitive` | `void parallelForKernel<128u, 384u, Apply<Leaf<float, Tape<float> >, Vec3T<float> const, Le…` | 168 → 168 | 7088 → 4688 | 4/20 → 16/92 | **spills** |
| `Domain` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 3104 → 3136 | 156/232 → 172/232 | **spills** |
| `DomainObject` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)0>, Vec3T<float> const, A…` | 168 → 168 | 2976 → 3008 | 156/232 → 172/232 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17168 → 17264 | 186/236 → 202/244 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11920 → 12080 | 114/140 → 130/148 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 80 → 80 | 17552 → 17632 | 298/508 → 318/520 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 80 → 80 | 12400 → 12560 | 126/140 → 142/148 | **spills** |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 128 → 128 | 17360 → 17456 | 186/236 → 202/244 | **spills** |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 128 → 128 | 12144 → 12304 | 114/140 → 130/148 | **spills** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> cons…` | 255 → 40 | 16736 → 17888 | 174/236 → 678/1048 | **registers spills** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const, …` | 40 → 40 | 12672 → 12800 | 238/404 → 266/448 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17280 → 17360 | 190/236 → 206/244 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11984 → 12176 | 114/140 → 130/148 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19568 → 19696 | 1532/1476 → 1556/1476 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13744 → 13872 | 1428/1172 → 1464/1216 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17280 → 17360 | 190/236 → 206/244 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11984 → 12176 | 114/140 → 130/148 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20784 → 20912 | 2972/2404 → 2972/2436 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19568 → 19696 | 1532/1476 → 1556/1476 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15024 → 15152 | 3316/2340 → 3352/2332 | **spills** |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13744 → 13872 | 1428/1172 → 1464/1216 | **spills** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17168 → 17264 | 186/236 → 202/244 | **spills** |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11904 → 12080 | 114/140 → 130/148 | **spills** |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17072 → 17152 | 172/168 → 188/176 | **spills** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17072 → 17152 | 190/236 → 206/244 | **spills** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17184 → 17072 | 186/236 → 202/244 | **spills** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11936 → 12208 | 114/140 → 130/148 | **spills** |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11856 → 12032 | 114/140 → 130/148 | **spills** |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 18960 → 19024 | 246/224 → 278/232 | **spills** |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 18768 → 18832 | 258/224 → 274/232 | **spills** |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13360 → 13504 | 178/168 → 194/176 | **spills** |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13168 → 13280 | 178/168 → 194/176 | **spills** |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TapeFeature::ExactO…` | 168 → 168 | 19152 → 19200 | 236/240 → 276/248 | **spills** |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TapeFeature::ExactOff…` | 168 → 168 | 13440 → 13488 | 172/184 → 188/192 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, R…` | 168 → 168 | 2944 → 2976 | 212/268 → 228/268 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)3>, Vec3T<float> const, R…` | 168 → 168 | 2976 → 3008 | 156/232 → 172/232 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, false>, Vec3T<double> const, Reg…` | 168 → 168 | 17168 → 17280 | 186/212 → 202/220 | **spills** |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, false>, Vec3T<float> const, Regio…` | 168 → 168 | 11904 → 12064 | 114/128 → 130/136 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 19440 → 19504 | 1476/1412 → 1500/1412 | **spills** |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 13616 → 13808 | 1428/1172 → 1464/1216 | **spills** |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 14896 → 15088 | 3304/2332 → 3392/2380 | **spills** |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, SphereCloudBVH<float,…` | 168 → 168 | 11904 → 12096 | 102/96 → 118/104 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17280 → 17376 | 190/212 → 206/220 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17232 → 17312 | 310/348 → 326/356 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12000 → 12208 | 114/128 → 130/136 | **spills** |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11920 → 12112 | 198/224 → 214/232 | **spills** |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)1>, Vec3T<float> const, A…` | 168 → 168 | 3008 → 3024 | 564/612 → 588/612 | **spills** |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7632 → 7728 | 20/20 → 20/20 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, BVHUnion<double, 4ul, …` | 168 → 168 | 7760 → 7840 | 76/200 → 76/200 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, SphereCloudBVH<double,…` | 168 → 168 | 7632 → 7744 | 20/20 → 20/20 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<double, Tape<double, SphereCloudBVH<double,…` | 168 → 168 | 7776 → 7872 | 76/200 → 76/200 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, BVHUnion<float, 4ul, Sph…` | 168 → 168 | 4656 → 4672 | 4/12 → 4/12 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, BVHUnion<float, 4ul, Sph…` | 168 → 168 | 4752 → 4800 | 48/164 → 48/164 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, SphereCloudBVH<float, 4u…` | 168 → 168 | 4656 → 4672 | 4/12 → 4/12 | ~ |
| `ClosestSurface` | `void parallelForKernel<128u, 384u, Apply<Query<float, Tape<float, SphereCloudBVH<float, 4u…` | 168 → 168 | 4784 → 4816 | 48/164 → 48/164 | ~ |

47 more changed kernels are in the records.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (27 cases): ClosestPrimitive/csg/closestPrimitive/float/hostdevice, DomainObject/partsWhole/labelAt/double/hostdevice, Fused/smooth/signedDistance/double/hostdevice, LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice, LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice, LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice, MeshCSG/union-tape/frame/double/hostdevice, Ray/csg-fused/firstHit-morton/float/hostdevice, Ray/csg-tape/firstHit-random/float/hostdevice, RayCSG/scene-tape/firstHit-random/float/hostdevice, RayCSG/crowd-tape/firstHit-morton/float/hostdevice, RayCSG/crowd-tape/firstHit-random/float/hostdevice, RayCrossing/csg-tape/firstHit-morton/float/hostdevice, RayCrossing/csg-tape/firstHit-random/float/hostdevice, RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice, Regions/particles/regionByRegion/float/hostdevice, Regions/assembly/firstRegionChange/float/hostdevice, Regions/assembly/firstHit/float/hostdevice, Regions/particles/regionByRegion/double/hostdevice, Render/csg/frame/float/hostdevice, Render/csg/frame-orthographic/float/hostdevice, Weld/particles/region/float/hostdevice, Weld/particles/regionDistances/float/hostdevice, Weld/blocks/region/float/hostdevice, Weld/particles/region/double/hostdevice, Weld/particles/regionDistances/double/hostdevice, Weld/blocks/region/double/hostdevice

These probes compiled to the same code on both sides and were not run (164 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/Profiles/main.cpp

<!-- END receipt cuda -->
