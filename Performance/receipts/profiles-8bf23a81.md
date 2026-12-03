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
head: a8f2428b
head-fingerprint: 8bf23a815549cc31ec99a192f6ad035e33dab9c6
cases: 206
rounds: 2
reps: 3
date: 2026-12-03
-->

## Host comparison: green

**Accepted:** -

`a8f2428b` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-03.

**VERDICT: no regression (0 major, 0 minor across 206 cases)**

Performance comparison: 0 major, 0 minor, 5 faster, 0 differ, 0 lost, 206 cases

- base: db8db8d0 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: a8f2428b (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 27.2 ms | 26.4 ms | -3.2% | [-34.0%, +41.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 55.0 ms | 55.3 ms | +0.5% | [-30.8%, +46.3%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 112 ms | 127 ms | +13.5% | [-16.4%, +47.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 29.0 ms | 28.0 ms | -3.6% | [-34.4%, +40.6%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 61.3 ms | 58.9 ms | -4.0% | [-31.9%, +36.0%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 159 ms | 138 ms | -12.8% | [-32.9%, +17.8%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 210 ms | 207 ms | -1.9% | [-32.8%, +44.4%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 105 ms | 109 ms | +3.8% | [-29.5%, +51.0%] | +0.0% | ~ | surface/leaf 1.90x (was 2.00x) |
| `ClosestSurface/union/closestSurface/float/host` | 265 ms | 267 ms | +0.7% | [-34.9%, +54.5%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 129 ms | 132 ms | +2.2% | [-37.5%, +66.8%] | +0.0% | ~ | surface/leaf 2.02x |
| `ClosestSurface/cloud/closestSurface/double/host` | 243 ms | 247 ms | +1.6% | [-30.2%, +48.0%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 116 ms | 118 ms | +1.2% | [-29.2%, +44.2%] | +0.0% | ~ | surface/leaf 2.10x |
| `ClosestSurface/union/closestSurface/double/host` | 295 ms | 303 ms | +2.5% | [-33.1%, +59.6%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 150 ms | 150 ms | -0.4% | [-36.9%, +58.4%] | +0.0% | ~ | surface/leaf 2.02x |
| `ConnectedComponents/shells/build-coarse/float/host` | 271 ms | 258 ms | -5.0% | [-44.1%, +61.2%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 1.12 s | 846 ms | -24.3% | [-39.4%, -1.5%] | +0.0% | faster |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 258 ms | 261 ms | +1.4% | [-42.3%, +73.6%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 685 ms | 678 ms | -1.0% | [-10.8%, +26.1%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 22.4 ms | 22.6 ms | +0.7% | [-42.2%, +75.8%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 11.3 ms | 11.2 ms | -0.4% | [-45.0%, +81.2%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.98 ms | 1.99 ms | +0.7% | [-36.5%, +59.7%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 23.3 ms | 22.7 ms | -2.4% | [-46.7%, +78.3%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 11.8 ms | 11.5 ms | -2.5% | [-46.2%, +77.4%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 2.03 ms | 1.99 ms | -1.7% | [-39.7%, +62.3%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 67.1 ms | 67.7 ms | +0.9% | [-47.9%, +98.4%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 35.3 ms | 35.0 ms | -0.8% | [-48.7%, +92.3%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 860 µs | 874 µs | +1.6% | [-43.6%, +81.6%] | +0.0% | ~ | whole/own 77.43x |
| `DomainObject/partsOwn/labelAt/float/host` | 562 µs | 450 µs | -20.0% | [-42.1%, +2.8%] | +0.0% | ~ | whole/own 77.89x (was 62.82x) |
| `DomainObject/partsWhole/labels/double/host` | 90.3 ms | 88.2 ms | -2.3% | [-5.1%, +0.7%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 48.6 ms | 49.7 ms | +2.1% | [+1.2%, +3.0%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 930 µs | 929 µs | -0.1% | [-41.5%, +70.4%] | +0.0% | ~ | whole/own 94.97x |
| `DomainObject/partsOwn/labelAt/double/host` | 483 µs | 483 µs | -0.1% | [-38.4%, +62.7%] | +0.0% | ~ | whole/own 102.88x |
| `Fused/csg/signedDistance/float/host` | 5.91 ms | 5.92 ms | +0.3% | [-19.9%, +25.5%] | - | ~ | tape/fused 2.86x |
| `Fused/smooth/signedDistance/float/host` | 15.5 ms | 15.5 ms | -0.0% | [-13.1%, +15.0%] | - | ~ | tape/fused 2.01x |
| `Fused/chain16/signedDistance/float/host` | 1.12 ms | 1.14 ms | +1.1% | [+0.3%, +2.0%] | - | ~ | tape/fused 15.27x (was 15.78x) |
| `Fused/drilled-mesh/signedDistance/float/host` | 74.4 ms | 71.3 ms | -4.2% | [-16.7%, +10.6%] | +0.0% | ~ | tape/fused 1.03x (was 0.96x) |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 71.4 ms | 73.7 ms | +3.3% | [-7.3%, +15.3%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 5.23 ms | 5.24 ms | +0.3% | [-2.8%, +3.5%] | - | ~ | tape/fused 2.64x |
| `Fused/smooth/signedDistance/double/host` | 14.4 ms | 14.4 ms | +0.0% | [-2.4%, +2.5%] | - | ~ | tape/fused 1.96x |
| `Fused/chain16/signedDistance/double/host` | 4.36 ms | 4.36 ms | -0.1% | [-2.4%, +2.3%] | - | ~ | tape/fused 4.01x |
| `Fused/drilled-mesh/signedDistance/double/host` | 96.6 ms | 107 ms | +11.0% | [-15.2%, +42.3%] | +0.0% | ~ | tape/fused 1.03x (was 1.12x) |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 108 ms | 111 ms | +2.3% | [-30.5%, +48.4%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 42.4 ms | 42.0 ms | -1.0% | [-35.5%, +53.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 24.5 ms | 24.9 ms | +1.4% | [-37.9%, +64.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 568 ms | 471 ms | -17.0% | [-35.5%, +10.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 281 ms | 285 ms | +1.4% | [-4.2%, +7.4%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 113 ms | 111 ms | -1.8% | [-15.3%, +14.8%] | +0.0% | ~ | tape/fused 4.23x (was 5.01x) |
| `MeshCSG/smooth-fused/frame/float/host` | 92.0 ms | 112 ms | +21.2% | [-7.6%, +53.0%] | +0.0% | ~ | tape/fused 2.55x (was 3.05x) |
| `MeshCSG/union-tape/firstHit/double/host` | 45.7 ms | 46.1 ms | +0.8% | [-45.6%, +89.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 27.0 ms | 27.1 ms | +0.4% | [-47.8%, +90.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 552 ms | 457 ms | -17.1% | [-29.1%, -4.8%] | +0.0% | faster |  |
| `MeshCSG/smooth-tape/frame/double/host` | 246 ms | 246 ms | -0.1% | [-2.7%, +9.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 112 ms | 105 ms | -6.7% | [-11.7%, -1.5%] | +0.0% | faster | tape/fused 4.37x (was 4.92x) |
| `MeshCSG/smooth-fused/frame/double/host` | 117 ms | 100 ms | -14.5% | [-34.9%, +16.7%] | +0.0% | ~ | tape/fused 2.45x (was 2.09x) |
| `MeshTape/mesh/firstHit/float/host` | 61.6 ms | 61.0 ms | -1.1% | [-18.2%, +19.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 60.3 ms | 60.6 ms | +0.5% | [-21.2%, +28.7%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 27.2 ms | 26.4 ms | -3.0% | [-38.7%, +53.5%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 115 ms | 116 ms | +0.4% | [-43.0%, +75.6%] | +0.0% | ~ | mesh/tape 0.53x |
| `MeshTape/tape/firstCrossing/float/host` | 60.1 ms | 61.8 ms | +2.9% | [-22.2%, +35.6%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 27.9 ms | 27.9 ms | +0.0% | [-13.6%, +15.8%] | +0.0% | ~ | mesh/tape 0.95x (was 0.97x) |
| `MeshTape/view/firstHit/float/host` | 86.5 ms | 97.2 ms | +12.4% | [-1.3%, +26.2%] | +0.0% | ~ | mesh/view 0.63x (was 0.71x) |
| `MeshTape/view/frame/float/host` | 27.7 ms | 27.1 ms | -2.3% | [-5.0%, +0.6%] | +0.0% | ~ | mesh/view 0.97x |
| `MeshTape/mesh/firstHit/double/host` | 58.5 ms | 75.2 ms | +28.5% | [-5.8%, +64.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 57.8 ms | 57.9 ms | +0.2% | [-3.0%, +3.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 21.3 ms | 21.1 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 93.3 ms | 92.2 ms | -1.2% | [-2.7%, +0.4%] | +0.0% | ~ | mesh/tape 0.82x (was 0.63x) |
| `MeshTape/tape/firstCrossing/double/host` | 61.8 ms | 61.8 ms | +0.0% | [-10.2%, +11.4%] | +0.0% | ~ | mesh/tape 0.94x |
| `MeshTape/tape/frame/double/host` | 36.0 ms | 29.8 ms | -17.2% | [-33.5%, +7.6%] | +0.0% | ~ | mesh/tape 0.71x (was 0.59x) |
| `MeshTape/view/firstHit/double/host` | 113 ms | 112 ms | -0.3% | [-18.9%, +22.9%] | +0.0% | ~ | mesh/view 0.67x (was 0.52x) |
| `MeshTape/view/frame/double/host` | 41.7 ms | 42.2 ms | +1.3% | [-39.5%, +68.6%] | +0.0% | ~ | mesh/view 0.50x |
| `Profiles/nozzle-turned/signedDistance/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/double/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | - | - | - | - | - | new |  |
| `Ray/mesh/firstHit/float/host` | 60.6 ms | 60.9 ms | +0.4% | [-19.7%, +25.4%] | +0.0% | ~ | hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled/float/host` | 57.1 ms | 57.4 ms | +0.4% | [-19.3%, +24.7%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 49.0 ms | 49.5 ms | +1.0% | [-23.4%, +32.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 122 ms | 118 ms | -3.3% | [-43.6%, +67.0%] | +0.0% | ~ | triangles/polygons 0.52x (was 0.50x) |
| `Ray/mesh-polygons/intersects/float/host` | 99.9 ms | 102 ms | +2.0% | [-43.6%, +80.9%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.55 ms | 5.72 ms | +3.0% | [-6.0%, +12.8%] | - | ~ | tape/fused 1.41x |
| `Ray/csg-tape/firstHit/float/host` | 7.99 ms | 8.07 ms | +1.0% | [-9.6%, +13.0%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 78.5 ms | 80.5 ms | +2.6% | [-40.1%, +74.9%] | +0.0% | ~ | hand/api 0.82x |
| `Ray/mesh/firstHit-handrolled/double/host` | 66.1 ms | 65.9 ms | -0.3% | [-28.2%, +38.6%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 64.2 ms | 56.1 ms | -12.6% | [-41.0%, +34.9%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 136 ms | 157 ms | +15.6% | [-40.1%, +107.3%] | +0.0% | ~ | triangles/polygons 0.51x (was 0.58x) |
| `Ray/mesh-polygons/intersects/double/host` | 110 ms | 120 ms | +8.7% | [-29.3%, +69.8%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.85 ms | 5.79 ms | -1.1% | [-8.8%, +7.4%] | - | ~ | tape/fused 1.46x |
| `Ray/csg-tape/firstHit/double/host` | 8.36 ms | 8.43 ms | +0.8% | [-8.7%, +11.5%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 18.5 ms | 18.1 ms | -2.3% | [-11.9%, +8.3%] | - | ~ | marched/traced 7.06x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 127 ms | 128 ms | +0.4% | [-9.5%, +11.3%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 23.5 ms | 23.5 ms | -0.1% | [-8.4%, +8.9%] | +0.0% | ~ | marched/traced 6.65x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 156 ms | 156 ms | -0.3% | [-10.8%, +11.4%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 37.7 ms | 38.4 ms | +1.7% | [-6.9%, +11.0%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 20.1 ms | 20.3 ms | +1.3% | [-9.5%, +13.4%] | - | ~ | marched/traced 6.62x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 137 ms | 135 ms | -1.4% | [-10.0%, +7.9%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 25.1 ms | 25.5 ms | +1.5% | [-6.8%, +10.5%] | +0.0% | ~ | marched/traced 6.41x (was 6.64x) |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 167 ms | 163 ms | -2.0% | [-12.1%, +9.3%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 40.8 ms | 41.8 ms | +2.3% | [-9.3%, +15.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 60.4 ms | 59.3 ms | -1.8% | [-24.7%, +28.5%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 59.4 ms | 70.4 ms | +18.4% | [-22.0%, +72.4%] | +0.0% | ~ | hit/crossing 0.84x (was 1.02x) |
| `RayCrossing/csg-tape/firstHit/float/host` | 8.22 ms | 7.94 ms | -3.4% | [-14.4%, +9.1%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.44 ms | 6.62 ms | +2.9% | [-11.3%, +18.9%] | +0.0% | ~ | hit/crossing 1.20x (was 1.28x) |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 221 ms | 223 ms | +0.9% | [-26.2%, +37.6%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 199 ms | 198 ms | -0.6% | [-28.3%, +38.5%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 89.7 ms | 86.0 ms | -4.1% | [-33.1%, +38.9%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 71.4 ms | 73.6 ms | +3.1% | [-28.1%, +46.8%] | +0.0% | ~ | hit/crossing 1.17x (was 1.26x) |
| `RayCrossing/mesh/firstHit/double/host` | 52.9 ms | 52.9 ms | -0.1% | [-0.5%, +3.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 54.7 ms | 55.0 ms | +0.5% | [-5.5%, +6.9%] | +0.0% | ~ | hit/crossing 0.96x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.89 ms | 7.92 ms | +0.4% | [-0.6%, +1.3%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.32 ms | 6.27 ms | -0.7% | [-1.5%, +0.1%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 227 ms | 211 ms | -7.0% | [-12.4%, -0.9%] | +0.0% | faster |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 187 ms | 195 ms | +4.6% | [-2.9%, +12.5%] | +0.0% | ~ | hit/crossing 1.08x (was 1.21x) |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 81.9 ms | 83.7 ms | +2.2% | [-9.3%, +14.9%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 68.0 ms | 69.6 ms | +2.3% | [-9.8%, +15.6%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.4 ms | 11.3 ms | -1.0% | [-4.5%, +2.6%] | +0.0% | ~ | marched/traced 4.79x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 53.8 ms | 54.2 ms | +0.7% | [-6.9%, +8.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.11 ms | 8.09 ms | -0.3% | [-3.3%, +2.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 2.01 ms | 2.01 ms | +0.1% | [-2.4%, +2.6%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.97 ms | 6.77 ms | -2.9% | [-3.7%, -2.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 12.0 ms | 12.2 ms | +1.6% | [-3.4%, +6.8%] | +0.0% | ~ | marched/traced 5.56x (was 5.25x) |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 63.1 ms | 67.9 ms | +7.6% | [-1.1%, +17.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.81 ms | 8.82 ms | +0.0% | [-3.6%, +3.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.09 ms | 2.08 ms | -0.2% | [-5.7%, +5.7%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.14 ms | 7.21 ms | +0.9% | [+0.1%, +1.8%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 250 ms | 242 ms | -3.0% | [-8.3%, +2.8%] | +0.0% | ~ | marched/traced 1.39x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 337 ms | 336 ms | -0.2% | [-3.9%, +3.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 244 ms | 244 ms | +0.3% | [-3.8%, +4.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 258 ms | 260 ms | +0.9% | [-2.6%, +4.5%] | +0.0% | ~ | marched/traced 1.49x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 388 ms | 387 ms | -0.2% | [-8.9%, +9.2%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 253 ms | 253 ms | +0.0% | [-3.4%, +3.7%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.33 ms | 7.40 ms | +0.9% | [-0.4%, +2.3%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.8 ms | 11.9 ms | +1.0% | [-0.6%, +2.7%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 269 ms | 268 ms | -0.2% | [-1.8%, +1.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.8 ms | 12.6 ms | -1.6% | [-2.5%, -0.7%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.9 ms | 30.6 ms | -1.1% | [-3.4%, +1.3%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.2 ms | 22.3 ms | +0.5% | [-0.7%, +1.7%] | +0.0% | ~ | regions/hit 1.37x |
| `Regions/particles/region/double/host` | 7.66 ms | 7.58 ms | -1.1% | [-1.9%, -0.3%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.4 ms | 12.5 ms | +0.6% | [-0.8%, +2.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 285 ms | 285 ms | -0.2% | [-1.8%, +1.5%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 14.1 ms | 13.0 ms | -7.8% | [-16.7%, +2.7%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.4 ms | 33.2 ms | +2.5% | [+0.9%, +4.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 28.7 ms | 28.9 ms | +0.7% | [-29.8%, +44.1%] | +0.0% | ~ | regions/hit 1.15x |
| `Render/csg/frame/float/host` | 17.4 ms | 13.3 ms | -23.8% | [-40.1%, +3.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.2 ms | +1.2% | [+0.3%, +2.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 20.3 ms | 20.4 ms | +0.6% | [-1.2%, +2.4%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.0 ms | 14.1 ms | +0.8% | [-1.4%, +3.1%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.0 ms | 13.9 ms | -0.5% | [-2.9%, +2.0%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 21.0 ms | 20.9 ms | -0.4% | [-5.0%, +4.4%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 74.3 ms | 72.0 ms | -3.2% | [-7.3%, +1.1%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 74.6 ms | 74.8 ms | +0.3% | [-3.3%, +3.9%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 78.0 ms | 77.0 ms | -1.3% | [-8.2%, +6.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 307 ms | 308 ms | +0.3% | [-6.4%, +7.4%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 308 ms | 308 ms | +0.2% | [-6.1%, +7.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 92.6 ms | 91.7 ms | -0.9% | [-13.5%, +13.7%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 363 ms | 364 ms | +0.5% | [-10.7%, +13.0%] | +0.0% | ~ | tape/fused 1.03x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 366 ms | 374 ms | +2.1% | [-12.0%, +18.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 147 ms | 146 ms | -0.3% | [-4.2%, +3.8%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 91.7 ms | 91.3 ms | -0.4% | [-4.8%, +4.2%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 147 ms | 148 ms | +1.1% | [-20.0%, +27.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 87.3 ms | 86.8 ms | -0.6% | [-28.9%, +39.4%] | +0.0% | ~ | surface/leaf 1.71x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 71.7 ms | 71.9 ms | +0.3% | [-25.2%, +34.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 41.3 ms | 41.8 ms | +1.2% | [-29.3%, +44.3%] | +0.0% | ~ | surface/hit 1.72x |
| `SurfaceParts/boxes/closestSurface/double/host` | 156 ms | 153 ms | -1.9% | [-14.2%, +12.2%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 96.8 ms | 96.7 ms | -0.1% | [-12.0%, +13.4%] | +0.0% | ~ | surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 181 ms | 183 ms | +0.9% | [-34.4%, +54.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 105 ms | 120 ms | +13.9% | [-37.0%, +94.7%] | +0.0% | ~ | surface/leaf 1.53x (was 1.73x) |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 101 ms | 99.5 ms | -1.1% | [-48.4%, +89.5%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 57.0 ms | 48.0 ms | -15.8% | [-48.2%, +46.0%] | +0.0% | ~ | surface/hit 2.07x (was 1.76x) |
| `Tape/csg/signedDistance/float/host` | 16.9 ms | 16.9 ms | +0.2% | [-38.0%, +61.6%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 5.54 ms | 5.45 ms | -1.6% | [-30.1%, +39.0%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 31.5 ms | 31.2 ms | -1.0% | [-34.7%, +49.3%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 49.9 ms | 50.0 ms | +0.1% | [-33.6%, +50.7%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 2.73 ms | 2.76 ms | +1.0% | [-52.9%, +116.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 172 µs | 189 µs | +9.9% | [-34.1%, +76.4%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 45.9 ms | 32.1 ms | -30.1% | [-51.1%, +13.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.98 ms | 5.97 ms | -0.2% | [-10.2%, +11.0%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 17.7 ms | 17.3 ms | -2.1% | [-11.9%, +8.5%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.93 ms | 4.91 ms | -0.3% | [-10.0%, +10.5%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 14.1 ms | 13.9 ms | -1.4% | [-13.0%, +11.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.89 ms | 4.92 ms | +0.6% | [-10.8%, +13.7%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 28.7 ms | 28.4 ms | -1.4% | [-14.4%, +13.7%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 44.7 ms | 44.6 ms | -0.3% | [-12.3%, +13.3%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.84 ms | 1.83 ms | -0.7% | [-12.0%, +12.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 398 µs | 346 µs | -13.0% | [-48.4%, +47.4%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 31.8 ms | 32.0 ms | +0.4% | [-11.2%, +13.6%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 8.16 ms | 8.06 ms | -1.2% | [-10.4%, +9.1%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 17.3 ms | 17.5 ms | +1.0% | [-10.3%, +13.5%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 8.20 ms | 8.16 ms | -0.4% | [-10.2%, +10.4%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 45.0 ms | 44.7 ms | -0.5% | [-12.7%, +13.3%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 232 ms | 232 ms | +0.0% | [-12.0%, +13.7%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 46.7 ms | 45.5 ms | -2.5% | [-15.1%, +11.9%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 229 ms | 230 ms | +0.7% | [-12.2%, +15.3%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 8.24 ms | 8.22 ms | -0.2% | [-10.8%, +11.6%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 13.1 ms | 13.2 ms | +0.4% | [-9.5%, +11.5%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 432 µs | 430 µs | -0.5% | [-10.7%, +11.0%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 977 µs | 969 µs | -0.8% | [-10.8%, +10.3%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 4.01 ms | 4.02 ms | +0.2% | [-11.3%, +13.0%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.75 ms | 8.75 ms | -0.0% | [-10.5%, +11.7%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 14.4 ms | 14.0 ms | -3.0% | [-10.1%, +4.5%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 558 µs | 441 µs | -20.9% | [-36.0%, -0.1%] | +0.0% | faster |  |
| `Weld/blocks/closestSurface/double/host` | 947 µs | 953 µs | +0.7% | [-0.7%, +6.0%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.35 ms | 4.32 ms | -0.8% | [-10.3%, +9.7%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 1049.3 s → 1527.7 s (+45.6%), the largest peak 1620 MB → 1622 MB; 36 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.9 s | 12.1 s | +21.9% | 606 MB | 619 MB | +2.0% | **minor** |
| `BVHRefit` | 4.5 s | 4.9 s | +8.8% | 518 MB | 521 MB | +0.5% | ~ |
| `BVHUnion` | 19.8 s | 31.7 s | +59.9% | 964 MB | 966 MB | +0.2% | **MAJOR** |
| `BVHUnionMixed` | 7.9 s | 9.8 s | +24.4% | 585 MB | 605 MB | +3.5% | ~ |
| `ClosestPrimitive` | 33.2 s | 55.9 s | +68.7% | 1314 MB | 1315 MB | +0.1% | **MAJOR** |
| `ClosestSurface` | 30.3 s | 49.4 s | +62.9% | 1340 MB | 1322 MB | -1.3% | **MAJOR** |
| `ConnectedComponents` | 16.8 s | 27.5 s | +63.8% | 879 MB | 907 MB | +3.2% | **MAJOR** |
| `Domain` | 19.6 s | 32.2 s | +64.8% | 1024 MB | 1020 MB | -0.4% | **MAJOR** |
| `DomainObject` | 17.9 s | 31.8 s | +78.1% | 914 MB | 930 MB | +1.9% | **MAJOR** |
| `EBGrid` | 15.3 s | 27.2 s | +77.8% | 824 MB | 826 MB | +0.2% | **MAJOR** |
| `Fused` | 26.6 s | 49.8 s | +87.6% | 1274 MB | 1292 MB | +1.4% | **MAJOR** |
| `LaunchTuning` | 42.9 s | 77.9 s | +81.6% | 1320 MB | 1325 MB | +0.4% | **MAJOR** |
| `Mesh` | 16.5 s | 29.9 s | +81.0% | 827 MB | 830 MB | +0.3% | **MAJOR** |
| `MeshCSG` | 49.8 s | 81.8 s | +64.4% | 1320 MB | 1332 MB | +0.9% | **MAJOR** |
| `MeshClosestPoint` | 15.0 s | 26.9 s | +79.4% | 825 MB | 828 MB | +0.4% | **MAJOR** |
| `MeshIngest` | 7.6 s | 13.7 s | +79.4% | 620 MB | 586 MB | -5.5% | **MAJOR** |
| `MeshReconcile` | 7.0 s | 13.0 s | +85.0% | 626 MB | 588 MB | -6.0% | **MAJOR** |
| `MeshTape` | 56.0 s | 79.6 s | +42.2% | 1353 MB | 1364 MB | +0.8% | **MAJOR** |
| `PointCloud` | 7.5 s | 13.9 s | +86.5% | 588 MB | 608 MB | +3.5% | **MAJOR** |
| `PointCloudBVHBuild` | 3.9 s | 7.0 s | +80.6% | 482 MB | 486 MB | +0.7% | **MAJOR** |
| `PointCloudHashGridBuild` | 3.5 s | 6.2 s | +77.3% | 457 MB | 460 MB | +0.5% | **MAJOR** |
| `Profiles` | - | 8.7 s | | - | 513 MB | | new |
| `QueryOrder` | 11.5 s | 21.6 s | +87.8% | 733 MB | 736 MB | +0.4% | **MAJOR** |
| `Ray` | 51.4 s | 68.7 s | +33.6% | 1327 MB | 1335 MB | +0.6% | **MAJOR** |
| `RayCSG` | 51.7 s | 62.4 s | +20.7% | 1259 MB | 1262 MB | +0.2% | **minor** |
| `RayCrossing` | 61.6 s | 83.8 s | +36.0% | 1470 MB | 1508 MB | +2.6% | **MAJOR** |
| `RayParticles` | 69.3 s | 88.3 s | +27.5% | 1490 MB | 1522 MB | +2.1% | **MAJOR** |
| `RayShell` | 52.7 s | 66.2 s | +25.5% | 1315 MB | 1318 MB | +0.2% | **MAJOR** |
| `Regions` | 45.0 s | 52.3 s | +16.2% | 1263 MB | 1285 MB | +1.7% | **minor** |
| `Render` | 50.5 s | 62.2 s | +23.1% | 1318 MB | 1322 MB | +0.3% | **minor** |
| `RenderSection` | 42.8 s | 51.1 s | +19.4% | 1231 MB | 1243 MB | +1.0% | **minor** |
| `ShapeFamilies` | 11.2 s | 14.0 s | +25.3% | 585 MB | 587 MB | +0.2% | **MAJOR** |
| `Shapes` | 9.4 s | 14.2 s | +51.3% | 585 MB | 588 MB | +0.4% | **MAJOR** |
| `SphereCloudBVH` | 5.2 s | 8.6 s | +65.7% | 534 MB | 538 MB | +0.8% | **MAJOR** |
| `SphereCloudRays` | 38.2 s | 52.4 s | +37.4% | 1228 MB | 1280 MB | +4.2% | **MAJOR** |
| `SphereContacts` | 4.8 s | 6.8 s | +41.1% | 501 MB | 504 MB | +0.8% | ~ |
| `SurfaceParts` | 54.9 s | 84.8 s | +54.3% | 1620 MB | 1622 MB | +0.1% | **MAJOR** |
| `Tape` | 20.4 s | 31.4 s | +53.8% | 963 MB | 986 MB | +2.4% | **MAJOR** |
| `TapeBVHUnion` | 18.7 s | 27.3 s | +46.0% | 849 MB | 870 MB | +2.5% | **MAJOR** |
| `Weld` | 38.6 s | 49.3 s | +27.8% | 1239 MB | 1258 MB | +1.6% | **MAJOR** |
| **all, in both** | 1049.3 s | 1527.7 s | +45.6% | 1620 MB | 1622 MB | +0.1% | **MAJOR** |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (4 cases): ConnectedComponents/shells/build-fine/double/host, MeshCSG/smooth-tape/frame/double/host, RayCrossing/mesh/firstHit/double/host, Weld/blocks/closestSurface/double/host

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
head: a8f2428b
head-fingerprint: 8bf23a815549cc31ec99a192f6ad035e33dab9c6
cases: 294
rounds: 2
reps: 3
date: 2026-12-03
-->

## Device comparison (CUDA): red

**Accepted:** #1 (one more built-in shape in every tape kernel: the float tape, Regions, Weld and ClosestPrimitive cases, and the double Domain, DomainObject, Weld and LaunchTuning firstHit-b256-r384 cases): "the #1. regression is accepted as a side-effect of the feature"; for the double cases, "accept it same reason as last". #2 (LaunchTuning/csg-tape/firstHit-b128-r0/double): "accept as documented risk and the default launches are flat".

`a8f2428b` against `db8db8d0` (db8db8d0ab906f3247a0064b9c2374ff0cadd7a6), 2026-12-03.

**VERDICT: MAJOR regression in 6 cases; do not merge until it is fixed or accepted (see Flagged above)**

Performance comparison: 6 major, 8 minor, 19 faster, 0 differ, 0 lost, 294 cases

- base: db8db8d0 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: a8f2428b (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 313 µs | 351 µs | +12.2% | [+3.7%, +22.5%] | - | **MAJOR** | device 10.5x faster than the host (was 11.7x) |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.37 ms | 1.42 ms | +3.6% | [-0.8%, +8.3%] | - | ~ | device 5.6x faster than the host (was 5.9x) |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 57.7 ms | 57.6 ms | -0.2% | [-5.2%, +5.0%] | - | ~ | device 3.8x faster than the host (was 3.4x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.20 ms | 1.20 ms | +0.5% | [-16.6%, +21.2%] | - | ~ | device 3.2x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 4.98 ms | 4.99 ms | +0.2% | [-16.5%, +20.3%] | - | ~ | device 1.8x faster than the host (was 1.8x) |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 521 ms | 520 ms | -0.1% | [-2.1%, +2.0%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 20.0 ms | 19.8 ms | -1.2% | [-6.7%, +4.6%] | - | ~ | device 4.6x faster than the host (was 4.1x) |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.43 ms | 8.35 ms | -1.0% | [-1.2%, -0.7%] | - | ~ | device 4.7x faster than the host; surface/leaf 2.37x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 7.9x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.20 ms | 6.23 ms | +0.5% | [+0.4%, +0.6%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.51x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 138 ms | 136 ms | -1.4% | [-14.8%, +14.3%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 54.9 ms | 54.9 ms | -0.0% | [-17.1%, +20.5%] | - | ~ | device 0.8x faster than the host; surface/leaf 2.49x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 66.2 ms | 66.0 ms | -0.3% | [-16.0%, +18.5%] | - | ~ | device 1.9x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 25.8 ms | 25.8 ms | -0.1% | [-16.1%, +19.0%] | - | ~ | device 2.5x faster than the host (was 2.7x); surface/leaf 2.56x |
| `Domain/particles/labels/float/hostdevice` | 3.73 ms | 4.05 ms | +8.7% | [+6.8%, +14.7%] | - | minor | device 3.5x faster than the host (was 3.8x) |
| `Domain/particles/labelAt/float/hostdevice` | 2.92 ms | 2.80 ms | -4.2% | [-6.9%, -1.3%] | - | faster | device 3.5x faster than the host (was 2.5x) |
| `Domain/particles/surfaceGroups/float/hostdevice` | 114 µs | 114 µs | -0.2% | [-0.7%, +0.4%] | - | ~ | device 13.0x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.75 ms | 7.37 ms | -4.9% | [-8.4%, -1.3%] | - | faster | device 2.0x faster than the host (was 1.8x) |
| `Domain/particles/labelAt/double/hostdevice` | 3.53 ms | 3.85 ms | +9.0% | [+5.3%, +18.1%] | - | minor | device 1.9x faster than the host (was 2.0x) |
| `Domain/particles/surfaceGroups/double/hostdevice` | 117 µs | 118 µs | +0.5% | [-2.2%, +3.4%] | - | ~ | device 12.5x faster than the host |
| `DomainObject/partsWhole/labels/float/hostdevice` | 11.4 ms | 12.4 ms | +9.2% | [+3.0%, +14.9%] | - | minor | device 3.6x faster than the host (was 4.0x) |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 9.46 ms | 9.11 ms | -3.7% | [-8.1%, +1.0%] | - | ~ | device 2.6x faster than the host (was 2.5x) |
| `DomainObject/partsOwn/labels/float/hostdevice` | 248 µs | 269 µs | +8.3% | [+6.1%, +17.8%] | - | minor | device 2.4x faster than the host (was 2.7x); whole/own 46.16x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 178 µs | 167 µs | -6.6% | [-14.9%, +2.6%] | - | ~ | device 2.2x faster than the host (was 2.1x); whole/own 54.69x (was 53.04x) |
| `DomainObject/partsWhole/labels/double/hostdevice` | 19.4 ms | 20.5 ms | +5.7% | [+1.6%, +10.0%] | - | minor | device 2.3x faster than the host (was 2.4x) |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 11.2 ms | 12.6 ms | +12.0% | [+5.2%, +14.2%] | - | **MAJOR** | device 2.0x faster than the host (was 2.2x) |
| `DomainObject/partsOwn/labels/double/hostdevice` | 405 µs | 420 µs | +3.7% | [-5.6%, +13.3%] | - | ~ | device 1.7x faster than the host; whole/own 48.81x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 228 µs | 229 µs | +0.5% | [-8.8%, +10.7%] | - | ~ | device 1.6x faster than the host (was 1.8x); whole/own 54.77x (was 49.14x) |
| `Fused/csg/signedDistance/float/hostdevice` | 49.2 µs | 47.8 µs | -2.8% | [-5.0%, -0.5%] | - | ~ | device 23.7x faster than the host (was 22.7x); tape/fused 4.00x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.1 µs | 49.0 µs | -0.2% | [-4.1%, +3.7%] | - | ~ | device 44.8x faster than the host; tape/fused 6.57x |
| `Fused/chain16/signedDistance/float/hostdevice` | 48.3 µs | 52.1 µs | +7.7% | [-1.4%, +16.9%] | - | ~ | device 8.9x faster than the host; tape/fused 9.78x (was 10.51x) |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.5 ms | 17.6 ms | +0.1% | [-2.5%, +2.9%] | - | ~ | device 7.2x faster than the host (was 7.5x); tape/fused 1.78x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.5 ms | 31.2 ms | -0.7% | [-0.9%, -0.6%] | - | ~ | device 4.6x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 740 µs | 740 µs | -0.0% | [-17.1%, +20.6%] | - | ~ | device 1.6x faster than the host (was 1.7x); tape/fused 1.16x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.42 ms | 1.42 ms | +0.0% | [-17.1%, +20.7%] | - | ~ | device 1.8x faster than the host; tape/fused 1.22x |
| `Fused/chain16/signedDistance/double/hostdevice` | 1.92 ms | 1.92 ms | -0.0% | [-17.3%, +20.8%] | - | ~ | device 0.6x faster than the host; tape/fused 1.11x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 272 ms | 273 ms | +0.3% | [-6.1%, +7.1%] | - | ~ | device 0.4x faster than the host; tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 272 ms | 274 ms | +0.6% | [-6.6%, +8.3%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 7.85 ms | 7.84 ms | -0.1% | [-11.6%, +13.1%] | +0.0% | ~ | device 11.3x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.39 ms | 8.29 ms | -1.2% | [-1.9%, -0.5%] | +0.0% | ~ | device 10.7x faster than the host; default/this 0.95x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.19 ms | 8.22 ms | +0.4% | [-0.7%, +1.5%] | +0.0% | ~ | device 10.8x faster than the host (was 12.0x); default/this 0.95x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.21 ms | 8.26 ms | +0.7% | [-0.7%, +2.1%] | +0.0% | ~ | device 11.6x faster than the host (was 10.9x); default/this 0.95x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 709 µs | 690 µs | -2.7% | [-7.0%, +1.9%] | +0.0% | ~ | device 3.7x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.77 ms | 1.79 ms | +1.3% | [+0.3%, +2.4%] | +0.0% | ~ | device 1.4x faster than the host (was 1.5x); default/this 0.39x (was 0.40x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.05 ms | 1.06 ms | +0.7% | [-3.4%, +4.9%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.65x (was 0.68x) |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 819 µs | 832 µs | +1.6% | [-0.9%, +4.3%] | +0.0% | ~ | device 3.1x faster than the host; default/this 0.83x (was 0.87x) |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 746 µs | 742 µs | -0.5% | [-1.1%, +0.1%] | +0.0% | ~ | device 12.0x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 832 µs | 823 µs | -1.1% | [-3.3%, +1.1%] | +0.0% | ~ | device 10.8x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 737 µs | 742 µs | +0.7% | [+0.2%, +1.2%] | +0.0% | ~ | device 12.0x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 727 µs | 729 µs | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ | device 12.0x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 148 ms | 136 ms | -8.1% | [-15.5%, +0.6%] | +0.0% | ~ | device 0.7x faster than the host (was 0.6x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 136 ms | 136 ms | +0.0% | [-2.2%, +2.3%] | +0.0% | ~ | device 0.7x faster than the host; default/this 1.00x (was 1.09x) |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 136 ms | 138 ms | +1.4% | [-2.2%, +5.1%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x (was 1.09x) |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 138 ms | 139 ms | +0.3% | [-1.1%, +1.6%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.98x (was 1.07x) |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.22 ms | 1.23 ms | +0.6% | [-0.1%, +1.4%] | +0.0% | ~ | device 2.2x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 1.31 ms | 2.82 ms | +115.7% | [+95.0%, +142.3%] | +0.0% | **MAJOR** | device 1.0x faster than the host (was 2.0x); default/this 0.44x (was 0.94x) |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.91 ms | 1.94 ms | +1.7% | [-2.3%, +6.0%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.63x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.50 ms | 1.56 ms | +3.7% | [+0.2%, +6.9%] | +0.0% | minor | device 1.7x faster than the host; default/this 0.79x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.26 ms | 7.26 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.34 ms | 7.29 ms | -0.7% | [-1.3%, -0.1%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.20 ms | 7.27 ms | +0.9% | [+0.7%, +1.1%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.31 ms | 7.32 ms | +0.2% | [-28.8%, +12.0%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.04 ms | -1.0% | [-1.4%, -0.5%] | - | ~ | device 5.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.43 ms | 3.44 ms | +0.2% | [-0.5%, +1.0%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.23 ms | 6.30 ms | +1.2% | [+0.5%, +1.9%] | - | ~ | device 4.6x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 56.5 ms | 58.7 ms | +3.9% | [-4.1%, +12.0%] | - | ~ | device 3.5x faster than the host (was 3.6x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.7 ms | 87.3 ms | -5.8% | [-14.2%, +4.0%] | - | ~ | device 2.7x faster than the host (was 2.4x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 228 ms | 228 ms | +0.2% | [-2.5%, +3.0%] | - | ~ | device 3.9x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 27.6 ms | 22.7 ms | -17.6% | [-33.8%, +2.4%] | - | ~ | device 2.2x faster than the host (was 1.8x); tape/fused 2.58x (was 2.05x) |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 24.2 ms | 25.3 ms | +4.6% | [-4.2%, +14.5%] | - | ~ | device 2.4x faster than the host (was 2.4x); tape/fused 3.45x (was 3.83x) |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 61.6 ms | 57.1 ms | -7.4% | [-16.5%, +3.0%] | - | ~ | device 4.7x faster than the host (was 4.4x); tape/fused 4.00x (was 3.70x) |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 17.6 ms | 17.9 ms | +2.0% | [-7.0%, +11.5%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 32.0 ms | 32.3 ms | +1.2% | [-1.7%, +4.1%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 34.7 ms | 36.7 ms | +5.7% | [-1.8%, +13.4%] | - | ~ | device 0.8x faster than the host (was 0.9x) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 604 ms | 560 ms | -7.3% | [-14.5%, +1.0%] | - | ~ | device 0.4x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 904 ms | 917 ms | +1.4% | [-5.1%, +8.3%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 2.12 s | 2.25 s | +6.5% | [-7.4%, +22.5%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 169 ms | 172 ms | +1.5% | [-2.2%, +5.3%] | - | ~ | device 0.3x faster than the host; tape/fused 3.26x (was 3.57x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 300 ms | 318 ms | +6.0% | [-8.0%, +20.6%] | - | ~ | device 0.2x faster than the host; tape/fused 2.89x (was 3.02x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 572 ms | 591 ms | +3.2% | [-2.1%, +8.7%] | - | ~ | device 0.4x faster than the host; tape/fused 3.82x (was 3.70x) |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.24 ms | 1.26 ms | +1.9% | [-11.5%, +17.2%] | - | ~ | device 16.6x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.42 ms | 1.75 ms | +23.6% | [-13.3%, +65.5%] | - | ~ | device 13.2x faster than the host (was 14.7x) |
| `MeshTape/mesh/frame/float/hostdevice` | 2.44 ms | 2.57 ms | +5.6% | [-21.0%, +39.6%] | - | ~ | device 6.9x faster than the host (was 7.2x) |
| `MeshTape/tape/firstHit/float/hostdevice` | 4.76 ms | 4.56 ms | -4.1% | [-41.0%, +58.6%] | - | ~ | device 8.5x faster than the host (was 8.2x); mesh/tape 0.28x (was 0.26x) |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 3.36 ms | 4.01 ms | +19.1% | [-30.1%, +89.6%] | - | ~ | device 6.1x faster than the host (was 6.7x); mesh/tape 0.44x (was 0.42x) |
| `MeshTape/tape/frame/float/hostdevice` | 4.82 ms | 5.52 ms | +14.6% | [-12.3%, +45.9%] | - | ~ | device 4.2x faster than the host (was 4.6x); mesh/tape 0.47x (was 0.51x) |
| `MeshTape/view/firstHit/float/hostdevice` | 4.33 ms | 3.86 ms | -10.9% | [-22.8%, +4.7%] | - | ~ | device 9.5x faster than the host (was 9.0x); mesh/view 0.33x (was 0.29x) |
| `MeshTape/view/frame/float/hostdevice` | 6.46 ms | 6.09 ms | -5.7% | [-13.9%, +3.1%] | - | ~ | device 4.1x faster than the host (was 3.9x); mesh/view 0.42x (was 0.38x) |
| `MeshTape/mesh/firstHit/double/hostdevice` | 31.7 ms | 29.6 ms | -6.4% | [-16.4%, +5.5%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 33.1 ms | 29.7 ms | -10.2% | [-35.7%, +30.5%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `MeshTape/mesh/frame/double/hostdevice` | 24.1 ms | 24.0 ms | -0.3% | [-19.3%, +23.4%] | - | ~ | device 0.8x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 40.6 ms | 39.8 ms | -2.0% | [-17.0%, +16.6%] | - | ~ | device 1.0x faster than the host (was 1.1x); mesh/tape 0.74x (was 0.78x) |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.3 ms | 29.0 ms | -4.0% | [-21.4%, +15.4%] | - | ~ | device 0.8x faster than the host (was 0.7x); mesh/tape 1.02x (was 1.09x) |
| `MeshTape/tape/frame/double/hostdevice` | 30.0 ms | 29.9 ms | -0.5% | [-15.8%, +18.0%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.80x |
| `MeshTape/view/firstHit/double/hostdevice` | 36.4 ms | 36.0 ms | -1.1% | [-3.2%, +1.1%] | - | ~ | device 1.0x faster than the host; mesh/view 0.82x (was 0.87x) |
| `MeshTape/view/frame/double/hostdevice` | 31.0 ms | 31.4 ms | +1.4% | [-5.9%, +9.4%] | - | ~ | device 0.8x faster than the host; mesh/view 0.76x |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | - | - | - | - | - | new |  |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | - | - | - | - | - | new |  |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 605 µs | 599 µs | -0.9% | [-1.8%, -0.0%] | - | ~ | device 20.5x faster than the host; hand/api 1.16x (was 1.24x) |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.37 ms | 1.23 ms | -10.1% | [-26.0%, +11.5%] | - | ~ | device 16.9x faster than the host (was 15.9x); hand/api 1.04x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 750 µs | 696 µs | -7.1% | [-13.4%, -0.6%] | - | faster | device 17.3x faster than the host (was 16.0x) |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.47 ms | 1.29 ms | -12.7% | [-16.6%, -8.7%] | - | faster | device 15.0x faster than the host (was 13.5x) |
| `Ray/mesh/intersects-morton/float/hostdevice` | 634 µs | 627 µs | -1.1% | [-1.6%, -0.5%] | - | ~ | device 16.0x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.25 ms | 1.16 ms | -6.6% | [-13.4%, +1.3%] | - | ~ | device 14.4x faster than the host (was 14.9x) |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.19 ms | +0.1% | [-9.2%, +10.0%] | - | ~ | device 11.9x faster than the host; triangles/polygons 0.50x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.82 ms | 2.52 ms | -10.6% | [-19.9%, +0.9%] | - | ~ | device 9.5x faster than the host (was 8.6x); triangles/polygons 0.49x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.08 ms | +0.7% | [+0.3%, +1.2%] | - | ~ | device 11.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.35 ms | 2.20 ms | -6.6% | [-12.8%, +0.5%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 630 µs | 646 µs | +2.5% | [-3.1%, +9.6%] | - | ~ | device 2.3x faster than the host; tape/fused 1.09x (was 1.15x) |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 760 µs | 805 µs | +6.0% | [-11.7%, +27.3%] | - | ~ | device 2.3x faster than the host (was 2.4x); tape/fused 1.22x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 724 µs | 705 µs | -2.6% | [-7.3%, +2.5%] | - | ~ | device 3.7x faster than the host (was 3.5x) |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 942 µs | 981 µs | +4.1% | [-10.0%, +20.6%] | - | ~ | device 3.1x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 20.3 ms | 21.5 ms | +5.9% | [-14.8%, +30.1%] | - | ~ | device 0.6x faster than the host (was 0.6x); hand/api 0.93x (was 0.89x) |
| `Ray/mesh/firstHit-random/double/hostdevice` | 32.0 ms | 29.2 ms | -8.6% | [-27.6%, +21.2%] | - | ~ | device 0.7x faster than the host (was 0.7x); hand/api 0.92x (was 0.95x) |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.2 ms | 20.1 ms | +10.6% | [-18.4%, +40.0%] | - | ~ | device 0.6x faster than the host (was 0.7x) |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 30.4 ms | 26.8 ms | -11.7% | [-21.7%, -1.3%] | - | faster | device 0.8x faster than the host (was 0.7x) |
| `Ray/mesh/intersects-morton/double/hostdevice` | 14.3 ms | 14.6 ms | +1.8% | [-15.8%, +22.3%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 28.4 ms | 26.2 ms | -7.7% | [-31.3%, +21.4%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 15.9 ms | 15.6 ms | -1.6% | [-19.5%, +20.5%] | - | ~ | device 0.9x faster than the host; triangles/polygons 1.38x (was 1.28x) |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 23.9 ms | 23.7 ms | -0.9% | [-20.4%, +23.6%] | - | ~ | device 1.1x faster than the host; triangles/polygons 1.24x (was 1.34x) |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 13.5 ms | 14.0 ms | +3.4% | [-13.2%, +23.2%] | - | ~ | device 1.0x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 21.0 ms | 21.1 ms | +0.5% | [-15.5%, +19.0%] | - | ~ | device 1.1x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.04 ms | 1.15 ms | +10.7% | [-0.9%, +22.4%] | - | ~ | device 1.4x faster than the host (was 1.6x); tape/fused 1.21x (was 1.42x) |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 1.97 ms | 1.97 ms | +0.2% | [-0.9%, +1.3%] | - | ~ | device 1.0x faster than the host; tape/fused 1.07x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.47 ms | 1.39 ms | -5.4% | [-9.6%, -0.9%] | - | faster | device 1.9x faster than the host (was 1.9x) |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.10 ms | 2.11 ms | +0.7% | [+0.2%, +1.2%] | - | ~ | device 1.5x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.45 ms | 2.45 ms | +0.1% | [-1.0%, +1.2%] | - | ~ | device 3.0x faster than the host; marched/traced 3.31x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.90 ms | 2.90 ms | -0.0% | [-0.5%, +0.4%] | - | ~ | device 2.7x faster than the host; marched/traced 4.37x (was 4.89x) |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 8.19 ms | 8.12 ms | -0.8% | [-15.4%, +16.1%] | - | ~ | device 4.7x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 14.2 ms | 12.7 ms | -10.6% | [-26.1%, +9.9%] | - | ~ | device 3.5x faster than the host (was 3.1x) |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.25 ms | 2.36 ms | +5.0% | [+0.6%, +16.5%] | - | minor | device 3.6x faster than the host (was 3.8x); marched/traced 12.92x (was 14.24x) |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.07 ms | 6.60 ms | +8.7% | [-7.8%, +27.7%] | - | ~ | device 2.4x faster than the host (was 2.6x); marched/traced 8.51x (was 10.27x) |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 32.1 ms | 30.5 ms | -4.8% | [-21.5%, +15.7%] | - | ~ | device 2.3x faster than the host (was 2.1x) |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 62.4 ms | 56.2 ms | -10.0% | [-17.0%, -2.7%] | - | faster | device 2.3x faster than the host (was 2.0x) |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 6.31 ms | 5.95 ms | -5.6% | [-22.4%, +13.4%] | - | ~ | device 2.7x faster than the host (was 2.6x) |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 8.95 ms | 9.36 ms | +4.6% | [-0.5%, +10.4%] | - | ~ | device 3.0x faster than the host (was 3.2x) |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 5.27 ms | 5.62 ms | +6.8% | [-0.1%, +13.8%] | - | ~ | device 1.2x faster than the host (was 1.4x); marched/traced 26.45x (was 27.74x) |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 9.69 ms | -8.9% | [-17.1%, -0.6%] | - | faster | device 0.8x faster than the host (was 0.7x); marched/traced 27.71x (was 24.78x) |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 146 ms | 149 ms | +1.9% | [-5.2%, +9.4%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 264 ms | 269 ms | +1.8% | [-6.8%, +11.6%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.99 ms | 4.94 ms | -1.0% | [-16.2%, +18.6%] | - | ~ | device 1.8x faster than the host; marched/traced 21.94x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 11.7 ms | 12.4 ms | +6.1% | [-2.8%, +10.4%] | - | ~ | device 1.3x faster than the host (was 1.3x); marched/traced 21.95x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 108 ms | 108 ms | +0.1% | [-15.0%, +18.1%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 251 ms | 272 ms | +8.4% | [-9.6%, +27.2%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 23.0 ms | 21.5 ms | -6.5% | [-29.9%, +25.8%] | - | ~ | device 0.8x faster than the host (was 0.8x) |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 29.3 ms | 24.8 ms | -15.2% | [-36.8%, +19.1%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 688 µs | 1.19 ms | +73.2% | [-12.6%, +159.1%] | - | ~ | device 14.4x faster than the host (was 19.1x) |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.25 ms | 1.17 ms | -6.4% | [-7.1%, -5.6%] | - | faster | device 17.9x faster than the host (was 16.6x) |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 805 µs | 730 µs | -9.4% | [-24.0%, +5.3%] | - | ~ | device 17.2x faster than the host (was 15.4x); hit/crossing 1.63x (was 0.85x) |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.29 ms | 1.43 ms | +11.1% | [-0.8%, +25.6%] | - | ~ | device 14.6x faster than the host (was 17.5x); hit/crossing 0.82x (was 0.97x) |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 1.20 ms | 1.35 ms | +11.8% | [-59.1%, +193.1%] | - | ~ | device 2.6x faster than the host (was 2.7x) |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 972 µs | 1.24 ms | +27.8% | [-13.8%, +73.4%] | - | ~ | device 2.8x faster than the host (was 3.3x) |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 868 µs | 1.33 ms | +52.8% | [-33.4%, +160.9%] | - | ~ | device 2.1x faster than the host (was 2.4x); hit/crossing 1.01x (was 1.39x) |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 855 µs | 929 µs | +8.6% | [-18.4%, +55.2%] | - | ~ | device 2.7x faster than the host (was 3.0x); hit/crossing 1.34x (was 1.14x) |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 5.96 ms | 6.22 ms | +4.4% | [-19.9%, +38.4%] | - | ~ | device 8.5x faster than the host (was 9.0x) |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 14.0 ms | 12.1 ms | -13.5% | [-28.2%, +4.9%] | - | ~ | device 6.8x faster than the host (was 5.6x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 5.51 ms | 4.56 ms | -17.4% | [-33.5%, +6.2%] | - | ~ | device 10.1x faster than the host (was 8.5x); hit/crossing 1.36x (was 1.08x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 10.2 ms | 10.3 ms | +1.5% | [-15.0%, +20.1%] | - | ~ | device 6.9x faster than the host; hit/crossing 1.17x (was 1.38x) |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 60.4 ms | 59.2 ms | -1.9% | [-3.1%, -0.6%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.6 ms | 83.4 ms | -0.3% | [-13.9%, +15.8%] | - | ~ | device 2.3x faster than the host (was 2.7x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 60.1 ms | 49.9 ms | -16.9% | [-28.5%, -1.2%] | - | faster | device 3.1x faster than the host (was 2.6x); hit/crossing 1.19x (was 1.01x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 78.8 ms | 81.5 ms | +3.4% | [-18.8%, +31.5%] | - | ~ | device 2.1x faster than the host; hit/crossing 1.02x (was 1.06x) |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 20.0 ms | 18.3 ms | -8.7% | [-19.9%, +5.1%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 26.2 ms | 26.2 ms | +0.2% | [-14.2%, +17.2%] | - | ~ | device 0.8x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.4 ms | 19.9 ms | +8.0% | [-0.3%, +16.7%] | - | ~ | device 0.6x faster than the host (was 0.7x); hit/crossing 0.92x (was 1.09x) |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 31.9 ms | 31.1 ms | -2.5% | [-13.1%, +9.4%] | - | ~ | device 0.7x faster than the host; hit/crossing 0.84x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.28 ms | 1.34 ms | +5.0% | [-4.3%, +14.6%] | - | ~ | device 2.0x faster than the host (was 2.1x) |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.09 ms | 2.11 ms | +0.6% | [-0.0%, +3.7%] | - | ~ | device 1.5x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.16 ms | 1.13 ms | -2.6% | [-17.7%, +16.3%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.18x (was 1.10x) |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.21 ms | 1.44 ms | +19.6% | [-0.4%, +44.8%] | - | ~ | device 1.7x faster than the host (was 2.0x); hit/crossing 1.46x (was 1.73x) |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.9 ms | 68.6 ms | -0.4% | [-1.9%, +1.1%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 132 ms | 123 ms | -6.6% | [-15.6%, +2.5%] | - | ~ | device 0.6x faster than the host (was 0.6x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 57.6 ms | 62.2 ms | +8.0% | [-4.2%, +23.1%] | - | ~ | device 0.7x faster than the host (was 0.8x); hit/crossing 1.10x (was 1.20x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 120 ms | 118 ms | -1.5% | [-5.2%, +2.4%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.04x (was 1.10x) |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 519 ms | 508 ms | -2.1% | [-10.1%, +6.4%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 792 ms | 782 ms | -1.2% | [-16.1%, +16.3%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 394 ms | 413 ms | +5.0% | [-6.0%, +16.3%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.23x (was 1.32x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 551 ms | 552 ms | +0.1% | [-7.7%, +8.6%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.42x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.55 ms | 3.58 ms | +0.8% | [-1.0%, +2.5%] | - | ~ | device 1.2x faster than the host; marched/traced 3.37x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 5.21 ms | 5.21 ms | -0.1% | [-14.8%, +17.1%] | - | ~ | device 0.9x faster than the host; marched/traced 5.10x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.1 ms | 12.1 ms | -0.2% | [-0.8%, +0.5%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.8 ms | 26.6 ms | -0.6% | [-1.0%, -0.3%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.27 ms | 1.31 ms | +3.0% | [-2.9%, +8.9%] | - | ~ | device 2.4x faster than the host (was 2.5x) |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.86 ms | 1.86 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.7x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 96.8 µs | 96.3 µs | -0.6% | [-2.9%, +5.1%] | - | ~ | device 15.1x faster than the host |
| `RayParticles/armadillo/step-random/float/hostdevice` | 154 µs | 155 µs | +0.9% | [-0.4%, +2.3%] | - | ~ | device 10.6x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 807 µs | 822 µs | +1.8% | [+1.3%, +2.3%] | - | ~ | device 2.9x faster than the host (was 3.0x) |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 2.00 ms | 962 µs | -51.9% | [-55.4%, -47.8%] | - | faster | device 2.6x faster than the host (was 1.3x) |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 41.2 ms | 41.4 ms | +0.5% | [-7.8%, +8.8%] | - | ~ | device 0.1x faster than the host; marched/traced 2.59x (was 2.79x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.0 ms | 36.5 ms | +1.5% | [-0.7%, +18.6%] | - | ~ | device 0.1x faster than the host; marched/traced 5.76x (was 6.05x) |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 115 ms | 107 ms | -6.8% | [-17.6%, +6.6%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 218 ms | 210 ms | -3.3% | [-4.5%, -2.1%] | - | faster | device 0.3x faster than the host (was 0.3x) |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 18.0 ms | 17.4 ms | -3.3% | [-20.6%, +18.0%] | - | ~ | device 0.2x faster than the host (was 0.2x) |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 22.7 ms | 22.7 ms | -0.1% | [-5.6%, +5.7%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.15 ms | 1.13 ms | -1.7% | [-8.4%, +3.2%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.78 ms | 2.55 ms | -8.2% | [-16.7%, +2.0%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.01 ms | 6.08 ms | +1.2% | [-7.4%, +20.2%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.04 ms | 7.16 ms | +18.5% | [-0.3%, +41.0%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 20.6 ms | 20.9 ms | +1.3% | [-15.7%, +21.9%] | - | ~ | device 2.4x faster than the host; marched/traced 3.03x (was 2.89x) |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 25.9 ms | 25.8 ms | -0.4% | [-17.6%, +20.5%] | - | ~ | device 2.2x faster than the host; marched/traced 3.66x (was 3.83x) |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 59.6 ms | 63.2 ms | +6.1% | [-2.8%, +16.5%] | - | ~ | device 3.9x faster than the host (was 4.5x) |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 99.4 ms | 94.6 ms | -4.8% | [-8.8%, -0.6%] | - | faster | device 2.7x faster than the host |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.6 ms | 13.4 ms | -0.9% | [-17.5%, +16.1%] | - | ~ | device 4.0x faster than the host (was 3.7x) |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.2 ms | 15.9 ms | -7.3% | [-16.7%, +2.4%] | - | ~ | device 3.4x faster than the host (was 3.3x) |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 313 ms | 304 ms | -2.7% | [-13.9%, +10.6%] | - | ~ | device 0.2x faster than the host; marched/traced 2.10x (was 1.97x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 363 ms | 361 ms | -0.5% | [-11.6%, +11.8%] | - | ~ | device 0.2x faster than the host; marched/traced 2.87x (was 3.13x) |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 617 ms | 640 ms | +3.8% | [-10.8%, +19.0%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.14 s | 1.03 s | -8.9% | [-21.7%, +7.1%] | - | ~ | device 0.2x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 168 ms | 173 ms | +3.0% | [-6.4%, +13.1%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 221 ms | 235 ms | +6.5% | [-6.9%, +21.2%] | - | ~ | device 0.2x faster than the host (was 0.3x) |
| `Regions/particles/region/float/hostdevice` | 2.75 ms | 2.80 ms | +1.7% | [-18.5%, +28.1%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.11 ms | 3.24 ms | +4.3% | [-8.8%, +20.1%] | - | ~ | device 4.2x faster than the host (was 4.3x) |
| `Regions/particles/regionByRegion/float/hostdevice` | 84.2 ms | 98.1 ms | +16.5% | [+6.8%, +38.8%] | - | **MAJOR** | device 3.1x faster than the host (was 3.5x); one-pass/each 0.03x (was 0.04x) |
| `Regions/particles/domainLabels/float/hostdevice` | 2.89 ms | 3.15 ms | +8.9% | [-5.2%, +29.7%] | - | ~ | device 4.3x faster than the host (was 4.7x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 6.67 ms | 7.43 ms | +11.4% | [+5.8%, +76.1%] | - | **MAJOR** | device 3.4x faster than the host (was 3.8x) |
| `Regions/assembly/firstHit/float/hostdevice` | 5.68 ms | 5.81 ms | +2.3% | [+1.6%, +3.1%] | - | ~ | device 3.0x faster than the host; regions/hit 1.28x (was 1.18x) |
| `Regions/particles/region/double/hostdevice` | 3.52 ms | 3.49 ms | -0.8% | [-4.0%, +2.5%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.89 ms | 5.95 ms | +1.1% | [-0.5%, +2.8%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 138 ms | 147 ms | +6.8% | [-6.9%, +20.7%] | - | ~ | device 2.1x faster than the host (was 2.2x); one-pass/each 0.04x (was 0.04x) |
| `Regions/particles/domainLabels/double/hostdevice` | 5.21 ms | 5.74 ms | +10.3% | [-0.6%, +21.1%] | - | ~ | device 2.4x faster than the host (was 2.6x) |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 16.1 ms | 14.6 ms | -9.8% | [-14.8%, -4.4%] | - | faster | device 1.7x faster than the host (was 1.5x) |
| `Regions/assembly/firstHit/double/hostdevice` | 12.1 ms | 12.3 ms | +1.7% | [-8.8%, +13.1%] | - | ~ | device 1.5x faster than the host; regions/hit 1.19x (was 1.34x) |
| `Render/csg/frame/float/hostdevice` | 2.62 ms | 2.72 ms | +4.2% | [-10.4%, +21.0%] | - | ~ | device 2.6x faster than the host (was 2.8x) |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.75 ms | 2.55 ms | -7.5% | [-19.7%, +8.3%] | - | ~ | device 2.8x faster than the host (was 2.6x) |
| `Render/mesh/frame/float/hostdevice` | 1.94 ms | 1.95 ms | +0.7% | [-6.7%, +8.5%] | - | ~ | device 8.7x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.91 ms | 5.08 ms | -14.0% | [-17.8%, -9.9%] | - | faster | device 1.6x faster than the host (was 1.4x) |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.68 ms | 5.67 ms | -0.1% | [-7.0%, +13.6%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 22.3 ms | 21.5 ms | -3.6% | [-9.0%, +2.4%] | - | ~ | device 0.8x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 15.9 ms | 16.2 ms | +1.7% | [-9.6%, +14.9%] | - | ~ | device 2.4x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 33.7 ms | 32.4 ms | -3.9% | [-11.7%, +5.3%] | - | ~ | device 1.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.65 ms | 2.64 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ | device 8.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.63 ms | 5.02 ms | +8.6% | [-3.6%, +21.1%] | +0.0% | ~ | device 4.9x faster than the host (was 5.2x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | -0.1% | [-31.2%, +6.2%] | +0.0% | ~ | device 5.2x faster than the host; tape/fused 1.53x (was 1.35x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 25.1 ms | 24.4 ms | -2.7% | [-5.8%, +0.6%] | +0.0% | ~ | device 3.9x faster than the host (was 3.7x); tape/fused 1.34x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 22.5 ms | 25.4 ms | +12.9% | [-2.0%, +28.0%] | +0.0% | ~ | device 3.5x faster than the host (was 4.0x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 33.6 ms | 32.8 ms | -2.3% | [-17.9%, +17.3%] | +0.0% | ~ | device 2.9x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 42.6 ms | 36.5 ms | -14.2% | [-25.3%, +0.8%] | +0.0% | ~ | device 0.6x faster than the host (was 0.5x) |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 41.2 ms | 38.0 ms | -7.8% | [-15.3%, +1.1%] | +0.0% | ~ | device 0.7x faster than the host (was 0.7x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 112 ms | 106 ms | -5.2% | [-10.2%, +0.5%] | +0.0% | ~ | device 0.8x faster than the host (was 0.8x); tape/fused 1.06x (was 1.00x) |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 111 ms | 111 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ | device 0.9x faster than the host; tape/fused 1.08x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 112 ms | 112 ms | +0.0% | [-0.5%, +0.6%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 120 ms | 119 ms | -0.8% | [-1.4%, -0.1%] | +0.0% | ~ | device 0.9x faster than the host (was 0.8x) |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 8.75 ms | 7.89 ms | -9.8% | [-20.4%, +3.5%] | - | ~ | device 13.3x faster than the host (was 12.8x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.42 ms | 4.91 ms | -9.3% | [-17.1%, -0.0%] | - | faster | device 13.5x faster than the host (was 12.2x); surface/leaf 1.61x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 97.4 ms | 94.6 ms | -2.9% | [-7.5%, +2.1%] | - | ~ | device 4.1x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 60.0 ms | 59.5 ms | -0.7% | [-1.3%, -0.1%] | - | ~ | device 3.8x faster than the host; surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 28.9 ms | 27.7 ms | -4.4% | [-8.2%, -0.2%] | - | faster | device 5.4x faster than the host (was 5.2x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 8.84 ms | 8.74 ms | -1.1% | [-2.7%, +0.4%] | - | ~ | device 8.0x faster than the host; surface/hit 3.17x (was 3.27x) |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 48.9 ms | 50.2 ms | +2.6% | [-0.0%, +5.2%] | - | ~ | device 2.1x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 32.2 ms | 32.2 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 1.8x faster than the host (was 2.0x); surface/leaf 1.56x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 796 ms | 791 ms | -0.6% | [-0.9%, -0.3%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 529 ms | 529 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.50x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 309 ms | 307 ms | -0.4% | [-1.0%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 108 ms | 112 ms | +3.0% | [+0.2%, +5.8%] | - | ~ | device 0.7x faster than the host; surface/hit 2.75x (was 2.85x) |
| `Tape/csg/signedDistance/float/hostdevice` | 192 µs | 191 µs | -0.2% | [-0.4%, -0.0%] | - | ~ | device 12.7x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.5 µs | 47.5 µs | +0.2% | [-0.3%, +0.6%] | - | ~ | device 24.7x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 317 µs | 322 µs | +1.3% | [+1.1%, +1.5%] | - | ~ | device 14.2x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.34 ms | 1.34 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 10.6x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 67.4 µs | 66.6 µs | -1.2% | [-1.6%, -0.8%] | - | ~ | device 8.0x faster than the host (was 7.4x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 51.0 µs | 51.4 µs | +0.6% | [-7.5%, +8.8%] | - | ~ | device 5.6x faster than the host (was 4.4x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 651 µs | 652 µs | +0.2% | [-0.0%, +0.4%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.1% | [-0.4%, +0.3%] | - | ~ | device 12.0x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 508 µs | 509 µs | +0.3% | [+0.0%, +0.5%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.3 µs | 48.4 µs | +0.1% | [-0.2%, +0.4%] | - | ~ | device 26.9x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 860 µs | +0.1% | [-0.1%, +0.4%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 810 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.63 ms | 6.64 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 193 µs | +0.4% | [+0.3%, +0.5%] | - | ~ | device 2.8x faster than the host (was 3.0x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 2.1x faster than the host |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.1% | [-0.2%, -0.1%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.13 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.0x faster than the host (was 0.9x) |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.59 ms | 1.58 ms | -0.4% | [-0.9%, +0.2%] | - | ~ | device 8.2x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.28 ms | 3.30 ms | +0.5% | [-15.1%, +35.8%] | - | ~ | device 12.4x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.51 ms | 6.51 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.7 ms | 17.8 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.5x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.36 ms | 3.36 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 3.78 ms | 4.56 ms | +20.7% | [+10.5%, +70.8%] | - | **MAJOR** | device 3.1x faster than the host (was 3.8x) |
| `Weld/blocks/region/float/hostdevice` | 199 µs | 210 µs | +5.4% | [-81.3%, +565.0%] | - | ~ | device 1.8x faster than the host (was 1.9x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 877 µs | 848 µs | -3.3% | [-3.6%, -3.0%] | - | faster | device 1.1x faster than the host (was 1.0x) |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.33 ms | 2.22 ms | -4.8% | [-6.1%, -3.4%] | - | faster | device 1.8x faster than the host (was 1.7x) |
| `Weld/particles/region/double/hostdevice` | 5.29 ms | 5.99 ms | +13.2% | [-4.8%, +20.0%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/particles/regionDistances/double/hostdevice` | 7.02 ms | 7.55 ms | +7.5% | [+1.2%, +43.7%] | - | minor | device 1.9x faster than the host (was 2.0x) |
| `Weld/blocks/region/double/hostdevice` | 267 µs | 278 µs | +4.2% | [-67.0%, +423.9%] | - | ~ | device 1.4x faster than the host (was 1.5x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.30 ms | 1.29 ms | -0.9% | [-3.2%, +1.5%] | - | ~ | device 0.7x faster than the host (was 0.7x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.59 ms | 3.62 ms | +0.7% | [-3.1%, +4.6%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 5155.2 s → 5906.7 s (+14.6%), the largest peak 5393 MB → 6116 MB; 14 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.7 s | 13.8 s | +1.0% | 636 MB | 641 MB | +0.8% | ~ |
| `BVHRefit` | 7.3 s | 7.4 s | +0.4% | 538 MB | 544 MB | +1.2% | ~ |
| `BVHUnion` | 26.1 s | 26.1 s | -0.2% | 1059 MB | 1064 MB | +0.5% | ~ |
| `BVHUnionMixed` | 11.6 s | 11.6 s | +0.6% | 654 MB | 659 MB | +0.8% | ~ |
| `ClosestPrimitive` | 109.2 s | 112.3 s | +2.8% | 1548 MB | 1510 MB | -2.4% | ~ |
| `ClosestSurface` | 140.6 s | 145.7 s | +3.6% | 1424 MB | 1399 MB | -1.7% | ~ |
| `ConnectedComponents` | 22.2 s | 22.6 s | +1.9% | 1050 MB | 1068 MB | +1.8% | ~ |
| `Domain` | 54.1 s | 57.1 s | +5.6% | 1125 MB | 1112 MB | -1.1% | ~ |
| `DomainObject` | 52.6 s | 54.3 s | +3.3% | 1058 MB | 1077 MB | +1.8% | ~ |
| `EBGrid` | 20.2 s | 20.3 s | +0.3% | 784 MB | 789 MB | +0.7% | ~ |
| `Fused` | 53.0 s | 54.6 s | +3.1% | 1278 MB | 1296 MB | +1.4% | ~ |
| `LaunchTuning` | 450.8 s | 522.0 s | +15.8% | 3081 MB | 3542 MB | +15.0% | **minor** |
| `Mesh` | 22.4 s | 22.6 s | +0.9% | 841 MB | 846 MB | +0.6% | ~ |
| `MeshCSG` | 358.8 s | 411.8 s | +14.8% | 4936 MB | 5350 MB | +8.4% | **minor** |
| `MeshClosestPoint` | 20.0 s | 20.0 s | +0.0% | 794 MB | 798 MB | +0.5% | ~ |
| `MeshIngest` | 11.1 s | 11.1 s | +0.2% | 568 MB | 573 MB | +0.9% | ~ |
| `MeshReconcile` | 10.8 s | 10.7 s | -1.3% | 545 MB | 550 MB | +1.0% | ~ |
| `MeshTape` | 666.3 s | 777.7 s | +16.7% | 5393 MB | 6116 MB | +13.4% | **minor** |
| `PointCloud` | 13.0 s | 13.0 s | +0.2% | 597 MB | 602 MB | +0.8% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.6 s | -1.5% | 538 MB | 544 MB | +1.2% | ~ |
| `PointCloudHashGridBuild` | 6.7 s | 7.0 s | +4.2% | 538 MB | 544 MB | +1.2% | ~ |
| `Profiles` | - | 11.2 s | | - | 544 MB | | new |
| `QueryOrder` | 16.5 s | 16.6 s | +0.9% | 725 MB | 730 MB | +0.7% | ~ |
| `Ray` | 166.2 s | 191.0 s | +14.9% | 3004 MB | 3454 MB | +15.0% | **minor** |
| `RayCSG` | 195.8 s | 218.3 s | +11.5% | 3266 MB | 3641 MB | +11.5% | **minor** |
| `RayCrossing` | 388.8 s | 451.2 s | +16.1% | 3256 MB | 3721 MB | +14.3% | **minor** |
| `RayParticles` | 415.0 s | 523.6 s | +26.2% | 4711 MB | 5252 MB | +11.5% | **MAJOR** |
| `RayShell` | 239.5 s | 320.5 s | +33.8% | 4478 MB | 5015 MB | +12.0% | **MAJOR** |
| `Regions` | 317.7 s | 362.9 s | +14.2% | 3344 MB | 3852 MB | +15.2% | **minor** |
| `Render` | 234.6 s | 267.3 s | +13.9% | 4746 MB | 5318 MB | +12.1% | **minor** |
| `RenderSection` | 251.1 s | 284.0 s | +13.1% | 5156 MB | 5837 MB | +13.2% | **minor** |
| `ShapeFamilies` | 23.9 s | 24.9 s | +4.5% | 605 MB | 610 MB | +0.8% | ~ |
| `Shapes` | 24.3 s | 24.0 s | -1.1% | 618 MB | 623 MB | +0.8% | ~ |
| `SphereCloudBVH` | 9.4 s | 9.4 s | +0.1% | 538 MB | 544 MB | +1.2% | ~ |
| `SphereCloudRays` | 156.3 s | 177.7 s | +13.7% | 3257 MB | 3695 MB | +13.4% | **minor** |
| `SphereContacts` | 8.0 s | 8.7 s | +8.5% | 538 MB | 544 MB | +1.2% | ~ |
| `SurfaceParts` | 332.3 s | 374.6 s | +12.7% | 3400 MB | 3984 MB | +17.2% | **minor** |
| `Tape` | 58.8 s | 60.7 s | +3.4% | 1091 MB | 1109 MB | +1.6% | ~ |
| `TapeBVHUnion` | 42.5 s | 43.6 s | +2.7% | 1032 MB | 1050 MB | +1.7% | ~ |
| `Weld` | 196.5 s | 218.4 s | +11.1% | 3409 MB | 3898 MB | +14.4% | **minor** |
| **all, in both** | 5155.2 s | 5906.7 s | +14.6% | 5393 MB | 6116 MB | +13.4% | **minor** |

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

Flagged after 2 rounds, and judged on 10 (32 cases): ClosestPrimitive/csg/closestPrimitive/float/hostdevice, Domain/particles/labels/float/hostdevice, Domain/particles/labelAt/double/hostdevice, DomainObject/partsWhole/labels/float/hostdevice, DomainObject/partsOwn/labels/float/hostdevice, DomainObject/partsWhole/labels/double/hostdevice, DomainObject/partsWhole/labelAt/double/hostdevice, LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice, LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice, LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice, Ray/mesh-polygons/firstHit-morton/float/hostdevice, Ray/csg-fused/firstHit-morton/float/hostdevice, RayCSG/scene-tape/firstHit-morton/float/hostdevice, RayCSG/crowd-tape/firstHit-random/float/hostdevice, RayCSG/scene-tape/firstHit-random/double/hostdevice, RayCrossing/mesh/firstHit-random/double/hostdevice, RayCrossing/csg-tape/firstHit-random/double/hostdevice, RayParticles/armadillo/step-morton/float/hostdevice, RayParticles/armadillo-shell-tape/step-random/double/hostdevice, RayParticles/armadillo/step-morton/double/hostdevice, RayParticles/box-shell-tape/step-morton/double/hostdevice, Regions/particles/regionByRegion/float/hostdevice, Regions/particles/domainLabels/float/hostdevice, Regions/assembly/firstRegionChange/float/hostdevice, Render/csg/frame-orthographic/double/hostdevice, SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice, TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice, Weld/particles/regionDistances/float/hostdevice, Weld/blocks/region/float/hostdevice, Weld/particles/region/double/hostdevice, Weld/particles/regionDistances/double/hostdevice, Weld/blocks/region/double/hostdevice

These probes compiled to the same code on both sides and were not run (164 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), EBGrid (12), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), QueryOrder (6), ShapeFamilies (24), Shapes (20), SphereCloudBVH (8), SphereContacts (2)

The probes differ between the sides (each side ran its own): Performance/Profiles/main.cpp

<!-- END receipt cuda -->
