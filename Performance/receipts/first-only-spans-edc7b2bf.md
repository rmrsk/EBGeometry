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
head: 063dfe35
head-fingerprint: edc7b2bf2228a6c1af3c2b94d7cd6d643c4d052a
cases: 206
rounds: 2
reps: 3
date: 2026-12-01
-->

## Host comparison: green

**Accepted:** -

`063dfe35` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-01.

**VERDICT: no regression (0 major, 0 minor across 206 cases)**

Performance comparison: 0 major, 0 minor, 9 faster, 0 differ, 0 lost, 206 cases

- base: db8db8d0 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 063dfe35 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.7 ms | 19.5 ms | -0.8% | [-1.9%, +0.3%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.6 ms | 39.6 ms | +0.0% | [-1.1%, +1.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 74.5 ms | 72.7 ms | -2.5% | [-4.6%, -0.3%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 20.6 ms | 19.9 ms | -3.5% | [-3.8%, -3.2%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 43.2 ms | 43.8 ms | +1.3% | [+1.0%, +1.5%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.5 ms | 80.5 ms | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 139 ms | -0.2% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 77.0 ms | 75.9 ms | -1.4% | [-1.6%, -1.2%] | +0.0% | ~ | surface/leaf 1.83x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.4% | [+0.2%, +0.6%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.9 ms | 76.4 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ | surface/leaf 1.91x |
| `ClosestSurface/cloud/closestSurface/double/host` | 156 ms | 157 ms | +0.5% | [+0.5%, +0.6%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 81.5 ms | 82.7 ms | +1.4% | [-2.8%, +5.7%] | +0.0% | ~ | surface/leaf 1.90x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 153 ms | +0.5% | [+0.3%, +0.6%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 80.6 ms | 91.0 ms | +12.9% | [-0.9%, +26.8%] | +0.0% | ~ | surface/leaf 1.69x (was 1.90x) |
| `ConnectedComponents/shells/build-coarse/float/host` | 147 ms | 148 ms | +0.5% | [+0.3%, +0.6%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 656 ms | 658 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 154 ms | 153 ms | -0.4% | [-0.7%, -0.0%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 683 ms | 682 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.8 ms | 13.8 ms | +0.1% | [-0.9%, +1.1%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.77 ms | 6.84 ms | +1.0% | [-0.3%, +2.4%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.32 ms | 1.32 ms | +0.3% | [-2.0%, +2.6%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 14.1 ms | 14.0 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.07 ms | 7.11 ms | +0.5% | [-0.8%, +1.9%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.32 ms | 1.32 ms | +0.2% | [+0.0%, +0.3%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 39.4 ms | 39.7 ms | +0.9% | [+0.8%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.3 ms | 21.3 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 563 µs | 561 µs | -0.5% | [-1.8%, +0.9%] | +0.0% | ~ | whole/own 70.82x |
| `DomainObject/partsOwn/labelAt/float/host` | 301 µs | 302 µs | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ | whole/own 70.52x |
| `DomainObject/partsWhole/labels/double/host` | 40.1 ms | 39.4 ms | -1.6% | [-3.3%, +0.1%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 22.6 ms | 22.6 ms | -0.2% | [-0.8%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 586 µs | 585 µs | -0.2% | [-0.8%, +0.3%] | +0.0% | ~ | whole/own 67.39x |
| `DomainObject/partsOwn/labelAt/double/host` | 316 µs | 317 µs | +0.4% | [-0.7%, +1.5%] | +0.0% | ~ | whole/own 71.23x |
| `Fused/csg/signedDistance/float/host` | 4.52 ms | 4.53 ms | +0.1% | [-1.5%, +1.8%] | - | ~ | tape/fused 2.84x |
| `Fused/smooth/signedDistance/float/host` | 12.3 ms | 12.3 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/float/host` | 969 µs | 968 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | tape/fused 16.78x |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.0 ms | 46.0 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.1 ms | 46.2 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.59 ms | 4.62 ms | +0.6% | [-0.5%, +1.7%] | - | ~ | tape/fused 2.82x |
| `Fused/smooth/signedDistance/double/host` | 12.7 ms | 12.9 ms | +1.1% | [-0.0%, +2.2%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/double/host` | 3.88 ms | 3.91 ms | +0.9% | [-0.6%, +2.4%] | - | ~ | tape/fused 4.23x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.0 ms | 52.0 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.2 ms | 52.5 ms | +0.6% | [-0.2%, +1.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.2 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.6 ms | 15.7 ms | +0.2% | [-1.0%, +1.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 319 ms | 317 ms | -0.6% | [-1.0%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 230 ms | 231 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 91.4 ms | 90.4 ms | -1.0% | [-1.6%, -0.4%] | +0.0% | ~ | tape/fused 3.51x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.9 ms | 81.5 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.5 ms | 28.6 ms | +0.7% | [+0.5%, +0.9%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.0 ms | 17.1 ms | +0.9% | [-0.4%, +2.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 353 ms | 351 ms | -0.5% | [-1.1%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 246 ms | +0.3% | [-0.4%, +1.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.6 ms | 96.5 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | tape/fused 3.64x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.6 ms | 86.6 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshTape/mesh/firstHit/float/host` | 48.4 ms | 48.4 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.7 ms | 48.3 ms | -0.8% | [-1.4%, -0.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.5 ms | 19.6 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.5 ms | 80.3 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 50.2 ms | 49.7 ms | -1.0% | [-1.3%, -0.7%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 24.9 ms | -0.5% | [-0.8%, -0.1%] | +0.0% | ~ | mesh/tape 0.79x |
| `MeshTape/view/firstHit/float/host` | 83.3 ms | 83.1 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.2 ms | 26.2 ms | -0.1% | [-0.6%, +0.3%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 53.1 ms | 53.0 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.3 ms | 53.0 ms | -0.6% | [-1.8%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.5 ms | 20.4 ms | -0.0% | [-1.4%, +1.3%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 87.1 ms | 86.4 ms | -0.8% | [-1.0%, -0.5%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 55.1 ms | 54.8 ms | -0.5% | [-1.0%, -0.1%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/double/host` | 27.1 ms | 26.8 ms | -0.9% | [-2.3%, +0.5%] | +0.0% | ~ | mesh/tape 0.76x |
| `MeshTape/view/firstHit/double/host` | 90.0 ms | 89.5 ms | -0.5% | [-1.5%, +0.6%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.2 ms | 29.6 ms | +1.3% | [-0.1%, +2.8%] | +0.0% | ~ | mesh/view 0.69x |
| `Ray/mesh/firstHit/float/host` | 48.3 ms | 48.6 ms | +0.5% | [+0.3%, +0.7%] | +0.0% | ~ | hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled/float/host` | 46.2 ms | 45.7 ms | -1.1% | [-1.9%, -0.2%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.3 ms | 40.4 ms | +0.2% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 78.3 ms | 77.9 ms | -0.4% | [-0.7%, -0.2%] | +0.0% | ~ | triangles/polygons 0.62x |
| `Ray/mesh-polygons/intersects/float/host` | 65.1 ms | 65.1 ms | +0.0% | [-0.6%, +0.7%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.23 ms | 5.37 ms | +2.7% | [+0.5%, +4.8%] | - | ~ | tape/fused 1.44x |
| `Ray/csg-tape/firstHit/float/host` | 7.57 ms | 7.73 ms | +2.1% | [+1.4%, +2.8%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.0 ms | 52.8 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ | hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.4 ms | 51.1 ms | -0.6% | [-1.1%, -0.0%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 44.9 ms | 45.2 ms | +0.6% | [-1.0%, +2.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 89.3 ms | 88.2 ms | -1.2% | [-3.1%, +0.7%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/double/host` | 72.7 ms | 72.7 ms | +0.0% | [-1.1%, +1.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.50 ms | 5.49 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | tape/fused 1.44x |
| `Ray/csg-tape/firstHit/double/host` | 8.08 ms | 7.92 ms | -2.0% | [-3.2%, -0.8%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.4 ms | 17.7 ms | +2.0% | [+0.7%, +3.3%] | - | ~ | marched/traced 6.71x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 118 ms | 119 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 21.9 ms | 18.2 ms | -16.8% | [-18.3%, -15.3%] | +0.4% | faster | marched/traced 7.93x (was 6.61x) |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 145 ms | 144 ms | -0.3% | [-0.5%, -0.0%] | +0.4% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.3 ms | 35.8 ms | +1.2% | [+1.2%, +1.3%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.7 ms | 19.2 ms | +2.7% | [+0.8%, +4.8%] | - | ~ | marched/traced 6.54x (was 7.01x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 131 ms | 126 ms | -4.3% | [-7.9%, -0.3%] | - | faster |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.4 ms | 18.9 ms | -19.2% | [-20.7%, -17.8%] | +0.3% | faster | marched/traced 7.98x (was 6.44x) |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 151 ms | 151 ms | -0.0% | [-0.6%, +0.6%] | +0.3% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 37.4 ms | 38.0 ms | +1.6% | [+1.2%, +2.0%] | +0.0% | ~ |  |
| `RayCombs/crossed/firstHit/float/host` | - | - | - | - | - | new |  |
| `RayCombs/cut/firstHit/float/host` | - | - | - | - | - | new |  |
| `RayCombs/crossed-fused/firstHit/float/host` | - | - | - | - | - | new | tape/fused 0.88x |
| `RayCombs/cut-fused/firstHit/float/host` | - | - | - | - | - | new | tape/fused 0.77x |
| `RayCombs/crossed/firstHit/double/host` | - | - | - | - | - | new |  |
| `RayCombs/cut/firstHit/double/host` | - | - | - | - | - | new |  |
| `RayCombs/crossed-fused/firstHit/double/host` | - | - | - | - | - | new | tape/fused 0.87x |
| `RayCombs/cut-fused/firstHit/double/host` | - | - | - | - | - | new | tape/fused 0.77x |
| `RayCrossing/mesh/firstHit/float/host` | 48.3 ms | 48.4 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.5 ms | 48.4 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.51 ms | 7.67 ms | +2.2% | [+0.4%, +3.7%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.12 ms | 6.19 ms | +1.2% | [+0.1%, +2.4%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 177 ms | 177 ms | +0.3% | [+0.2%, +0.3%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 156 ms | 157 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.6 ms | 68.7 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.3 ms | 56.2 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 52.7 ms | 53.0 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 52.8 ms | 52.9 ms | +0.2% | [-0.0%, +0.5%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.85 ms | 7.81 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.26 ms | 6.30 ms | +0.6% | [-0.9%, +2.0%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 200 ms | 201 ms | +0.6% | [+0.1%, +1.0%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 178 ms | 180 ms | +1.1% | [-0.1%, +2.3%] | +0.0% | ~ | hit/crossing 1.12x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 77.8 ms | 76.9 ms | -1.1% | [-2.9%, +0.7%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 63.8 ms | 64.1 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.1 ms | 11.1 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ | marched/traced 4.64x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.6 ms | 51.6 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.04 ms | 8.00 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.99 ms | 1.98 ms | -0.2% | [-0.9%, +0.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.93 ms | 6.92 ms | -0.2% | [-1.0%, +0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.7 ms | 11.7 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ | marched/traced 5.18x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.9 ms | 60.4 ms | -0.9% | [-2.4%, +0.6%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.83 ms | 8.59 ms | -2.7% | [-5.7%, +0.5%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.07 ms | 2.03 ms | -2.0% | [-2.4%, -1.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.07 ms | 7.19 ms | +1.7% | [+1.4%, +1.9%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 238 ms | 238 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | marched/traced 1.37x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 327 ms | 327 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 237 ms | 238 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 251 ms | 253 ms | +0.7% | [+0.1%, +1.2%] | +0.0% | ~ | marched/traced 1.45x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 365 ms | 366 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 248 ms | 251 ms | +1.1% | [+0.9%, +1.3%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.33 ms | 7.35 ms | +0.3% | [-1.1%, +1.7%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | +0.2% | [-0.4%, +0.9%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 266 ms | 264 ms | -0.7% | [-0.9%, -0.5%] | +0.0% | ~ | one-pass/each 0.05x |
| `Regions/particles/domainLabels/float/host` | 12.8 ms | 12.5 ms | -1.7% | [-1.8%, -1.5%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.5 ms | 30.5 ms | +0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.0 ms | 22.6 ms | +2.9% | [+0.8%, +5.0%] | +0.0% | ~ | regions/hit 1.35x |
| `Regions/particles/region/double/host` | 7.64 ms | 7.63 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.4 ms | 12.3 ms | -0.3% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 283 ms | 281 ms | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.1 ms | 13.0 ms | -0.5% | [-1.9%, +0.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.1 ms | 32.2 ms | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 23.8 ms | 23.2 ms | -2.5% | [-3.2%, -1.9%] | +0.0% | ~ | regions/hit 1.39x (was 1.35x) |
| `Render/csg/frame/float/host` | 13.1 ms | 13.4 ms | +2.6% | [+2.2%, +2.8%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.4 ms | +2.8% | [+2.1%, +3.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.5 ms | 19.5 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 13.9 ms | -1.5% | [-1.7%, -1.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.9 ms | 13.8 ms | -0.6% | [-0.7%, -0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.4 ms | 20.5 ms | +0.7% | [-0.4%, +1.8%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 71.4 ms | 71.6 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 73.2 ms | 72.5 ms | -1.0% | [-1.2%, -0.9%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 74.8 ms | 74.3 ms | -0.7% | [-1.0%, -0.3%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 295 ms | 125 ms | -57.4% | [-58.0%, -56.8%] | +0.0% | faster | tape/fused 0.98x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 296 ms | 123 ms | -58.5% | [-59.0%, -58.0%] | +0.0% | faster |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 85.8 ms | 86.0 ms | +0.1% | [-0.8%, +1.1%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 340 ms | 142 ms | -58.3% | [-58.6%, -57.9%] | +0.0% | faster | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 344 ms | 142 ms | -58.8% | [-59.2%, -58.4%] | +0.0% | faster |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 144 ms | 141 ms | -1.6% | [-2.1%, -1.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.8 ms | 89.4 ms | -0.4% | [-0.8%, -0.1%] | +0.0% | ~ | surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.5 ms | 72.4 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.5 ms | 61.3 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.2 ms | 34.2 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ | surface/hit 1.79x |
| `SurfaceParts/boxes/closestSurface/double/host` | 145 ms | 145 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.5 ms | 90.7 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 144 ms | 143 ms | -0.5% | [-0.6%, -0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.4 ms | 80.4 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 68.8 ms | 70.3 ms | +2.2% | [+0.1%, +4.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 38.8 ms | 39.0 ms | +0.4% | [-0.3%, +1.2%] | +0.0% | ~ | surface/hit 1.80x |
| `Tape/csg/signedDistance/float/host` | 12.9 ms | 12.9 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.53 ms | 4.58 ms | +1.0% | [+0.7%, +1.2%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.8 ms | 25.2 ms | +1.4% | [+1.0%, +1.9%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 40.0 ms | 39.8 ms | -0.5% | [-1.2%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.74 ms | 1.76 ms | +1.0% | [-1.1%, +3.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 134 µs | 134 µs | -0.4% | [-3.6%, +2.9%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.9 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.65 ms | 5.73 ms | +1.4% | [+0.9%, +2.0%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.1 ms | 16.2 ms | +0.8% | [+0.5%, +1.1%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.69 ms | 4.65 ms | -0.8% | [-2.0%, +0.4%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.2 ms | 13.0 ms | -1.1% | [-2.0%, -0.3%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.52 ms | 4.59 ms | +1.4% | [-0.7%, +3.7%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.4 ms | 26.4 ms | -0.0% | [-0.6%, +0.5%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.8 ms | 42.1 ms | +0.7% | [+0.3%, +1.1%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.77 ms | 1.75 ms | -1.3% | [-1.8%, -0.7%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 259 µs | 288 µs | +11.2% | [-6.1%, +14.5%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.8 ms | 29.7 ms | -0.3% | [-0.7%, +0.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.73 ms | 7.73 ms | -0.0% | [-0.1%, +0.0%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.5 ms | 16.6 ms | +0.5% | [-0.7%, +1.6%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.69 ms | 7.73 ms | +0.5% | [+0.1%, +0.8%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 44.0 ms | 41.8 ms | -4.9% | [-9.2%, -0.1%] | +0.0% | faster |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 216 ms | 217 ms | +0.5% | [-0.4%, +1.4%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 43.8 ms | 42.6 ms | -2.8% | [-3.6%, -1.9%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 215 ms | 213 ms | -0.6% | [-1.0%, -0.2%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.77 ms | 7.77 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.4 ms | 12.4 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 410 µs | 404 µs | -1.3% | [-1.7%, -0.8%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 927 µs | 941 µs | +1.5% | [+0.2%, +2.7%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.88 ms | 3.89 ms | +0.4% | [+0.0%, +0.8%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.27 ms | 8.28 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.2 ms | 13.2 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 427 µs | 422 µs | -1.2% | [-1.8%, -0.6%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 954 µs | 982 µs | +2.9% | [+1.5%, +4.4%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.08 ms | 4.11 ms | +0.7% | [-1.2%, +2.9%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1059.9 s → 882.7 s (-16.7%), the largest peak 1621 MB → 1600 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 15.2 s | 9.9 s | -34.8% | 606 MB | 604 MB | -0.5% | ~ |
| `BVHRefit` | 6.8 s | 4.4 s | -34.7% | 518 MB | 518 MB | -0.1% | ~ |
| `BVHUnion` | 25.8 s | 20.1 s | -22.0% | 964 MB | 964 MB | -0.0% | ~ |
| `BVHUnionMixed` | 10.0 s | 7.8 s | -21.9% | 584 MB | 584 MB | +0.0% | ~ |
| `ClosestPrimitive` | 40.3 s | 34.7 s | -13.9% | 1314 MB | 1337 MB | +1.7% | ~ |
| `ClosestSurface` | 35.7 s | 30.5 s | -14.5% | 1340 MB | 1336 MB | -0.2% | ~ |
| `ConnectedComponents` | 19.6 s | 17.2 s | -12.5% | 878 MB | 884 MB | +0.7% | ~ |
| `Domain` | 26.0 s | 19.8 s | -23.9% | 1024 MB | 1031 MB | +0.7% | ~ |
| `DomainObject` | 18.5 s | 17.8 s | -4.1% | 914 MB | 917 MB | +0.3% | ~ |
| `EBGrid` | 16.2 s | 15.3 s | -5.5% | 823 MB | 824 MB | +0.2% | ~ |
| `Fused` | 33.5 s | 26.5 s | -20.8% | 1274 MB | 1273 MB | -0.0% | ~ |
| `LaunchTuning` | 53.1 s | 39.3 s | -25.9% | 1320 MB | 1321 MB | +0.1% | ~ |
| `Mesh` | 20.5 s | 16.1 s | -21.1% | 827 MB | 828 MB | +0.1% | ~ |
| `MeshCSG` | 52.1 s | 43.2 s | -17.1% | 1320 MB | 1321 MB | +0.1% | ~ |
| `MeshClosestPoint` | 17.8 s | 14.7 s | -17.9% | 826 MB | 826 MB | +0.0% | ~ |
| `MeshIngest` | 8.2 s | 7.3 s | -10.9% | 608 MB | 608 MB | -0.0% | ~ |
| `MeshReconcile` | 10.3 s | 7.2 s | -29.9% | 624 MB | 623 MB | -0.2% | ~ |
| `MeshTape` | 51.1 s | 44.4 s | -13.1% | 1352 MB | 1353 MB | +0.1% | ~ |
| `PointCloud` | 9.1 s | 7.8 s | -14.6% | 587 MB | 588 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 4.4 s | 3.9 s | -12.0% | 483 MB | 483 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 5.3 s | 3.3 s | -36.7% | 457 MB | 458 MB | +0.1% | ~ |
| `QueryOrder` | 15.6 s | 11.7 s | -24.9% | 733 MB | 734 MB | +0.1% | ~ |
| `Ray` | 46.2 s | 39.0 s | -15.7% | 1326 MB | 1328 MB | +0.1% | ~ |
| `RayCSG` | 43.6 s | 34.4 s | -21.1% | 1259 MB | 1260 MB | +0.1% | ~ |
| `RayCombs` | - | 33.5 s | | - | 1235 MB | | new |
| `RayCrossing` | 57.9 s | 48.6 s | -16.0% | 1471 MB | 1481 MB | +0.7% | ~ |
| `RayParticles` | 62.8 s | 52.0 s | -17.1% | 1491 MB | 1498 MB | +0.5% | ~ |
| `RayShell` | 45.7 s | 40.1 s | -12.3% | 1315 MB | 1316 MB | +0.0% | ~ |
| `Regions` | 36.6 s | 31.3 s | -14.3% | 1263 MB | 1298 MB | +2.8% | ~ |
| `Render` | 45.1 s | 38.1 s | -15.6% | 1317 MB | 1318 MB | +0.1% | ~ |
| `RenderSection` | 35.7 s | 31.3 s | -12.3% | 1232 MB | 1231 MB | -0.1% | ~ |
| `ShapeFamilies` | 10.1 s | 8.6 s | -15.0% | 586 MB | 615 MB | +5.0% | ~ |
| `Shapes` | 9.6 s | 8.9 s | -7.0% | 585 MB | 586 MB | +0.1% | ~ |
| `SphereCloudBVH` | 6.2 s | 5.0 s | -20.3% | 535 MB | 535 MB | +0.0% | ~ |
| `SphereCloudRays` | 33.4 s | 30.4 s | -9.0% | 1229 MB | 1234 MB | +0.4% | ~ |
| `SphereContacts` | 6.3 s | 4.4 s | -29.7% | 501 MB | 502 MB | +0.1% | ~ |
| `SurfaceParts` | 50.7 s | 44.3 s | -12.6% | 1621 MB | 1600 MB | -1.3% | ~ |
| `Tape` | 19.6 s | 18.3 s | -6.3% | 962 MB | 968 MB | +0.5% | ~ |
| `TapeBVHUnion` | 20.5 s | 16.3 s | -20.6% | 850 MB | 855 MB | +0.6% | ~ |
| `Weld` | 34.8 s | 28.6 s | -17.9% | 1238 MB | 1244 MB | +0.5% | ~ |
| **all, in both** | 1059.9 s | 882.7 s | -16.7% | 1621 MB | 1600 MB | -1.3% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (4 cases): RayCrossing/csg-tape/firstHit/float/host, Render/csg/frame/float/host, Tape/sphere-handwritten/signedDistance/double/host, Weld/blocks/regionChanges/double/host

These probes compiled to the same code on both sides and were not run (170 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (6), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/RayCombs/main.cpp

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: red
base: db8db8d0
base-fingerprint: 0171d39930bf9f60146eed9c68a0211762667f49
head: 063dfe35
head-fingerprint: edc7b2bf2228a6c1af3c2b94d7cd6d643c4d052a
cases: 302
rounds: 2
reps: 3
date: 2026-12-01
-->

## Device comparison (CUDA): red

**Accepted:** -

`063dfe35` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-01.

**VERDICT: MAJOR regression in 1 case; do not merge until it is fixed or accepted (see Flagged above)**

Performance comparison: 1 major, 5 minor, 17 faster, 0 differ, 0 lost, 302 cases

- base: db8db8d0 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 063dfe35 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 313 µs | 312 µs | -0.3% | [-0.4%, -0.1%] | - | ~ | device 11.6x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.42 ms | 1.42 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 5.7x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.1 ms | 59.1 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 3.3x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.43 ms | 5.44 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 521 ms | 521 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 20.5 ms | 20.5 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 4.0x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.42 ms | 8.43 ms | +0.1% | [+0.0%, +0.3%] | - | ~ | device 4.6x faster than the host; surface/leaf 2.43x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 8.6x faster than the host (was 8.0x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.21 ms | 6.21 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.51x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 148 ms | 146 ms | -0.8% | [-2.8%, +1.3%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.44x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 72.0 ms | 71.8 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 3.74 ms | 3.73 ms | -0.3% | [-0.4%, -0.1%] | - | ~ | device 3.8x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 3.15 ms | 3.15 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 114 µs | 113 µs | -0.6% | [-0.7%, -0.5%] | - | ~ | device 13.0x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.74 ms | 7.61 ms | -1.8% | [-2.2%, -1.3%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.47 ms | 3.47 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 2.1x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 116 µs | 116 µs | +0.3% | [-3.2%, +3.7%] | - | ~ | device 12.8x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.0 ms | 12.0 ms | -0.0% | [-0.9%, +0.9%] | - | ~ | device 3.8x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 10.2 ms | 10.3 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 248 µs | 249 µs | +0.3% | [-0.4%, +0.9%] | - | ~ | device 2.7x faster than the host; whole/own 48.05x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 183 µs | 184 µs | +0.4% | [+0.2%, +0.5%] | - | ~ | device 2.0x faster than the host; whole/own 55.93x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.6 ms | 19.6 ms | +0.1% | [-0.7%, +0.9%] | - | ~ | device 2.4x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.4 ms | 11.4 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.2x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 391 µs | 395 µs | +1.1% | [-0.3%, +3.3%] | - | ~ | device 1.8x faster than the host; whole/own 49.72x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 233 µs | 234 µs | +0.7% | [+0.2%, +1.2%] | - | ~ | device 1.6x faster than the host (was 1.5x); whole/own 48.56x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.0 µs | 47.8 µs | -0.3% | [-0.7%, +0.1%] | - | ~ | device 23.7x faster than the host; tape/fused 4.79x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.7 µs | 49.7 µs | +0.0% | [-0.2%, +0.3%] | - | ~ | device 42.8x faster than the host; tape/fused 7.62x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.8 µs | 47.9 µs | +0.2% | [-0.3%, +0.7%] | - | ~ | device 10.3x faster than the host (was 9.2x); tape/fused 10.61x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.4 ms | 17.5 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 6.7x faster than the host; tape/fused 1.80x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.4 ms | 31.4 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 4.1x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 284 ms | 285 ms | +0.3% | [-0.2%, +0.9%] | - | ~ | device 0.4x faster than the host; tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 285 ms | 288 ms | +1.1% | [+0.1%, +2.0%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.28 ms | 8.19 ms | -1.0% | [-1.7%, -0.4%] | +0.0% | ~ | device 10.8x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.24 ms | 8.30 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ | device 10.6x faster than the host (was 11.9x); default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.27 ms | 8.22 ms | -0.5% | [-1.0%, -0.0%] | +0.0% | ~ | device 10.7x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.23 ms | 8.30 ms | +0.9% | [+0.1%, +1.8%] | +0.0% | ~ | device 10.7x faster than the host; default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 716 µs | 697 µs | -2.7% | [-3.0%, -2.5%] | +0.0% | ~ | device 3.6x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.76 ms | 593 µs | -66.3% | [-66.5%, -66.2%] | +0.0% | faster | device 4.2x faster than the host (was 1.5x); default/this 1.17x (was 0.41x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.04 ms | 1.07 ms | +2.4% | [+1.7%, +3.1%] | +0.0% | ~ | device 2.4x faster than the host (was 2.5x); default/this 0.65x (was 0.69x) |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 796 µs | 836 µs | +4.9% | [+4.6%, +5.5%] | +0.0% | minor | device 3.0x faster than the host (was 3.2x); default/this 0.83x (was 0.90x) |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 737 µs | 734 µs | -0.3% | [-0.9%, +0.2%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 810 µs | 827 µs | +2.1% | [+1.0%, +3.2%] | +0.0% | ~ | device 10.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 738 µs | 735 µs | -0.4% | [-1.1%, +0.3%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 723 µs | 723 µs | +0.0% | [-0.6%, +0.6%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 158 ms | 159 ms | +0.7% | [-3.7%, +5.2%] | +0.0% | ~ | device 0.6x faster than the host (was 0.7x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 159 ms | 159 ms | +0.5% | [-1.5%, +2.4%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 161 ms | 164 ms | +1.7% | [-2.1%, +5.7%] | +0.0% | ~ | device 0.5x faster than the host; default/this 0.97x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 161 ms | 164 ms | +1.9% | [+0.6%, +3.3%] | +0.0% | ~ | device 0.5x faster than the host; default/this 0.97x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.39 ms | 1.39 ms | -0.3% | [-0.3%, -0.2%] | +0.0% | ~ | device 2.0x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 1.45 ms | 2.78 ms | +92.4% | [+91.8%, +92.9%] | +0.0% | **MAJOR** | device 1.0x faster than the host (was 1.8x); default/this 0.50x (was 0.96x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.94 ms | 1.95 ms | +0.6% | [+0.0%, +1.1%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.55 ms | 1.54 ms | -0.8% | [-0.9%, -0.6%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.28 ms | 7.22 ms | -0.8% | [-1.1%, -0.6%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.34 ms | 7.28 ms | -0.8% | [-1.7%, +0.1%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.24 ms | 7.22 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.31 ms | 7.25 ms | -0.8% | [-0.9%, -0.7%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.07 ms | +0.4% | [-0.8%, +1.6%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.45 ms | 3.48 ms | +0.8% | [-0.8%, +2.5%] | - | ~ | device 4.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.17 ms | 6.22 ms | +0.9% | [+0.6%, +1.2%] | - | ~ | device 4.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.8 ms | 65.5 ms | +1.1% | [+0.4%, +1.8%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 95.0 ms | 95.4 ms | +0.4% | [-1.1%, +1.9%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 237 ms | 239 ms | +0.8% | [-0.7%, +2.4%] | - | ~ | device 3.5x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.7 ms | 24.7 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 2.0x faster than the host; tape/fused 2.65x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.7 ms | 27.0 ms | +1.1% | [-0.4%, +2.6%] | - | ~ | device 2.2x faster than the host; tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.7 ms | 66.5 ms | +1.1% | [+0.5%, +1.8%] | - | ~ | device 3.8x faster than the host (was 4.1x); tape/fused 3.59x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.9 ms | 20.4 ms | -7.0% | [-11.8%, -1.8%] | - | faster | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.4 ms | 39.1 ms | +1.9% | [-0.7%, +4.6%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.6 ms | 41.9 ms | -1.7% | [-5.4%, +2.2%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 557 ms | 552 ms | -0.9% | [-6.3%, +4.8%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 844 ms | 862 ms | +2.1% | [+0.9%, +3.3%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.96 s | 1.96 s | +0.3% | [-1.7%, +2.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 199 ms | 205 ms | +2.8% | [-2.4%, +8.2%] | - | ~ | device 0.2x faster than the host; tape/fused 2.70x (was 2.80x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 306 ms | 307 ms | +0.2% | [-4.1%, +4.6%] | - | ~ | device 0.2x faster than the host; tape/fused 2.81x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 546 ms | 543 ms | -0.6% | [-2.0%, +2.2%] | - | ~ | device 0.5x faster than the host; tape/fused 3.61x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.31 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.32 ms | +0.2% | [-0.2%, +0.7%] | - | ~ | device 15.6x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.14 ms | 2.13 ms | -0.6% | [-1.1%, -0.2%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.53 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.78 ms | 2.79 ms | +0.3% | [+0.2%, +0.3%] | - | ~ | device 7.7x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.47 ms | 4.51 ms | +1.1% | [+0.3%, +1.8%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.75 ms | 3.77 ms | +0.5% | [+0.4%, +0.7%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.73 ms | 5.78 ms | +0.8% | [+0.6%, +1.1%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.2 ms | 30.3 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.2 ms | 30.2 ms | +0.1% | [-0.2%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.8 ms | 25.8 ms | -0.3% | [-1.1%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.4 ms | 43.4 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.4 ms | 30.5 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 32.9 ms | 32.9 ms | +0.3% | [-0.0%, +0.6%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.3 ms | 43.5 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.1 ms | 35.9 ms | -0.5% | [-1.1%, +0.1%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 702 µs | 706 µs | +0.5% | [-0.1%, +1.0%] | - | ~ | device 17.2x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.33 ms | +1.0% | [+0.6%, +1.3%] | - | ~ | device 15.0x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 669 µs | 661 µs | -1.3% | [-3.8%, +1.4%] | - | ~ | device 17.2x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.24 ms | 1.24 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 15.3x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 624 µs | 626 µs | +0.4% | [-0.8%, +1.5%] | - | ~ | device 15.9x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.16 ms | 1.16 ms | -0.5% | [-1.3%, +0.4%] | - | ~ | device 14.5x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.20 ms | 1.20 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 11.8x faster than the host; triangles/polygons 0.59x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.48 ms | 2.48 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.54x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 11.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.18 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 601 µs | 600 µs | -0.2% | [-5.3%, +5.6%] | - | ~ | device 2.4x faster than the host; tape/fused 1.15x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 698 µs | 669 µs | -4.2% | [-8.4%, +0.4%] | - | ~ | device 2.7x faster than the host (was 2.6x); tape/fused 1.25x (was 1.19x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 689 µs | 690 µs | +0.2% | [-0.9%, +1.3%] | - | ~ | device 3.7x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 834 µs | 839 µs | +0.7% | [+0.2%, +1.2%] | - | ~ | device 3.6x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.6 ms | 18.7 ms | +0.5% | [-0.4%, +1.5%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.2 ms | -0.3% | [-0.7%, +0.2%] | - | ~ | device 0.7x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.0 ms | 18.0 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.1 ms | 29.2 ms | +0.4% | [+0.0%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.8 ms | 15.8 ms | -0.3% | [-1.1%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 25.9 ms | 25.9 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.1 ms | 17.2 ms | +0.7% | [+0.0%, +1.3%] | - | ~ | device 0.8x faster than the host; triangles/polygons 1.09x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.4 ms | 25.4 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.19x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.0 ms | 14.9 ms | -0.1% | [-0.7%, +0.6%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 23.1 ms | 23.0 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.2x faster than the host; tape/fused 1.12x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 0.8x faster than the host; tape/fused 1.05x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.39 ms | 1.39 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.50 ms | 2.49 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.53 ms | 2.53 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 2.9x faster than the host; marched/traced 3.57x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.98 ms | 2.98 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.7x faster than the host; marched/traced 4.64x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.03 ms | 9.01 ms | -0.2% | [-0.5%, -0.0%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.8 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.24 ms | 1.87 ms | -16.4% | [-16.5%, -16.4%] | - | faster | device 3.8x faster than the host; marched/traced 15.48x (was 12.96x) |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 5.57 ms | 4.81 ms | -13.7% | [-13.9%, -13.5%] | - | faster | device 2.7x faster than the host (was 2.8x); marched/traced 11.29x (was 9.76x) |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.0 ms | 28.9 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 54.4 ms | 54.2 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 2.1x faster than the host (was 2.3x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.32 ms | 5.56 ms | +4.5% | [+4.3%, +4.8%] | - | minor | device 2.8x faster than the host (was 3.0x) |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 8.91 ms | 9.32 ms | +4.7% | [+4.5%, +4.8%] | - | minor | device 2.9x faster than the host (was 3.2x) |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.16 ms | 6.16 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 1.1x faster than the host; marched/traced 25.76x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.5 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 0.7x faster than the host; marched/traced 24.29x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 158 ms | 159 ms | +0.5% | [-1.5%, +2.6%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 257 ms | 256 ms | -0.2% | [-2.9%, +2.6%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.85 ms | 4.22 ms | -12.9% | [-13.2%, -12.7%] | - | faster | device 1.7x faster than the host; marched/traced 26.08x (was 22.82x) |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.1 ms | 10.3 ms | -14.8% | [-14.8%, -14.7%] | - | faster | device 1.3x faster than the host; marched/traced 20.94x (was 18.03x) |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 110 ms | -0.5% | [-3.3%, +2.6%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 219 ms | 217 ms | -1.0% | [-2.7%, +0.8%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 19.2 ms | -0.4% | [-0.7%, -0.2%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 26.7 ms | 26.8 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 1.0x faster than the host |
| `RayCombs/crossed/firstHit-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/crossed/firstHit-random/float/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/cut/firstHit-morton/float/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/cut/firstHit-random/float/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/crossed-fused/firstHit-morton/float/hostdevice` | - | - | - | - | - | new | tape/fused 1.03x |
| `RayCombs/crossed-fused/firstHit-random/float/hostdevice` | - | - | - | - | - | new | tape/fused 0.81x |
| `RayCombs/cut-fused/firstHit-morton/float/hostdevice` | - | - | - | - | - | new | tape/fused 0.71x |
| `RayCombs/cut-fused/firstHit-random/float/hostdevice` | - | - | - | - | - | new | tape/fused 0.59x |
| `RayCombs/crossed/firstHit-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/crossed/firstHit-random/double/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/cut/firstHit-morton/double/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/cut/firstHit-random/double/hostdevice` | - | - | - | - | - | new |  |
| `RayCombs/crossed-fused/firstHit-morton/double/hostdevice` | - | - | - | - | - | new | tape/fused 1.16x |
| `RayCombs/crossed-fused/firstHit-random/double/hostdevice` | - | - | - | - | - | new | tape/fused 1.02x |
| `RayCombs/cut-fused/firstHit-morton/double/hostdevice` | - | - | - | - | - | new | tape/fused 1.04x |
| `RayCombs/cut-fused/firstHit-random/double/hostdevice` | - | - | - | - | - | new | tape/fused 0.82x |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 706 µs | 708 µs | +0.3% | [-0.6%, +1.1%] | - | ~ | device 17.1x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.32 ms | -0.4% | [-0.7%, -0.0%] | - | ~ | device 15.1x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 700 µs | 699 µs | -0.1% | [-1.3%, +1.0%] | - | ~ | device 17.3x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.32 ms | 1.32 ms | -0.0% | [-0.9%, +0.9%] | - | ~ | device 15.1x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 697 µs | 703 µs | +0.9% | [+0.6%, +1.2%] | - | ~ | device 3.6x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 831 µs | 853 µs | +2.7% | [+2.5%, +2.9%] | - | ~ | device 3.5x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 616 µs | 621 µs | +0.9% | [+0.6%, +1.1%] | - | ~ | device 3.2x faster than the host; hit/crossing 1.13x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 638 µs | 647 µs | +1.3% | [+1.1%, +1.6%] | - | ~ | device 3.6x faster than the host; hit/crossing 1.32x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.79 ms | 4.76 ms | -0.7% | [-0.8%, -0.5%] | - | ~ | device 10.1x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.3 ms | -0.7% | [-0.9%, -0.5%] | - | ~ | device 6.9x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.23 ms | 4.20 ms | -0.7% | [-0.8%, -0.7%] | - | ~ | device 10.0x faster than the host; hit/crossing 1.13x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.16 ms | 9.10 ms | -0.6% | [-0.8%, -0.4%] | - | ~ | device 6.8x faster than the host; hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.0 ms | 58.5 ms | +0.9% | [+0.7%, +1.1%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.6 ms | 83.7 ms | +1.4% | [-1.0%, +3.8%] | - | ~ | device 2.2x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 49.5 ms | 49.3 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 3.0x faster than the host (was 2.9x); hit/crossing 1.19x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 64.6 ms | 64.1 ms | -0.8% | [-1.1%, -0.5%] | - | ~ | device 2.4x faster than the host (was 2.7x); hit/crossing 1.31x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.7 ms | 18.8 ms | +0.5% | [+0.1%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.3 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.8 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.3 ms | 30.4 ms | +0.3% | [-0.9%, +1.5%] | - | ~ | device 0.7x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.39 ms | 1.39 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.49 ms | 2.49 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.10 ms | 1.10 ms | +0.7% | [+0.5%, +0.8%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.16 ms | 1.16 ms | +0.7% | [+0.4%, +0.9%] | - | ~ | device 2.1x faster than the host; hit/crossing 2.14x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 69.1 ms | 68.7 ms | -0.5% | [-0.8%, -0.3%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 129 ms | 129 ms | -0.0% | [-0.3%, +0.2%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.4 ms | 62.2 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 118 ms | 119 ms | +0.6% | [-1.2%, +2.5%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.09x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 455 ms | 453 ms | -0.5% | [-3.1%, +2.1%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 717 ms | 719 ms | +0.3% | [-0.9%, +1.5%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 409 ms | 381 ms | -6.7% | [-13.4%, +0.8%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.19x (was 1.11x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 531 ms | 542 ms | +2.2% | [+0.4%, +4.0%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.33x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.57 ms | 3.63 ms | +1.8% | [-0.7%, +4.4%] | - | ~ | device 1.2x faster than the host; marched/traced 3.33x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.82 ms | 4.80 ms | -0.4% | [-1.2%, +0.3%] | - | ~ | device 0.9x faster than the host; marched/traced 5.56x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.7 ms | 26.7 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.25 ms | 1.24 ms | -1.0% | [-1.7%, -0.3%] | - | ~ | device 2.5x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.84 ms | 1.87 ms | +2.0% | [-0.1%, +4.0%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 97.4 µs | 97.1 µs | -0.3% | [-1.7%, +1.6%] | - | ~ | device 15.0x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 156 µs | 155 µs | -0.2% | [-1.6%, +1.3%] | - | ~ | device 10.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 803 µs | 801 µs | -0.2% | [-0.2%, -0.2%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 942 µs | 936 µs | -0.6% | [-0.8%, -0.5%] | - | ~ | device 2.7x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 35.8 ms | 35.1 ms | -2.2% | [-4.6%, +0.4%] | - | ~ | device 0.1x faster than the host; marched/traced 3.42x |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.4 ms | 36.3 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 0.1x faster than the host; marched/traced 6.40x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 122 ms | 120 ms | -1.9% | [-2.9%, -0.9%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 228 ms | 232 ms | +1.7% | [+0.4%, +3.1%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.1 ms | 16.4 ms | +2.0% | [-4.7%, +9.6%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.7 ms | 21.8 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.19 ms | 1.14 ms | -4.4% | [-7.1%, -1.7%] | - | faster | device 1.3x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.53 ms | 2.53 ms | +0.1% | [-1.5%, +1.7%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.97 ms | 5.97 ms | -0.0% | [-0.7%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.71 ms | 6.72 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 22.7 ms | 23.1 ms | +1.9% | [+1.4%, +2.5%] | - | ~ | device 2.2x faster than the host; marched/traced 2.70x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.3 ms | 28.7 ms | +1.5% | [+0.9%, +2.1%] | - | ~ | device 1.9x faster than the host; marched/traced 3.71x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.9 ms | 62.3 ms | -0.8% | [-2.2%, +0.6%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 106 ms | 107 ms | +0.9% | [-0.5%, +2.3%] | - | ~ | device 2.2x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.8 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 3.7x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.5 ms | 17.5 ms | -0.2% | [-1.3%, +0.8%] | - | ~ | device 3.1x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 295 ms | 304 ms | +2.9% | [-0.0%, +5.9%] | - | ~ | device 0.2x faster than the host; marched/traced 1.86x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 351 ms | 336 ms | -4.4% | [-4.9%, -3.9%] | - | faster | device 0.2x faster than the host (was 0.2x); marched/traced 2.93x (was 2.85x) |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 558 ms | 565 ms | +1.3% | [-0.9%, +3.5%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.00 s | 985 ms | -1.5% | [-3.0%, +0.1%] | - | ~ | device 0.3x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 190 ms | 183 ms | -3.4% | [-5.6%, -1.1%] | - | faster | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 240 ms | 235 ms | -1.9% | [-4.0%, +0.3%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.81 ms | 2.82 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.35 ms | 3.36 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 3.9x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 80.2 ms | 79.7 ms | -0.6% | [-0.7%, -0.5%] | - | ~ | device 3.7x faster than the host (was 4.0x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.39 ms | 3.39 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 4.0x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 6.84 ms | 7.20 ms | +5.2% | [+5.0%, +5.4%] | - | minor | device 3.5x faster than the host (was 3.7x) |
| `Regions/assembly/firstHit/float/hostdevice` | 5.56 ms | 5.83 ms | +4.8% | [+4.6%, +4.9%] | - | minor | device 3.0x faster than the host (was 3.2x); regions/hit 1.24x |
| `Regions/particles/region/double/hostdevice` | 3.41 ms | 3.41 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.98 ms | 6.01 ms | +0.5% | [-0.3%, +1.3%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 127 ms | 128 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 2.8x faster than the host (was 2.5x); one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 6.07 ms | 6.07 ms | -0.0% | [-0.8%, +0.7%] | - | ~ | device 2.2x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.8 ms | 15.7 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 12.9 ms | 12.9 ms | +0.7% | [+0.1%, +1.2%] | - | ~ | device 1.4x faster than the host; regions/hit 1.22x |
| `Render/csg/frame/float/hostdevice` | 2.46 ms | 2.51 ms | +2.1% | [+2.0%, +2.1%] | - | ~ | device 2.9x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.45 ms | 2.49 ms | +1.9% | [+1.7%, +2.1%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.13 ms | 2.15 ms | +0.6% | [-0.2%, +1.5%] | - | ~ | device 7.8x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.67 ms | 5.66 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.67 ms | 5.66 ms | -0.2% | [-0.3%, -0.2%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.8 ms | 25.9 ms | +0.3% | [+0.2%, +0.4%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 15.7 ms | 16.1 ms | +2.5% | [+1.8%, +3.2%] | - | ~ | device 2.5x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 33.5 ms | 34.0 ms | +1.7% | [+1.5%, +1.9%] | - | ~ | device 1.1x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.01 ms | 3.01 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 7.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.78 ms | 4.78 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 5.79 ms | -65.4% | [-65.5%, -65.4%] | +0.0% | faster | device 5.8x faster than the host (was 5.1x); tape/fused 1.66x (was 1.38x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.2 ms | 8.08 ms | -66.6% | [-66.7%, -66.5%] | +0.0% | faster | device 4.6x faster than the host (was 3.8x); tape/fused 1.58x (was 1.26x) |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.1 ms | 9.60 ms | -58.4% | [-58.5%, -58.3%] | +0.0% | faster | device 3.6x faster than the host (was 3.7x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.6 ms | 12.8 ms | -58.2% | [-58.2%, -58.1%] | +0.0% | faster | device 2.9x faster than the host (was 3.5x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.3 ms | 43.9 ms | -0.7% | [-1.2%, -0.3%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.4 ms | 45.7 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 123 ms | 66.1 ms | -46.5% | [-47.4%, -45.5%] | +0.0% | faster | device 0.5x faster than the host (was 0.7x); tape/fused 1.08x (was 1.05x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 126 ms | 67.9 ms | -46.1% | [-47.1%, -45.1%] | +0.0% | faster | device 0.6x faster than the host (was 0.8x); tape/fused 1.09x (was 1.04x) |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 129 ms | 71.2 ms | -44.8% | [-46.0%, -43.6%] | +0.0% | faster | device 0.5x faster than the host (was 0.7x) |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 131 ms | 73.9 ms | -43.7% | [-44.0%, -43.5%] | +0.0% | faster | device 0.6x faster than the host (was 0.8x) |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.31 ms | 9.31 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 12.6x faster than the host (was 11.2x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.92 ms | 5.92 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 9.9x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.7 ms | 96.7 ms | +0.0% | [-1.1%, +1.2%] | - | ~ | device 3.5x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 63.5 ms | 63.6 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 3.2x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 30.1 ms | 30.0 ms | -0.4% | [-0.5%, -0.3%] | - | ~ | device 5.9x faster than the host (was 4.9x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.97 ms | 10.0 ms | +0.4% | [+0.3%, +0.5%] | - | ~ | device 6.9x faster than the host (was 7.3x); surface/hit 2.99x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.1 ms | 59.1 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.0x faster than the host (was 2.2x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host (was 1.6x); surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 784 ms | 783 ms | -0.2% | [-1.2%, +0.9%] | - | ~ | device 0.4x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 531 ms | 530 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 319 ms | 312 ms | -2.2% | [-3.9%, -0.4%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 129 ms | 127 ms | -1.2% | [-1.2%, -1.1%] | - | ~ | device 0.6x faster than the host; surface/hit 2.46x |
| `Tape/csg/signedDistance/float/hostdevice` | 228 µs | 229 µs | +0.3% | [+0.1%, +0.5%] | - | ~ | device 10.7x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.8 µs | 47.8 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 23.7x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 378 µs | 379 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 12.0x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.55 ms | 1.55 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 9.2x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.2 µs | 76.1 µs | +1.2% | [+0.0%, +2.3%] | - | ~ | device 6.8x faster than the host (was 7.1x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 48.1 µs | 47.9 µs | -0.5% | [-1.9%, +1.0%] | - | ~ | device 5.1x faster than the host (was 4.7x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 654 µs | 653 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 10.5x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 11.8x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 509 µs | 508 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 7.1x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.3 µs | 48.0 µs | -0.5% | [-1.1%, +0.1%] | - | ~ | device 27.3x faster than the host (was 26.1x) |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 859 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 3.1x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.73 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 2.7x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.64 ms | 6.63 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 3.0x faster than the host (was 3.1x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 2.4x faster than the host (was 2.1x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.12 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.58 ms | 1.59 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 8.2x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.80 ms | 3.80 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.50 ms | 6.51 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.7 ms | 17.7 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.21 ms | 3.19 ms | -0.7% | [-1.1%, -0.3%] | - | ~ | device 2.5x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 3.83 ms | 3.85 ms | +0.4% | [+0.0%, +0.9%] | - | ~ | device 3.6x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 195 µs | 194 µs | -0.2% | [-0.7%, +0.4%] | - | ~ | device 2.0x faster than the host (was 2.2x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 869 µs | 874 µs | +0.6% | [+0.4%, +0.7%] | - | ~ | device 1.0x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.17 ms | 2.19 ms | +0.9% | [+0.6%, +1.2%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.03 ms | 5.04 ms | +0.2% | [-0.3%, +0.6%] | - | ~ | device 1.6x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 7.00 ms | 6.96 ms | -0.5% | [-1.2%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 262 µs | 261 µs | -0.4% | [-0.5%, -0.3%] | - | ~ | device 1.7x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.28 ms | 1.28 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.47 ms | 3.49 ms | +0.6% | [+0.3%, +0.8%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5197.7 s → 5171.0 s (-0.5%), the largest peak 5394 MB → 5412 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 13.8 s | -1.2% | 635 MB | 637 MB | +0.3% | ~ |
| `BVHRefit` | 7.3 s | 7.4 s | +0.8% | 538 MB | 538 MB | +0.1% | ~ |
| `BVHUnion` | 26.0 s | 25.9 s | -0.1% | 1059 MB | 1060 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.5 s | 11.5 s | -0.4% | 653 MB | 654 MB | +0.2% | ~ |
| `ClosestPrimitive` | 110.2 s | 110.8 s | +0.5% | 1548 MB | 1554 MB | +0.4% | ~ |
| `ClosestSurface` | 141.7 s | 140.9 s | -0.6% | 1424 MB | 1430 MB | +0.4% | ~ |
| `ConnectedComponents` | 22.5 s | 22.2 s | -1.6% | 1050 MB | 1053 MB | +0.4% | ~ |
| `Domain` | 54.3 s | 54.3 s | -0.0% | 1125 MB | 1127 MB | +0.2% | ~ |
| `DomainObject` | 52.7 s | 52.3 s | -0.7% | 1058 MB | 1062 MB | +0.4% | ~ |
| `EBGrid` | 20.3 s | 20.3 s | -0.2% | 784 MB | 784 MB | +0.1% | ~ |
| `Fused` | 54.5 s | 54.2 s | -0.5% | 1278 MB | 1282 MB | +0.3% | ~ |
| `LaunchTuning` | 455.6 s | 447.9 s | -1.7% | 3082 MB | 3105 MB | +0.7% | ~ |
| `Mesh` | 22.1 s | 22.4 s | +1.7% | 841 MB | 841 MB | -0.0% | ~ |
| `MeshCSG` | 360.9 s | 355.5 s | -1.5% | 4936 MB | 4947 MB | +0.2% | ~ |
| `MeshClosestPoint` | 19.4 s | 19.7 s | +1.4% | 793 MB | 794 MB | +0.1% | ~ |
| `MeshIngest` | 10.9 s | 11.1 s | +2.0% | 568 MB | 568 MB | +0.1% | ~ |
| `MeshReconcile` | 10.9 s | 10.8 s | -1.2% | 545 MB | 546 MB | +0.0% | ~ |
| `MeshTape` | 673.4 s | 675.4 s | +0.3% | 5394 MB | 5412 MB | +0.3% | ~ |
| `PointCloud` | 13.0 s | 13.3 s | +2.6% | 598 MB | 598 MB | +0.1% | ~ |
| `PointCloudBVHBuild` | 7.5 s | 7.6 s | +1.4% | 538 MB | 538 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 7.0 s | 6.7 s | -3.3% | 538 MB | 538 MB | +0.1% | ~ |
| `QueryOrder` | 16.6 s | 16.4 s | -0.7% | 725 MB | 725 MB | +0.0% | ~ |
| `Ray` | 165.8 s | 164.6 s | -0.7% | 3003 MB | 3023 MB | +0.6% | ~ |
| `RayCSG` | 196.0 s | 197.5 s | +0.8% | 3266 MB | 3216 MB | -1.5% | ~ |
| `RayCombs` | - | 189.6 s | | - | 3068 MB | | new |
| `RayCrossing` | 392.3 s | 391.7 s | -0.2% | 3257 MB | 3214 MB | -1.3% | ~ |
| `RayParticles` | 418.0 s | 415.4 s | -0.6% | 4711 MB | 4734 MB | +0.5% | ~ |
| `RayShell` | 240.2 s | 239.7 s | -0.2% | 4478 MB | 4499 MB | +0.5% | ~ |
| `Regions` | 321.7 s | 320.9 s | -0.3% | 3344 MB | 3362 MB | +0.5% | ~ |
| `Render` | 237.1 s | 237.5 s | +0.2% | 4746 MB | 4756 MB | +0.2% | ~ |
| `RenderSection` | 255.5 s | 253.4 s | -0.8% | 5156 MB | 5174 MB | +0.3% | ~ |
| `ShapeFamilies` | 24.6 s | 23.8 s | -3.5% | 605 MB | 605 MB | +0.1% | ~ |
| `Shapes` | 24.7 s | 22.7 s | -8.0% | 618 MB | 619 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.5 s | 9.1 s | -4.1% | 538 MB | 539 MB | +0.1% | ~ |
| `SphereCloudRays` | 157.4 s | 157.4 s | -0.0% | 3257 MB | 3152 MB | -3.2% | ~ |
| `SphereContacts` | 8.0 s | 8.3 s | +2.9% | 538 MB | 538 MB | +0.1% | ~ |
| `SurfaceParts` | 335.6 s | 333.6 s | -0.6% | 3399 MB | 3490 MB | +2.7% | ~ |
| `Tape` | 58.6 s | 59.5 s | +1.5% | 1091 MB | 1095 MB | +0.4% | ~ |
| `TapeBVHUnion` | 42.3 s | 42.3 s | -0.0% | 1032 MB | 1036 MB | +0.4% | ~ |
| `Weld` | 198.2 s | 193.2 s | -2.5% | 3409 MB | 3427 MB | +0.5% | ~ |
| **all, in both** | 5197.7 s | 5171.0 s | -0.5% | 5394 MB | 5412 MB | +0.3% | ~ |

Device kernels: 242 in both, 58 changed (3 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 6 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> cons…` | 255 → 40 | 16736 → 18128 | 174/236 → 646/1024 | **registers spills** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const, …` | 40 → 255 | 12672 → 11728 | 238/404 → 114/140 | **registers** |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::CombineOp<fal…` | 126 → 124 | 2896 → 2960 | 0/0 → 0/0 | **registers** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17168 → 17520 | 186/236 → 186/236 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11920 → 12064 | 114/140 → 114/140 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 80 → 80 | 17552 → 17872 | 298/508 → 298/508 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 80 → 80 | 12400 → 12576 | 126/140 → 126/140 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 128 → 128 | 17360 → 17696 | 186/236 → 186/236 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 128 → 128 | 12144 → 12320 | 114/140 → 114/140 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17280 → 17616 | 190/236 → 190/236 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11984 → 12208 | 114/140 → 114/140 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19568 → 19888 | 1532/1476 → 1532/1476 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13744 → 13872 | 1428/1172 → 1428/1172 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16432 → 16752 | 48/36 → 48/36 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 11536 → 11712 | 40/28 → 40/28 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, RegionView<Tape<double, TriMeshS…` | 168 → 168 | 17168 → 17488 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17280 → 17616 | 190/236 → 190/236 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, RegionView<Tape<float, TriMeshSDF…` | 168 → 168 | 12128 → 12336 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11984 → 12208 | 114/140 → 114/140 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20784 → 21104 | 2972/2404 → 2972/2404 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19568 → 19888 | 1532/1476 → 1532/1476 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15024 → 15152 | 3316/2340 → 3316/2340 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13744 → 13872 | 1428/1172 → 1428/1172 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17168 → 17520 | 186/236 → 186/236 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11904 → 12064 | 114/140 → 114/140 | ~ |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17072 → 17408 | 172/168 → 172/168 | ~ |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11824 → 11984 | 140/140 → 140/140 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16240 → 16560 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double> >, Vec3T<doubl…` | 168 → 168 | 16320 → 16640 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 11488 → 11648 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float> >, Vec3T<float> …` | 168 → 168 | 11408 → 11568 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17072 → 17424 | 190/236 → 190/236 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17184 → 17504 | 186/236 → 186/236 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11936 → 12128 | 114/140 → 114/140 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 11856 → 12016 | 114/140 → 114/140 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 18960 → 19296 | 246/224 → 246/224 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 18768 → 19088 | 258/224 → 258/224 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13360 → 13552 | 178/168 → 178/168 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13168 → 13360 | 178/168 → 178/168 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TapeFeature::ExactO…` | 168 → 168 | 19152 → 19472 | 236/240 → 236/240 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TapeFeature::ExactOff…` | 168 → 168 | 13440 → 13584 | 172/184 → 172/184 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, false>, Vec3T<double> const, Reg…` | 168 → 168 | 17168 → 17520 | 186/212 → 186/212 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, true>, Vec3T<double> const, Regi…` | 168 → 168 | 17040 → 17360 | 8/8 → 8/8 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, false>, Vec3T<float> const, Regio…` | 168 → 168 | 11904 → 12064 | 114/128 → 114/128 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, true>, Vec3T<float> const, Region…` | 168 → 168 | 12000 → 12160 | 8/8 → 8/8 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 19440 → 19760 | 1476/1412 → 1476/1412 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 13616 → 13744 | 1428/1172 → 1428/1172 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 20720 → 21040 | 2972/2452 → 2972/2452 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 14896 → 15088 | 3304/2332 → 3268/2332 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, SphereCloudBVH<doub…` | 168 → 168 | 17168 → 17504 | 158/128 → 158/128 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Fused::Node<Fused::CombineOp<fals…` | 86 → 86 | 2312 → 2400 | 0/0 → 0/0 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, SphereCloudBVH<float,…` | 168 → 168 | 11904 → 12064 | 102/96 → 102/96 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17280 → 17616 | 190/212 → 190/212 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17232 → 17552 | 310/348 → 310/348 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12000 → 12176 | 114/128 → 114/128 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 11920 → 12112 | 198/224 → 198/224 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)3>, Vec3T<double> const,…` | 168 → 168 | 17104 → 17424 | 424/340 → 424/340 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<float, (Operation)3>, Vec3T<float> const, A…` | 168 → 168 | 12048 → 12224 | 356/272 → 356/272 | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (11 cases): DomainObject/partsOwn/labels/double/hostdevice, LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice, LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice, MeshCSG/smooth-fused/frame/double/hostdevice, Ray/csg-fused/firstHit-morton/float/hostdevice, RayCSG/crowd-tape/firstHit-morton/float/hostdevice, RayCSG/crowd-tape/firstHit-random/float/hostdevice, RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice, RayParticles/armadillo/step-morton/float/hostdevice, Regions/assembly/firstRegionChange/float/hostdevice, Regions/assembly/firstHit/float/hostdevice

These probes compiled to the same code on both sides and were not run (164 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/RayCombs/main.cpp

<!-- END receipt cuda -->
