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
base: 75c06f60
base-fingerprint: d24383d417fb088da6a899c43cac7eac3609de98
head: 4c3563fe
head-fingerprint: d712b41928507d29cb3a4d2d81e99c1dd969a5fe
cases: 176
rounds: 2
reps: 3
date: 2026-12-07
-->

## Host comparison: yellow

**Accepted:** Accept as noise.

`4c3563fe` against `75c06f60` (75c06f6097c52dcef801fd89088aa41b4a4ab158), 2026-12-07.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 5 faster, 0 differ, 0 lost, 176 cases

- base: 75c06f60 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 4c3563fe (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `MeshCSG/union-tape/firstHit/float/host` | 26.2 ms | 26.2 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.6 ms | 15.9 ms | +1.6% | [+0.1%, +3.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 320 ms | 320 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 232 ms | 232 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.4 ms | 91.0 ms | +0.6% | [-0.0%, +1.2%] | +0.0% | ~ | tape/fused 3.52x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.2 ms | 81.4 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 29.0 ms | 28.9 ms | -0.3% | [-0.6%, -0.0%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.3 ms | 17.2 ms | -0.7% | [-1.6%, +0.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 360 ms | 358 ms | -0.7% | [-1.0%, -0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 246 ms | +0.4% | [+0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 98.5 ms | 97.6 ms | -0.9% | [-1.7%, -0.1%] | +0.0% | ~ | tape/fused 3.66x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.3 ms | 87.2 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshTape/mesh/firstHit/float/host` | 48.6 ms | 54.2 ms | +11.3% | [-0.7%, +23.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.6 ms | 48.8 ms | +0.4% | [-0.4%, +1.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.6 ms | 19.6 ms | -0.0% | [-0.7%, +0.6%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.5 ms | 81.1 ms | +0.7% | [-0.2%, +1.7%] | +0.0% | ~ | mesh/tape 0.67x (was 0.60x) |
| `MeshTape/tape/firstCrossing/float/host` | 49.9 ms | 49.8 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ | mesh/tape 0.98x |
| `MeshTape/tape/frame/float/host` | 25.0 ms | 25.1 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 83.4 ms | 83.9 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ | mesh/view 0.65x (was 0.58x) |
| `MeshTape/view/frame/float/host` | 26.2 ms | 26.2 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 53.6 ms | 53.6 ms | -0.1% | [-0.7%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.4 ms | 53.5 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.8 ms | 20.3 ms | -2.2% | [-2.6%, -1.8%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 90.4 ms | 87.5 ms | -3.3% | [-6.7%, +0.4%] | +0.0% | ~ | mesh/tape 0.61x (was 0.59x) |
| `MeshTape/tape/firstCrossing/double/host` | 56.2 ms | 55.6 ms | -1.0% | [-3.0%, +1.1%] | +0.0% | ~ | mesh/tape 0.96x |
| `MeshTape/tape/frame/double/host` | 26.9 ms | 26.9 ms | +0.0% | [-0.6%, +0.7%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 90.6 ms | 90.3 ms | -0.4% | [-1.2%, +0.5%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.5 ms | 35.7 ms | +21.3% | [-0.2%, +43.1%] | +0.0% | ~ | mesh/view 0.57x (was 0.71x) |
| `Ray/mesh/firstHit/float/host` | 48.6 ms | 48.4 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ | hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.8 ms | 46.2 ms | +1.0% | [+0.4%, +1.6%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.4 ms | 40.4 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 83.9 ms | 78.8 ms | -6.1% | [-8.1%, -4.0%] | +0.0% | faster | triangles/polygons 0.61x (was 0.58x) |
| `Ray/mesh-polygons/intersects/float/host` | 65.8 ms | 65.5 ms | -0.4% | [-0.9%, +0.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.25 ms | 5.29 ms | +0.7% | [-1.7%, +3.0%] | - | ~ | tape/fused 1.43x |
| `Ray/csg-tape/firstHit/float/host` | 7.69 ms | 7.56 ms | -1.7% | [-2.9%, -0.5%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.4 ms | 53.4 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.5 ms | 51.4 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 45.5 ms | 45.3 ms | -0.5% | [-1.0%, +0.0%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 90.7 ms | 88.9 ms | -1.9% | [-3.6%, -0.2%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/double/host` | 74.2 ms | 73.9 ms | -0.5% | [-1.2%, +0.3%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.53 ms | 5.51 ms | -0.4% | [-1.0%, +0.3%] | - | ~ | tape/fused 1.42x |
| `Ray/csg-tape/firstHit/double/host` | 7.92 ms | 7.84 ms | -1.0% | [-1.4%, -0.6%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.1 ms | 17.5 ms | +2.3% | [+1.4%, +2.8%] | - | ~ | marched/traced 7.50x (was 6.96x) |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 119 ms | 131 ms | +10.3% | [-0.3%, +20.9%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 22.0 ms | 21.9 ms | -0.6% | [-2.3%, +1.2%] | +0.0% | ~ | marched/traced 6.62x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 144 ms | 145 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.4 ms | 36.3 ms | +2.7% | [+1.5%, +3.9%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.6 ms | 19.1 ms | -2.4% | [-3.1%, -1.7%] | - | ~ | marched/traced 6.55x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 125 ms | +0.3% | [+0.0%, +0.7%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.6 ms | 23.3 ms | -1.2% | [-2.2%, -0.2%] | +0.0% | ~ | marched/traced 6.43x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 150 ms | 150 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 37.6 ms | 38.2 ms | +1.6% | [+1.0%, +2.3%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.5 ms | 48.8 ms | +0.5% | [-0.2%, +1.2%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.7 ms | 48.7 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.68 ms | 7.62 ms | -0.8% | [-4.4%, +2.9%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.06 ms | 6.08 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 178 ms | 178 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 157 ms | 158 ms | +0.2% | [-0.5%, +0.9%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 69.0 ms | 68.8 ms | -0.2% | [-0.5%, +0.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.8 ms | 56.4 ms | -0.7% | [-1.0%, -0.4%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 53.4 ms | 53.1 ms | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 53.3 ms | 53.2 ms | -0.2% | [-1.2%, +0.8%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.90 ms | 7.88 ms | -0.3% | [-1.1%, +0.6%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.30 ms | 6.25 ms | -0.8% | [-1.0%, -0.7%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 201 ms | 201 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 179 ms | 182 ms | +1.6% | [+0.3%, +3.0%] | +0.0% | ~ | hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 78.2 ms | 78.0 ms | -0.3% | [-1.5%, +1.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 65.0 ms | 64.8 ms | -0.4% | [-2.0%, +1.3%] | +0.0% | ~ | hit/crossing 1.20x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.2 ms | 11.1 ms | -0.7% | [-2.0%, +0.6%] | +0.0% | ~ | marched/traced 4.67x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 52.0 ms | 51.7 ms | -0.5% | [-1.0%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.15 ms | 7.97 ms | -2.3% | [-4.9%, +0.5%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 2.02 ms | 1.99 ms | -1.3% | [-2.7%, +0.1%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.81 ms | 6.79 ms | -0.3% | [-1.7%, +1.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.7 ms | 11.7 ms | +0.4% | [-0.3%, +1.1%] | +0.0% | ~ | marched/traced 5.19x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.9 ms | 60.9 ms | +0.1% | [-0.7%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.67 ms | 8.61 ms | -0.6% | [-2.1%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.04 ms | 2.04 ms | -0.0% | [-1.5%, +1.5%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.08 ms | 7.05 ms | -0.5% | [-0.7%, -0.3%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 241 ms | 238 ms | -1.1% | [-1.6%, -0.6%] | +0.0% | ~ | marched/traced 1.38x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 328 ms | 328 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 238 ms | 238 ms | -0.3% | [-0.8%, +0.4%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 251 ms | 251 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | marched/traced 1.48x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 370 ms | 370 ms | -0.0% | [-0.9%, +0.8%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 251 ms | 250 ms | -0.7% | [-1.8%, +0.3%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.34 ms | 7.32 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.8 ms | 11.8 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 265 ms | 265 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.5 ms | 12.5 ms | +0.1% | [-1.1%, +1.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.9 ms | 37.2 ms | +20.6% | [-0.6%, +41.9%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.2 ms | 22.2 ms | +0.2% | [-0.8%, +1.1%] | +0.0% | ~ | regions/hit 1.68x (was 1.39x) |
| `Regions/particles/region/double/host` | 7.63 ms | 7.63 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.4 ms | 12.4 ms | -0.1% | [-1.1%, +1.0%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 283 ms | 284 ms | +0.2% | [-0.7%, +1.2%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 13.0 ms | 12.9 ms | -0.3% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.3 ms | 32.7 ms | +1.1% | [+0.5%, +1.7%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 23.5 ms | 24.2 ms | +2.9% | [+2.1%, +3.8%] | +0.0% | ~ | regions/hit 1.35x |
| `Render/csg/frame/float/host` | 13.0 ms | 13.1 ms | +0.8% | [+0.5%, +1.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.0 ms | 13.0 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.6 ms | 19.6 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 13.9 ms | 13.8 ms | -0.1% | [-2.3%, +2.3%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 13.7 ms | 13.7 ms | -0.1% | [-1.4%, +1.3%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.7 ms | 20.6 ms | -0.8% | [-2.8%, +1.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 70.7 ms | 68.1 ms | -3.6% | [-3.7%, -3.5%] | +0.0% | faster |  |
| `RenderSection/assembly/frame-section/double/host` | 73.3 ms | 70.7 ms | -3.5% | [-4.3%, -2.6%] | +0.0% | faster |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.6 ms | 16.5 ms | -0.8% | [-1.5%, -0.1%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 11.9 ms | -0.3% | [-1.6%, +1.1%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.28 ms | 3.41 ms | +3.9% | [+2.7%, +5.0%] | - | minor |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 16.9 ms | 16.9 ms | +0.1% | [-1.5%, +1.7%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.4 ms | 17.3 ms | -0.5% | [-2.7%, +1.7%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.5 ms | +0.1% | [-0.3%, +0.6%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.1 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 971 µs | 985 µs | +1.4% | [-1.1%, +4.0%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.02 ms | 2.04 ms | +0.8% | [-1.4%, +3.2%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 26.9 ms | 27.1 ms | +0.5% | [-0.3%, +1.3%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.11 ms | 5.13 ms | +0.3% | [+0.2%, +0.4%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 35.7 ms | 36.7 ms | +2.7% | [+2.4%, +3.0%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.7 ms | 16.8 ms | +0.5% | [-1.4%, +2.6%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.1 ms | 12.2 ms | +0.7% | [-0.3%, +1.6%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.31 ms | 3.26 ms | -1.3% | [-1.8%, -0.9%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.8 ms | 27.7 ms | -0.5% | [-1.5%, +0.6%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 29.2 ms | 29.0 ms | -0.9% | [-2.0%, +0.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.7 ms | 12.8 ms | +0.3% | [-0.1%, +0.7%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.4 ms | 16.2 ms | -1.2% | [-2.5%, +0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.15 ms | 1.16 ms | +1.1% | [-0.8%, +3.1%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.50 ms | 2.48 ms | -0.8% | [-2.0%, +0.4%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.6 ms | 33.7 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.8 ms | -0.9% | [-2.2%, +0.3%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.0 ms | 40.8 ms | +2.1% | [+0.9%, +3.2%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.3 ms | 33.0 ms | -0.8% | [-1.7%, +0.0%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 5.08 ms | 4.97 ms | -2.2% | [-3.3%, -1.0%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.18 ms | 4.19 ms | +0.1% | [-0.3%, +0.5%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.1 ms | 17.3 ms | +1.1% | [+0.2%, +1.9%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.27 ms | 4.32 ms | +1.2% | [+0.7%, +1.7%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.12 ms | 4.17 ms | +1.4% | [-0.2%, +2.9%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.29 ms | 2.24 ms | -2.0% | [-4.3%, +0.3%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.44 ms | 1.45 ms | +0.5% | [-0.5%, +1.4%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.06 ms | 2.08 ms | +1.0% | [+0.2%, +1.9%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 27.1 ms | 25.6 ms | -5.8% | [-6.0%, -5.6%] | - | faster |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.3 ms | 46.2 ms | -0.4% | [-0.5%, -0.2%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.40 ms | 5.42 ms | +0.4% | [-1.3%, +2.1%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.52 ms | 4.47 ms | -1.1% | [-1.5%, -0.8%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.4 ms | 22.3 ms | -0.5% | [-0.6%, -0.4%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.57 ms | 4.52 ms | -1.2% | [-2.1%, -0.2%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.26 ms | 5.25 ms | -0.2% | [-0.7%, +0.4%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.49 ms | 2.49 ms | -0.1% | [-0.5%, +0.3%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.78 ms | 1.79 ms | +0.5% | [-0.0%, +1.0%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.10 ms | 2.11 ms | +0.9% | [-1.6%, +3.4%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 30.5 ms | 30.9 ms | +1.2% | [+0.7%, +1.8%] | - | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 89.4 ms | 74.8 ms | -16.3% | [-28.4%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 298 ms | 298 ms | -0.1% | [-1.2%, +1.0%] | +0.0% | ~ | tape/fused 1.00x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 298 ms | 298 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 86.2 ms | 86.9 ms | +0.8% | [-0.1%, +1.6%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 343 ms | 346 ms | +0.7% | [-0.3%, +1.7%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 351 ms | 351 ms | -0.0% | [-2.3%, +2.3%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 144 ms | 144 ms | +0.2% | [-0.5%, +0.8%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.4 ms | 89.8 ms | +0.4% | [+0.4%, +0.4%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 131 ms | 131 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 73.1 ms | 73.3 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ | surface/leaf 1.79x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.5 ms | 61.8 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.4 ms | 35.4 ms | +3.0% | [-0.2%, +6.3%] | +0.0% | ~ | surface/hit 1.74x |
| `SurfaceParts/boxes/closestSurface/double/host` | 143 ms | 145 ms | +1.3% | [-0.4%, +2.9%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 91.1 ms | 90.2 ms | -0.9% | [-1.2%, -0.7%] | +0.0% | ~ | surface/leaf 1.61x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 145 ms | 145 ms | -0.5% | [-1.3%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 84.3 ms | 81.0 ms | -3.9% | [-7.2%, -0.4%] | +0.0% | faster | surface/leaf 1.79x (was 1.72x) |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 69.5 ms | 69.0 ms | -0.7% | [-1.1%, -0.3%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 39.5 ms | 39.7 ms | +0.5% | [-0.9%, +2.0%] | +0.0% | ~ | surface/hit 1.74x |
| `Weld/particles/region/float/host` | 7.78 ms | 7.81 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.5 ms | 12.3 ms | -1.0% | [-1.2%, -0.7%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 412 µs | 416 µs | +0.8% | [-1.8%, +3.5%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 925 µs | 925 µs | +0.0% | [-2.3%, +2.4%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.82 ms | 3.84 ms | +0.5% | [-2.0%, +3.1%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.27 ms | 8.34 ms | +0.9% | [-0.1%, +1.9%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.1 ms | 13.3 ms | +1.5% | [+0.4%, +2.7%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 427 µs | 422 µs | -1.1% | [-1.8%, -0.4%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 946 µs | 944 µs | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.06 ms | 4.09 ms | +0.6% | [-0.2%, +3.5%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 915.4 s → 1107.4 s (+21.0%), the largest peak 1621 MB → 1623 MB; 25 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 9.8 s | 14.3 s | +46.8% | 621 MB | 621 MB | +0.1% | **MAJOR** |
| `BVHRefit` | 4.4 s | 7.4 s | +66.7% | 521 MB | 522 MB | +0.1% | **MAJOR** |
| `BVHUnion` | 19.6 s | 27.2 s | +38.6% | 967 MB | 968 MB | +0.1% | **MAJOR** |
| `BVHUnionMixed` | 7.9 s | 13.1 s | +67.1% | 601 MB | 601 MB | -0.1% | **MAJOR** |
| `ClosestPrimitive` | 33.0 s | 41.1 s | +24.6% | 1316 MB | 1316 MB | -0.0% | **minor** |
| `ClosestSurface` | 30.9 s | 41.3 s | +33.6% | 1322 MB | 1322 MB | +0.0% | **MAJOR** |
| `ConnectedComponents` | 17.5 s | 25.2 s | +43.6% | 907 MB | 908 MB | +0.1% | **MAJOR** |
| `Domain` | 19.8 s | 30.6 s | +55.0% | 1022 MB | 1023 MB | +0.1% | **MAJOR** |
| `DomainObject` | 17.9 s | 20.9 s | +16.8% | 931 MB | 930 MB | -0.0% | **minor** |
| `EBGrid` | 14.8 s | 18.9 s | +28.1% | 827 MB | 827 MB | -0.0% | **MAJOR** |
| `Fused` | 26.7 s | 34.9 s | +30.6% | 1291 MB | 1292 MB | +0.0% | **MAJOR** |
| `LaunchTuning` | 43.2 s | 46.5 s | +7.8% | 1326 MB | 1326 MB | -0.0% | ~ |
| `Mesh` | 16.4 s | 18.1 s | +10.3% | 831 MB | 831 MB | +0.0% | ~ |
| `MeshCSG` | 44.0 s | 49.2 s | +11.8% | 1333 MB | 1332 MB | -0.0% | **minor** |
| `MeshClosestPoint` | 14.9 s | 21.0 s | +40.8% | 829 MB | 829 MB | -0.0% | **MAJOR** |
| `MeshIngest` | 7.3 s | 8.9 s | +22.1% | 586 MB | 587 MB | +0.2% | ~ |
| `MeshReconcile` | 7.1 s | 9.7 s | +37.9% | 589 MB | 589 MB | +0.1% | **MAJOR** |
| `MeshTape` | 46.9 s | 48.8 s | +4.0% | 1365 MB | 1365 MB | +0.0% | ~ |
| `PointCloud` | 7.5 s | 10.6 s | +40.7% | 608 MB | 606 MB | -0.3% | **MAJOR** |
| `PointCloudBVHBuild` | 3.9 s | 4.1 s | +4.1% | 486 MB | 486 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.7 s | +8.6% | 460 MB | 459 MB | -0.2% | ~ |
| `Profiles` | 4.8 s | 5.0 s | +4.5% | 514 MB | 512 MB | -0.3% | ~ |
| `QueryOrder` | 11.7 s | 11.9 s | +1.9% | 737 MB | 737 MB | +0.0% | ~ |
| `Ray` | 40.4 s | 48.6 s | +20.4% | 1336 MB | 1336 MB | -0.0% | **minor** |
| `RayCSG` | 36.7 s | 38.4 s | +4.7% | 1267 MB | 1266 MB | -0.0% | ~ |
| `RayCrossing` | 50.4 s | 58.4 s | +15.7% | 1509 MB | 1510 MB | +0.1% | **minor** |
| `RayParticles` | 53.8 s | 68.0 s | +26.5% | 1524 MB | 1526 MB | +0.1% | **MAJOR** |
| `RayShell` | 42.3 s | 46.5 s | +9.9% | 1318 MB | 1318 MB | +0.0% | ~ |
| `Regions` | 33.9 s | 44.7 s | +32.0% | 1285 MB | 1287 MB | +0.1% | **MAJOR** |
| `Render` | 40.4 s | 50.2 s | +24.1% | 1322 MB | 1321 MB | -0.0% | **minor** |
| `RenderSection` | 33.3 s | 45.4 s | +36.3% | 1244 MB | 1246 MB | +0.1% | **MAJOR** |
| `ShapeFamilies` | 8.9 s | 14.9 s | +66.4% | 584 MB | 584 MB | -0.1% | **MAJOR** |
| `Shapes` | 8.9 s | 9.6 s | +8.5% | 585 MB | 584 MB | -0.2% | ~ |
| `SphereCloudBVH` | 5.1 s | 6.1 s | +20.3% | 539 MB | 538 MB | -0.1% | ~ |
| `SphereCloudRays` | 32.0 s | 37.7 s | +17.8% | 1280 MB | 1279 MB | -0.1% | **minor** |
| `SphereContacts` | 4.4 s | 6.3 s | +42.8% | 504 MB | 504 MB | +0.0% | ~ |
| `SurfaceParts` | 46.2 s | 47.1 s | +1.9% | 1621 MB | 1623 MB | +0.1% | ~ |
| `Tape` | 18.7 s | 21.9 s | +16.8% | 986 MB | 986 MB | +0.0% | **minor** |
| `TapeBVHUnion` | 16.6 s | 17.5 s | +5.9% | 870 MB | 871 MB | +0.1% | ~ |
| `Weld` | 30.2 s | 33.7 s | +11.6% | 1259 MB | 1258 MB | -0.1% | **minor** |
| **all, in both** | 915.4 s | 1107.4 s | +21.0% | 1621 MB | 1623 MB | +0.1% | **minor** |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (3 cases): RayCSG/scene-fused/firstHit/float/host, ShapeFamilies/box-frame/signedDistance/float/host, Weld/blocks/regionChanges/double/host

These probes compiled to the same code on both sides and were not run (200 cases): BVH (6), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), ConnectedComponents (4), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (12), MeshClosestPoint (8), MeshIngest (8), MeshReconcile (4), PointCloud (40), PointCloudBVHBuild (2), PointCloudHashGridBuild (2), Profiles (8), QueryOrder (6), SphereCloudBVH (6), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: 75c06f60
base-fingerprint: d24383d417fb088da6a899c43cac7eac3609de98
head: 4c3563fe
head-fingerprint: d712b41928507d29cb3a4d2d81e99c1dd969a5fe
cases: 268
rounds: 2
reps: 3
date: 2026-12-07
-->

## Device comparison (CUDA): yellow

**Accepted:** Accept as side effect of restructured kernels

`4c3563fe` against `75c06f60` (75c06f6097c52dcef801fd89088aa41b4a4ab158), 2026-12-07.

**VERDICT: 10 minor regressions; look at them before accepting (see Flagged above)**

Performance comparison: 0 major, 10 minor, 1 faster, 0 differ, 0 lost, 268 cases

- base: 75c06f60 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 4c3563fe (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.15 ms | 8.31 ms | +2.0% | [+1.0%, +2.9%] | +0.0% | ~ | device 10.9x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.20 ms | 8.27 ms | +0.9% | [-0.5%, +2.3%] | +0.0% | ~ | device 11.0x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.15 ms | 8.29 ms | +1.7% | [+0.7%, +2.7%] | +0.0% | ~ | device 11.0x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.10 ms | 8.20 ms | +1.2% | [+1.0%, +1.3%] | +0.0% | ~ | device 11.1x faster than the host; default/this 1.01x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 696 µs | 713 µs | +2.4% | [+2.0%, +2.7%] | +0.0% | ~ | device 3.6x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.78 ms | 1.82 ms | +1.9% | [+1.6%, +2.2%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.03 ms | 1.07 ms | +4.1% | [+3.6%, +4.6%] | +0.0% | minor | device 2.4x faster than the host (was 2.6x); default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 826 µs | 850 µs | +3.0% | [+2.5%, +3.4%] | +0.0% | ~ | device 3.0x faster than the host (was 3.1x); default/this 0.84x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 737 µs | 735 µs | -0.3% | [-1.3%, +0.8%] | +0.0% | ~ | device 12.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 829 µs | 830 µs | +0.1% | [-1.0%, +1.3%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 736 µs | 730 µs | -0.8% | [-1.6%, -0.1%] | +0.0% | ~ | device 12.3x faster than the host; default/this 1.01x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 721 µs | 721 µs | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ | device 12.4x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 160 ms | 155 ms | -3.0% | [-6.1%, +0.1%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 157 ms | 159 ms | +1.2% | [+0.1%, +2.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.97x (was 1.02x) |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 163 ms | 162 ms | -1.0% | [-1.9%, -0.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.96x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 163 ms | 164 ms | +0.3% | [-0.7%, +1.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.95x (was 0.98x) |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.40 ms | 1.40 ms | +0.3% | [-0.2%, +0.8%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.79 ms | 2.85 ms | +2.1% | [+2.0%, +2.3%] | +0.0% | ~ | device 0.9x faster than the host (was 1.0x); default/this 0.49x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 1.98 ms | +1.2% | [+0.8%, +1.6%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.57 ms | 1.59 ms | +1.1% | [+0.9%, +1.3%] | +0.0% | ~ | device 1.7x faster than the host (was 1.8x); default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.23 ms | 7.23 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ | device 1.3x faster than the host (was 1.3x) |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.31 ms | 7.29 ms | -0.3% | [-1.6%, +1.0%] | +0.0% | ~ | device 1.3x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.23 ms | 7.23 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.31 ms | 7.25 ms | -0.9% | [-1.4%, -0.4%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.04 ms | 2.05 ms | +0.6% | [+0.1%, +1.1%] | - | ~ | device 5.2x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.44 ms | 3.46 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.83 ms | 6.39 ms | -6.4% | [-13.3%, +1.6%] | - | ~ | device 4.6x faster than the host (was 4.3x) |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 63.6 ms | 63.7 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 3.3x faster than the host (was 3.7x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 95.8 ms | 94.6 ms | -1.2% | [-1.4%, -1.1%] | - | ~ | device 2.7x faster than the host (was 2.4x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 239 ms | 237 ms | -0.7% | [-1.9%, +0.5%] | - | ~ | device 3.7x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.8 ms | 24.7 ms | -0.4% | [-2.3%, +1.6%] | - | ~ | device 2.2x faster than the host (was 2.5x); tape/fused 2.58x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.8 ms | 26.7 ms | -0.3% | [-1.0%, +0.3%] | - | ~ | device 2.3x faster than the host; tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.8 ms | 64.8 ms | -1.4% | [-2.8%, -0.0%] | - | ~ | device 4.5x faster than the host (was 4.0x); tape/fused 3.66x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.5 ms | 21.3 ms | -1.2% | [-9.8%, +9.1%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.9 ms | 38.8 ms | -0.4% | [-2.0%, +1.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 42.4 ms | 42.0 ms | -0.8% | [-1.4%, -0.2%] | - | ~ | device 0.8x faster than the host (was 0.7x) |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 536 ms | 540 ms | +0.7% | [-2.1%, +5.2%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 863 ms | 839 ms | -2.7% | [-6.1%, +0.8%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.94 s | 1.95 s | +0.4% | [-0.5%, +1.4%] | - | ~ | device 0.5x faster than the host (was 0.6x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 213 ms | 214 ms | +0.3% | [-1.0%, +1.5%] | - | ~ | device 0.3x faster than the host (was 0.2x); tape/fused 2.52x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 310 ms | 309 ms | -0.2% | [-4.2%, +3.9%] | - | ~ | device 0.2x faster than the host (was 0.2x); tape/fused 2.71x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 546 ms | 536 ms | -1.8% | [-5.4%, +2.0%] | - | ~ | device 0.5x faster than the host (was 0.5x); tape/fused 3.63x |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.31 ms | 1.31 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 16.0x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.31 ms | -0.6% | [-1.1%, -0.1%] | - | ~ | device 15.9x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.13 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 8.1x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.54 ms | 3.53 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 10.4x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.78 ms | +0.4% | [+0.1%, +0.7%] | - | ~ | device 7.9x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.53 ms | 4.53 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 5.1x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 11.2x faster than the host (was 10.1x); mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.80 ms | 5.78 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 4.2x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.4 ms | 30.3 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.3 ms | 30.4 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.9 ms | 26.2 ms | +1.1% | [+0.6%, +1.7%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.5 ms | 43.5 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 0.9x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.4 ms | 30.4 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.8x faster than the host; mesh/tape 1.00x |
| `MeshTape/tape/frame/double/hostdevice` | 33.0 ms | 33.1 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 0.7x faster than the host (was 0.7x); mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.5 ms | 43.3 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.2 ms | 36.1 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 0.7x faster than the host; mesh/view 0.72x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 704 µs | 697 µs | -1.0% | [-1.9%, -0.0%] | - | ~ | device 17.8x faster than the host; hand/api 0.95x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.32 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | device 15.5x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 652 µs | 662 µs | +1.5% | [+0.5%, +2.4%] | - | ~ | device 18.0x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.23 ms | 1.23 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 16.2x faster than the host (was 15.6x) |
| `Ray/mesh/intersects-morton/float/hostdevice` | 625 µs | 621 µs | -0.6% | [-1.1%, -0.0%] | - | ~ | device 16.3x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.16 ms | 1.16 ms | +0.0% | [-0.7%, +0.8%] | - | ~ | device 14.9x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.20 ms | +0.6% | [+0.2%, +1.1%] | - | ~ | device 11.9x faster than the host (was 12.5x); triangles/polygons 0.58x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.48 ms | 2.48 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 9.9x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | -0.4% | [-0.8%, +0.0%] | - | ~ | device 12.1x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.17 ms | -0.5% | [-1.0%, +0.1%] | - | ~ | device 10.2x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 612 µs | 626 µs | +2.3% | [-0.5%, +5.2%] | - | ~ | device 2.4x faster than the host (was 2.5x); tape/fused 1.15x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 694 µs | 693 µs | -0.1% | [-9.3%, +9.9%] | - | ~ | device 2.7x faster than the host; tape/fused 1.28x |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 698 µs | 718 µs | +2.8% | [+1.9%, +3.6%] | - | ~ | device 3.5x faster than the host (was 3.7x) |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 871 µs | 886 µs | +1.7% | [+1.4%, +2.1%] | - | ~ | device 3.5x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.6 ms | 18.7 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.3 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.0 ms | 18.0 ms | +0.1% | [-0.6%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.1 ms | 29.2 ms | +0.4% | [-0.1%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.9 ms | 16.0 ms | +0.7% | [-0.3%, +1.8%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 25.9 ms | 25.9 ms | +0.4% | [+0.0%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.1 ms | 17.2 ms | +0.5% | [-0.4%, +1.3%] | - | ~ | device 0.9x faster than the host; triangles/polygons 1.09x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.5 ms | 25.5 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.19x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.0 ms | 15.1 ms | +0.6% | [-0.3%, +1.5%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 23.0 ms | 23.0 ms | -0.0% | [-0.4%, +0.4%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.3x faster than the host; tape/fused 1.12x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.40 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.50 ms | 2.51 ms | +0.4% | [+0.0%, +0.8%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | +0.1% | [-0.3%, +0.4%] | - | ~ | device 3.1x faster than the host; marched/traced 3.54x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 2.99 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.8x faster than the host (was 2.7x); marched/traced 4.65x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.00 ms | 9.01 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 4.6x faster than the host (was 4.3x) |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.9 ms | 13.9 ms | +0.3% | [+0.3%, +0.3%] | - | ~ | device 3.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.29 ms | 2.37 ms | +3.7% | [+3.5%, +3.8%] | - | minor | device 3.8x faster than the host; marched/traced 12.32x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 5.76 ms | 6.01 ms | +4.5% | [+4.3%, +4.7%] | - | minor | device 2.7x faster than the host (was 2.8x); marched/traced 9.11x (was 9.42x) |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 28.9 ms | 29.2 ms | +1.3% | [+1.0%, +1.7%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 54.2 ms | 54.8 ms | +1.1% | [+0.9%, +1.2%] | - | ~ | device 2.1x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.50 ms | 5.81 ms | +5.7% | [+5.6%, +6.0%] | - | minor | device 2.8x faster than the host (was 3.0x) |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.26 ms | 9.74 ms | +5.2% | [+5.0%, +5.6%] | - | minor | device 3.0x faster than the host (was 3.1x) |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.19 ms | 6.17 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 1.2x faster than the host (was 1.2x); marched/traced 26.16x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 0.7x faster than the host (was 0.7x); marched/traced 24.30x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 161 ms | 161 ms | +0.1% | [-1.1%, +1.2%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 258 ms | 256 ms | -0.7% | [-2.9%, +1.6%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.88 ms | 4.96 ms | +1.8% | [+1.6%, +2.0%] | - | ~ | device 1.8x faster than the host; marched/traced 22.18x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.4 ms | 12.5 ms | +0.9% | [+0.7%, +1.1%] | - | ~ | device 1.3x faster than the host; marched/traced 17.27x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 110 ms | -0.8% | [-5.9%, +4.4%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 220 ms | 216 ms | -1.8% | [-2.4%, -1.2%] | - | ~ | device 0.6x faster than the host (was 0.5x) |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.4 ms | 19.4 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 26.8 ms | 26.9 ms | +0.4% | [-0.0%, +0.9%] | - | ~ | device 1.1x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 702 µs | 706 µs | +0.5% | [+0.3%, +0.7%] | - | ~ | device 17.6x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.31 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 15.5x faster than the host (was 16.4x) |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 701 µs | 715 µs | +2.0% | [+1.4%, +2.6%] | - | ~ | device 17.5x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.32 ms | 1.31 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 15.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 708 µs | 764 µs | +7.9% | [+7.6%, +8.5%] | - | minor | device 3.4x faster than the host (was 3.7x) |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 870 µs | 900 µs | +3.4% | [+3.3%, +4.1%] | - | minor | device 3.4x faster than the host (was 3.5x) |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 615 µs | 640 µs | +4.1% | [+3.7%, +4.4%] | - | minor | device 3.1x faster than the host (was 3.3x); hit/crossing 1.19x (was 1.15x) |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 636 µs | 658 µs | +3.5% | [+3.2%, +3.8%] | - | minor | device 3.6x faster than the host (was 3.7x); hit/crossing 1.37x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.79 ms | 4.80 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 10.4x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.3 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 7.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.20 ms | +0.0% | [-0.2%, +0.3%] | - | ~ | device 10.4x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.11 ms | 9.09 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 7.7x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 57.5 ms | 57.0 ms | -0.9% | [-1.6%, -0.3%] | - | ~ | device 3.2x faster than the host (was 3.1x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.2 ms | 82.1 ms | -0.2% | [-1.1%, +0.8%] | - | ~ | device 2.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 48.1 ms | 48.0 ms | -0.2% | [-1.4%, +0.9%] | - | ~ | device 3.1x faster than the host; hit/crossing 1.19x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 63.7 ms | 62.9 ms | -1.3% | [-1.7%, -0.9%] | - | ~ | device 3.4x faster than the host (was 2.5x); hit/crossing 1.31x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.8 ms | 18.7 ms | -0.7% | [-1.9%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.2 ms | 30.4 ms | +0.5% | [-0.5%, +1.5%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.7 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.1 ms | 30.5 ms | +1.4% | [+1.2%, +1.5%] | - | ~ | device 0.7x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.39 ms | 1.40 ms | +0.8% | [+0.7%, +1.0%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.50 ms | 2.51 ms | +0.4% | [-0.2%, +1.0%] | - | ~ | device 1.2x faster than the host (was 1.3x) |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.13 ms | 1.11 ms | -1.1% | [-1.4%, -0.7%] | - | ~ | device 1.9x faster than the host; hit/crossing 1.26x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.17 ms | +0.2% | [-0.4%, +0.7%] | - | ~ | device 2.1x faster than the host (was 2.1x); hit/crossing 2.13x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.8 ms | 69.0 ms | +0.3% | [-0.3%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 129 ms | 128 ms | -0.4% | [-1.7%, +0.8%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.1 ms | 62.0 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.11x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 118 ms | 118 ms | +0.4% | [-2.5%, +2.5%] | - | ~ | device 0.6x faster than the host; hit/crossing 1.09x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 454 ms | 476 ms | +4.7% | [-0.5%, +7.1%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 699 ms | 715 ms | +2.2% | [+0.8%, +3.7%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 382 ms | 379 ms | -0.9% | [-3.9%, +2.2%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.26x (was 1.19x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 539 ms | 524 ms | -2.9% | [-3.5%, -2.3%] | - | ~ | device 0.3x faster than the host (was 0.3x); hit/crossing 1.36x (was 1.30x) |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.66 ms | 3.68 ms | +0.6% | [-2.3%, +3.6%] | - | ~ | device 1.2x faster than the host; marched/traced 3.26x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.80 ms | 4.80 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 0.9x faster than the host; marched/traced 5.55x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.0 ms | 12.0 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 4.0x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.6 ms | 26.6 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.24 ms | 1.24 ms | +0.1% | [-0.9%, +1.1%] | - | ~ | device 2.5x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.87 ms | 1.86 ms | -0.5% | [-1.9%, +1.0%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 97.2 µs | 94.1 µs | -3.2% | [-4.0%, -2.5%] | - | faster | device 15.8x faster than the host (was 15.2x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 155 µs | 156 µs | +0.3% | [-0.9%, +1.5%] | - | ~ | device 10.8x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 825 µs | 826 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 960 µs | 966 µs | +0.6% | [+0.4%, +0.8%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 34.3 ms | 35.7 ms | +4.1% | [-3.2%, +12.5%] | - | ~ | device 0.1x faster than the host (was 0.1x); marched/traced 3.38x (was 3.50x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 36.8 ms | 36.9 ms | +0.3% | [+0.0%, +0.7%] | - | ~ | device 0.1x faster than the host; marched/traced 6.29x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 120 ms | 121 ms | +0.7% | [-1.1%, +2.5%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 228 ms | 232 ms | +1.9% | [+0.6%, +3.1%] | - | ~ | device 0.3x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 15.9 ms | 16.3 ms | +2.2% | [-4.2%, +8.8%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.8 ms | 22.0 ms | +0.9% | [-0.0%, +1.9%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.16 ms | 1.14 ms | -2.4% | [-5.1%, +0.4%] | - | ~ | device 1.3x faster than the host |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.51 ms | 2.52 ms | +0.7% | [+0.5%, +0.9%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.01 ms | 6.01 ms | +0.0% | [-0.6%, +0.7%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.73 ms | 6.74 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.1 ms | 23.0 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 2.2x faster than the host; marched/traced 2.69x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.7 ms | 28.5 ms | -0.8% | [-2.0%, +0.4%] | - | ~ | device 2.0x faster than the host; marched/traced 3.74x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.1 ms | 62.1 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 3.9x faster than the host (was 3.7x) |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 106 ms | +1.0% | [-0.6%, +2.8%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.9 ms | +0.4% | [-0.7%, +1.5%] | - | ~ | device 3.7x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.4 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.7x faster than the host (was 3.2x) |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 313 ms | 309 ms | -1.4% | [-5.1%, +2.4%] | - | ~ | device 0.2x faster than the host; marched/traced 1.80x |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 346 ms | 348 ms | +0.7% | [-3.7%, +5.4%] | - | ~ | device 0.2x faster than the host; marched/traced 2.87x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 551 ms | 557 ms | +1.0% | [+0.6%, +1.5%] | - | ~ | device 0.5x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 988 ms | 998 ms | +1.0% | [-0.3%, +2.4%] | - | ~ | device 0.3x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 194 ms | 192 ms | -0.9% | [-4.9%, +3.4%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 239 ms | 236 ms | -1.3% | [-6.5%, +4.1%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.95 ms | 2.95 ms | -0.1% | [-0.7%, +0.6%] | - | ~ | device 2.6x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.60 ms | 3.62 ms | +0.6% | [+0.3%, +0.9%] | - | ~ | device 3.8x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 99.0 ms | 99.7 ms | +0.7% | [-1.1%, +2.5%] | - | ~ | device 3.1x faster than the host (was 3.3x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.71 ms | 3.72 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 4.5x faster than the host (was 4.3x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.35 ms | 7.56 ms | +2.9% | [+2.9%, +3.0%] | - | ~ | device 3.4x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 5.72 ms | 6.01 ms | +5.0% | [+4.8%, +5.1%] | - | minor | device 3.0x faster than the host (was 3.1x); regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.80 ms | 3.82 ms | +0.5% | [+0.2%, +0.9%] | - | ~ | device 2.0x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.90 ms | 5.88 ms | -0.4% | [-1.2%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 129 ms | 128 ms | -0.7% | [-1.4%, -0.0%] | - | ~ | device 2.4x faster than the host (was 2.6x); one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.96 ms | 5.97 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 2.4x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.8 ms | 15.8 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 1.6x faster than the host (was 1.7x) |
| `Regions/assembly/firstHit/double/hostdevice` | 13.1 ms | 13.1 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 1.4x faster than the host; regions/hit 1.21x |
| `Render/csg/frame/float/hostdevice` | 2.55 ms | 2.54 ms | -0.3% | [-0.3%, -0.2%] | - | ~ | device 2.9x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.53 ms | 2.53 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.15 ms | 2.15 ms | +0.0% | [-1.2%, +1.3%] | - | ~ | device 8.0x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.68 ms | 5.68 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.68 ms | 5.68 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.9 ms | 26.3 ms | +1.8% | [+1.6%, +2.1%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.3 ms | 16.8 ms | +2.8% | [+2.7%, +2.9%] | - | ~ | device 2.2x faster than the host (was 2.5x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 34.9 ms | 35.3 ms | +1.1% | [+0.9%, +1.4%] | - | ~ | device 1.3x faster than the host (was 1.2x) |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 393 µs | 393 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 17.3x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 22.9x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.5 µs | 47.9 µs | -1.1% | [-2.2%, -0.1%] | - | ~ | device 26.0x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 18.7x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 276 µs | 277 µs | +0.4% | [+0.3%, +0.5%] | - | ~ | device 17.8x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.6 µs | 48.5 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 65.9x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.8 µs | 90.6 µs | -0.2% | [-0.4%, +0.0%] | - | ~ | device 41.6x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.8 µs | 47.6 µs | -0.4% | [-0.9%, +0.0%] | - | ~ | device 10.0x faster than the host |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.2 µs | 48.1 µs | -0.3% | [-0.8%, +0.3%] | - | ~ | device 18.3x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 296 µs | -0.1% | [-0.1%, -0.1%] | - | ~ | device 32.7x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.0% | [-0.4%, +0.4%] | - | ~ | device 38.1x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.27 ms | 2.26 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 3.7x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 907 µs | 907 µs | +0.0% | [-0.4%, +0.4%] | - | ~ | device 1.5x faster than the host (was 1.5x) |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 0.4x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 380 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.6x faster than the host |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 886 µs | 886 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.2x faster than the host |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 0.9x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 3.6x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.5 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 155 µs | -0.3% | [-0.6%, +0.0%] | - | ~ | device 33.0x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.5 µs | 47.7 µs | +0.4% | [+0.2%, +0.6%] | - | ~ | device 23.0x faster than the host (was 19.8x) |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 48.0 µs | 47.8 µs | -0.4% | [-0.6%, -0.2%] | - | ~ | device 15.6x faster than the host (was 14.9x) |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.8 µs | 48.3 µs | -0.9% | [-1.6%, -0.3%] | - | ~ | device 65.4x faster than the host (was 77.8x) |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.7 µs | 47.8 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 15.5x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 17.7x faster than the host |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 48.1 µs | 47.9 µs | -0.4% | [-0.6%, -0.3%] | - | ~ | device 9.3x faster than the host (was 9.8x) |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.7 µs | 47.8 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 7.5x faster than the host |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.7 µs | 47.9 µs | +0.5% | [-0.3%, +1.4%] | - | ~ | device 8.4x faster than the host |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 560 µs | 559 µs | -0.2% | [-0.8%, +0.4%] | - | ~ | device 8.1x faster than the host (was 9.4x) |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.23 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.0x faster than the host (was 1.2x) |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.1x faster than the host (was 2.0x) |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 422 µs | 421 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 2.3x faster than the host |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.6x faster than the host (was 1.7x) |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 414 µs | 413 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.4x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | +0.1% | [+0.1%, +0.1%] | - | ~ | device 1.6x faster than the host (was 1.4x) |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 2.8x faster than the host (was 3.3x) |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.04 ms | 8.01 ms | -0.3% | [-0.4%, -0.3%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.03 ms | 3.03 ms | +0.1% | [-0.6%, +0.7%] | +0.0% | ~ | device 7.3x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.77 ms | 4.78 ms | +0.3% | [-0.3%, +0.8%] | +0.0% | ~ | device 5.3x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.6 ms | 16.7 ms | +0.1% | [+0.0%, +0.3%] | +0.0% | ~ | device 5.3x faster than the host; tape/fused 1.39x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.1 ms | 24.0 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 4.0x faster than the host (was 4.3x); tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.1 ms | 23.1 ms | -0.1% | [-0.2%, -0.1%] | +0.0% | ~ | device 4.2x faster than the host (was 3.8x) |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.6 ms | 30.7 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | device 3.1x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.4 ms | 44.5 ms | +0.3% | [-0.5%, +1.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.7 ms | 45.8 ms | +0.1% | [-0.7%, +0.9%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 122 ms | 125 ms | +2.3% | [-0.9%, +5.5%] | +0.0% | ~ | device 0.8x faster than the host; tape/fused 1.02x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 126 ms | 125 ms | -0.6% | [-2.8%, +1.7%] | +0.0% | ~ | device 0.8x faster than the host; tape/fused 1.05x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 129 ms | 128 ms | -0.7% | [-2.8%, +1.4%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 133 ms | 132 ms | -0.3% | [-0.8%, +0.2%] | +0.0% | ~ | device 0.8x faster than the host (was 0.8x) |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.29 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 11.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.90 ms | 5.91 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 10.3x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 95.3 ms | 97.2 ms | +2.0% | [+1.8%, +2.2%] | - | ~ | device 3.9x faster than the host (was 3.8x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 62.7 ms | 62.8 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 3.5x faster than the host; surface/leaf 1.55x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.8 ms | 29.8 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 5.8x faster than the host (was 5.4x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 10.0 ms | 9.99 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 7.0x faster than the host (was 9.7x); surface/hit 2.98x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.0 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 1.9x faster than the host (was 2.0x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.9x faster than the host (was 1.7x); surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 783 ms | 782 ms | -0.2% | [-1.0%, +0.5%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 529 ms | 528 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 0.4x faster than the host (was 0.4x); surface/leaf 1.48x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 315 ms | 316 ms | +0.5% | [-1.0%, +2.0%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 128 ms | 128 ms | -0.1% | [-3.0%, +2.8%] | - | ~ | device 0.6x faster than the host; surface/hit 2.47x |
| `Weld/particles/region/float/hostdevice` | 3.76 ms | 3.75 ms | -0.2% | [-1.7%, +1.4%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.42 ms | 4.39 ms | -0.7% | [-1.4%, +0.0%] | - | ~ | device 3.3x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 208 µs | 209 µs | +0.4% | [-0.0%, +0.9%] | - | ~ | device 1.8x faster than the host (was 2.0x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 817 µs | 819 µs | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.1x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.31 ms | 2.32 ms | +0.8% | [+0.4%, +1.2%] | - | ~ | device 1.8x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.47 ms | 5.47 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 1.5x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 7.12 ms | 7.12 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 2.1x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 268 µs | 267 µs | -0.2% | [-0.7%, +0.3%] | - | ~ | device 1.5x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.18 ms | 1.18 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.43 ms | 3.48 ms | +1.4% | [+1.2%, +1.6%] | - | ~ | device 1.3x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6914.1 s → 8522.4 s (+23.3%), the largest peak 6142 MB → 6215 MB; 13 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 14.0 s | 13.9 s | -1.1% | 641 MB | 641 MB | +0.0% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | -0.0% | 544 MB | 544 MB | +0.0% | ~ |
| `BVHUnion` | 26.3 s | 25.9 s | -1.4% | 1064 MB | 1064 MB | +0.0% | ~ |
| `BVHUnionMixed` | 11.7 s | 11.6 s | -1.1% | 659 MB | 659 MB | +0.0% | ~ |
| `ClosestPrimitive` | 115.3 s | 114.4 s | -0.8% | 1511 MB | 1511 MB | +0.0% | ~ |
| `ClosestSurface` | 150.3 s | 146.4 s | -2.6% | 1399 MB | 1399 MB | +0.0% | ~ |
| `ConnectedComponents` | 23.4 s | 22.7 s | -3.2% | 1068 MB | 1068 MB | +0.0% | ~ |
| `Domain` | 58.2 s | 56.6 s | -2.6% | 1115 MB | 1115 MB | +0.0% | ~ |
| `DomainObject` | 57.1 s | 55.2 s | -3.4% | 1076 MB | 1077 MB | +0.1% | ~ |
| `EBGrid` | 20.7 s | 20.4 s | -1.6% | 789 MB | 789 MB | +0.0% | ~ |
| `Fused` | 56.5 s | 55.5 s | -1.7% | 1296 MB | 1296 MB | +0.0% | ~ |
| `LaunchTuning` | 573.5 s | 637.8 s | +11.2% | 3542 MB | 3565 MB | +0.6% | **minor** |
| `Mesh` | 24.2 s | 22.3 s | -8.1% | 846 MB | 847 MB | +0.0% | ~ |
| `MeshCSG` | 426.3 s | 523.2 s | +22.7% | 5352 MB | 5392 MB | +0.7% | **minor** |
| `MeshClosestPoint` | 20.2 s | 19.8 s | -2.3% | 798 MB | 799 MB | +0.1% | ~ |
| `MeshIngest` | 11.4 s | 11.2 s | -1.6% | 573 MB | 573 MB | +0.0% | ~ |
| `MeshReconcile` | 11.0 s | 10.9 s | -1.2% | 550 MB | 551 MB | +0.1% | ~ |
| `MeshTape` | 943.7 s | 1178.0 s | +24.8% | 6142 MB | 6215 MB | +1.2% | **minor** |
| `PointCloud` | 13.7 s | 12.9 s | -5.9% | 603 MB | 603 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.8 s | -0.8% | 544 MB | 544 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 7.2 s | 7.0 s | -3.0% | 544 MB | 544 MB | +0.0% | ~ |
| `Profiles` | 11.8 s | 11.4 s | -3.5% | 544 MB | 544 MB | +0.0% | ~ |
| `QueryOrder` | 16.6 s | 16.6 s | -0.4% | 730 MB | 730 MB | -0.0% | ~ |
| `Ray` | 196.4 s | 197.1 s | +0.4% | 3454 MB | 3428 MB | -0.7% | ~ |
| `RayCSG` | 227.9 s | 243.2 s | +6.7% | 3641 MB | 3750 MB | +3.0% | ~ |
| `RayCrossing` | 494.0 s | 562.1 s | +13.8% | 3721 MB | 3732 MB | +0.3% | **minor** |
| `RayParticles` | 602.0 s | 852.7 s | +41.6% | 5252 MB | 5343 MB | +1.7% | **MAJOR** |
| `RayShell` | 345.8 s | 499.5 s | +44.5% | 5014 MB | 5094 MB | +1.6% | **MAJOR** |
| `Regions` | 437.9 s | 580.6 s | +32.6% | 3852 MB | 3912 MB | +1.6% | **MAJOR** |
| `Render` | 324.5 s | 449.4 s | +38.5% | 5318 MB | 5354 MB | +0.7% | **MAJOR** |
| `RenderSection` | 387.0 s | 487.3 s | +25.9% | 5692 MB | 5939 MB | +4.3% | **MAJOR** |
| `ShapeFamilies` | 38.0 s | 39.8 s | +4.8% | 610 MB | 611 MB | +0.1% | ~ |
| `Shapes` | 30.3 s | 41.4 s | +36.5% | 624 MB | 624 MB | +0.0% | **MAJOR** |
| `SphereCloudBVH` | 13.7 s | 11.4 s | -17.1% | 544 MB | 544 MB | +0.0% | ~ |
| `SphereCloudRays` | 244.2 s | 311.0 s | +27.3% | 3695 MB | 3701 MB | +0.2% | **MAJOR** |
| `SphereContacts` | 9.1 s | 10.9 s | +20.3% | 544 MB | 544 MB | +0.0% | ~ |
| `SurfaceParts` | 500.2 s | 681.0 s | +36.1% | 3984 MB | 4016 MB | +0.8% | **MAJOR** |
| `Tape` | 95.2 s | 104.3 s | +9.6% | 1110 MB | 1109 MB | -0.0% | ~ |
| `TapeBVHUnion` | 63.4 s | 64.6 s | +1.8% | 1050 MB | 1050 MB | +0.0% | ~ |
| `Weld` | 296.0 s | 397.3 s | +34.3% | 3899 MB | 3968 MB | +1.8% | **MAJOR** |
| **all, in both** | 6914.1 s | 8522.4 s | +23.3% | 6142 MB | 6215 MB | +1.2% | **minor** |

Device kernels: 246 in both, 61 changed (7 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.

| unit | kernel | registers | stack | spills | flag |
|---|---|---:|---:|---:|---|
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> cons…` | 40 → 40 | 17888 → 18160 | 678/1048 → 682/1048 | **spills** |
| `LaunchTuning` | `void parallelForKernelFree<128u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const, …` | 40 → 40 | 12800 → 13024 | 266/448 → 270/448 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::SmoothCombine…` | 168 → 168 | 2808 → 2880 | 112/244 → 256/380 | **spills** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Fused::Node<Fused::SmoothCombineO…` | 118 → 120 | 1856 → 1872 | 0/0 → 0/0 | **registers** |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Fused::Node<Fused::SmoothCombineOp<f…` | 168 → 168 | 3248 → 3248 | 656/644 → 616/744 | **spills** |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17152 → 17440 | 188/176 → 196/176 | **spills** |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float> > >, unsigned…` | 168 → 168 | 15088 → 15344 | 3392/2380 → 3456/2384 | **spills** |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17264 → 17568 | 202/244 → 202/244 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12080 → 12288 | 130/148 → 130/148 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 80 → 80 | 17632 → 17920 | 318/520 → 318/520 | ~ |
| `LaunchTuning` | `void parallelForKernel<128u, 768u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 80 → 80 | 12560 → 12752 | 142/148 → 142/148 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 128 → 128 | 17456 → 17728 | 202/244 → 202/244 | ~ |
| `LaunchTuning` | `void parallelForKernel<256u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 128 → 128 | 12304 → 12480 | 130/148 → 130/148 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17360 → 17664 | 206/244 → 206/244 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12176 → 12384 | 130/148 → 130/148 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19696 → 20016 | 1556/1476 → 1556/1476 | ~ |
| `MeshCSG` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 14064 | 1464/1216 → 1464/1216 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16544 → 16832 | 48/36 → 48/36 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 11712 → 11952 | 40/28 → 40/28 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, RegionView<Tape<double, TriMeshS…` | 168 → 168 | 17248 → 17616 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17360 → 17664 | 206/244 → 206/244 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, RegionView<Tape<float, TriMeshSDF…` | 168 → 168 | 12304 → 12576 | 8/8 → 8/8 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12176 → 12384 | 130/148 → 130/148 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double, TriMeshSDF<…` | 168 → 168 | 20912 → 21232 | 2940/2372 → 2940/2372 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double, TriMeshSDF<double, 4ul…` | 168 → 168 | 19696 → 20016 | 1556/1476 → 1556/1476 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, RegionView<Tape<float, TriMeshSDF<fl…` | 168 → 168 | 15152 → 15408 | 3352/2332 → 3352/2332 | ~ |
| `MeshTape` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float, TriMeshSDF<float, 4ul, 4…` | 168 → 168 | 13872 → 14064 | 1464/1216 → 1464/1216 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17264 → 17568 | 202/244 → 202/244 | ~ |
| `Ray` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12080 → 12288 | 130/148 → 130/148 | ~ |
| `RayCSG` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12000 → 12224 | 132/140 → 132/140 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double, TriMeshSDF<dou…` | 168 → 168 | 16336 → 16624 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<double, Tape<double> >, Vec3T<doubl…` | 168 → 168 | 16256 → 16544 | 48/36 → 48/36 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float, TriMeshSDF<float…` | 168 → 168 | 11728 → 11984 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstCrossing<float, Tape<float> >, Vec3T<float> …` | 168 → 168 | 11584 → 11792 | 40/28 → 40/28 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17152 → 17456 | 206/244 → 206/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double> >, Vec3T<double> co…` | 168 → 168 | 17072 → 17360 | 202/244 → 202/244 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12208 → 12400 | 130/148 → 130/148 | ~ |
| `RayCrossing` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float> >, Vec3T<float> const…` | 168 → 168 | 12032 → 12240 | 130/148 → 130/148 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 19024 → 19328 | 278/232 → 278/232 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<double, Tape<double, TapeFeature::ExactOf…` | 168 → 168 | 18832 → 19136 | 274/232 → 274/232 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13504 → 13712 | 194/176 → 194/176 | ~ |
| `RayParticles` | `void parallelForKernel<128u, 384u, Apply<Collide<float, Tape<float, TapeFeature::ExactOffs…` | 168 → 168 | 13280 → 13440 | 194/176 → 194/176 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, TapeFeature::ExactO…` | 168 → 168 | 19200 → 19488 | 276/248 → 268/248 | ~ |
| `RayShell` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, TapeFeature::ExactOff…` | 168 → 168 | 13488 → 13712 | 188/192 → 188/192 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, false>, Vec3T<double> const, Reg…` | 168 → 168 | 17280 → 17552 | 202/220 → 202/220 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, true>, Vec3T<double> const, Regi…` | 168 → 168 | 17120 → 17440 | 8/8 → 8/8 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, false>, Vec3T<float> const, Regio…` | 168 → 168 | 12064 → 12272 | 130/136 → 130/136 | ~ |
| `Regions` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, true>, Vec3T<float> const, Region…` | 168 → 168 | 12160 → 12400 | 8/8 → 8/8 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, Tape<double> >, unsigned int const,…` | 168 → 168 | 19504 → 19824 | 1500/1412 → 1476/1412 | ~ |
| `Render` | `void parallelForKernel<128u, 384u, Apply<Pixel<float, Tape<float> >, unsigned int const, f…` | 168 → 168 | 13808 → 14000 | 1464/1216 → 1440/1200 | ~ |
| `RenderSection` | `void parallelForKernel<128u, 384u, Apply<Pixel<double, RegionView<Tape<double> > >, unsign…` | 168 → 168 | 20784 → 21168 | 2948/2412 → 2948/2412 | ~ |
| `ShapeFamilies` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::CombineOp<tru…` | 154 → 154 | 2616 → 2856 | 0/0 → 0/0 | ~ |
| `Shapes` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Fused::Node<Fused::CombineOp<tru…` | 138 → 138 | 1328 → 1568 | 0/0 → 0/0 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<double, Tape<double, SphereCloudBVH<doub…` | 168 → 168 | 17248 → 17568 | 158/128 → 158/128 | ~ |
| `SphereCloudRays` | `void parallelForKernel<128u, 384u, Apply<FirstHit<float, Tape<float, SphereCloudBVH<float,…` | 168 → 168 | 12096 → 12272 | 118/104 → 118/104 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17376 → 17664 | 206/220 → 206/220 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<double, Tape<double, TriMeshSDF<double, …` | 168 → 168 | 17312 → 17600 | 326/356 → 326/356 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12208 → 12384 | 130/136 → 130/136 | ~ |
| `SurfaceParts` | `void parallelForKernel<128u, 384u, Apply<RayQuery<float, Tape<float, TriMeshSDF<float, 4ul…` | 168 → 168 | 12112 → 12288 | 214/232 → 214/232 | ~ |
| `Weld` | `void parallelForKernel<128u, 384u, Apply<Query<double, (Operation)3>, Vec3T<double> const,…` | 168 → 168 | 17184 → 17536 | 424/340 → 424/340 | ~ |

1 more changed kernels are in the records.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

The head's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (13 cases): LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice, MeshCSG/smooth-tape/firstHit-morton/double/hostdevice, RayCSG/scene-tape/firstHit-morton/float/hostdevice, RayCSG/scene-tape/firstHit-random/float/hostdevice, RayCSG/crowd-tape/firstHit-morton/float/hostdevice, RayCSG/crowd-tape/firstHit-random/float/hostdevice, RayCrossing/csg-tape/firstHit-morton/float/hostdevice, RayCrossing/csg-tape/firstHit-random/float/hostdevice, RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice, RayCrossing/csg-tape/firstCrossing-random/float/hostdevice, RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice, RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice, Regions/assembly/firstHit/float/hostdevice

These probes compiled to the same code on both sides and were not run (190 cases): BVH (12), BVHRefit (2), BVHUnion (12), BVHUnionMixed (4), ClosestPrimitive (6), ClosestSurface (8), Domain (6), DomainObject (8), EBGrid (12), Fused (10), Mesh (8), MeshClosestPoint (4), MeshReconcile (2), PointCloud (40), PointCloudBVHBuild (4), PointCloudHashGridBuild (4), Profiles (8), QueryOrder (6), SphereCloudBVH (8), SphereContacts (2), Tape (20), TapeBVHUnion (4)

<!-- END receipt cuda -->
