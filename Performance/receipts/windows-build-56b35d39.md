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
base: 18394993
base-fingerprint: 70a28a9df2cdfa8e414a003f50b3615160a53dba
head: 475db3b1
head-fingerprint: 56b35d39df16741485e3c72425dc3bf1c7cc1f14
cases: 376
rounds: 2
reps: 3
date: 2026-12-14
-->

## Host comparison: green

**Accepted:** -

`475db3b1` against `18394993` (18394993179b788423291f9166426b5a93134574), 2026-12-14.

**VERDICT: no regression (0 major, 0 minor across 376 cases)**

Performance comparison: 0 major, 0 minor, 4 faster, 0 differ, 0 lost, 376 cases

- base: 18394993 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: 475db3b1 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 330 ms | 331 ms | +0.4% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 178 ms | 177 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 512 ms | 513 ms | +0.3% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 346 ms | 347 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 186 ms | 186 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 561 ms | 560 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/float/host` | 41.0 ms | 40.8 ms | -0.5% | [-1.9%, +0.9%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/double/host` | 74.9 ms | 75.2 ms | +0.4% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 55.8 ms | 55.9 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.2 ms | 51.2 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.7 ms | 64.7 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 54.6 ms | 55.5 ms | +1.8% | [-0.8%, +4.4%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 60.5 ms | 60.5 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.2 ms | 72.2 ms | +0.0% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.5 ms | 72.5 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 77.5 ms | 77.0 ms | -0.7% | [-1.4%, +0.0%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 64.6 ms | 64.6 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 99.9 ms | 100 ms | +0.1% | [-0.5%, +0.7%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.4 ms | 77.3 ms | -0.1% | [-0.3%, +0.2%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 109 ms | 108 ms | -0.8% | [-1.8%, +0.2%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 63.9 ms | 64.0 ms | +0.1% | [-0.5%, +0.8%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.5 ms | 95.1 ms | -0.4% | [-0.7%, -0.1%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.1 ms | 76.2 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 100 ms | 101 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 19.0 ms | 19.2 ms | +1.4% | [-0.5%, +3.2%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 43.3 ms | 38.3 ms | -11.6% | [-18.3%, -3.9%] | +0.0% | faster |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 73.0 ms | 73.1 ms | +0.2% | [-0.5%, +0.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.6 ms | 20.0 ms | +1.8% | [+0.6%, +2.9%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 43.5 ms | 41.8 ms | -3.9% | [-8.1%, +0.7%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.4 ms | 80.5 ms | +0.1% | [-0.6%, +0.9%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 141 ms | +0.6% | [-0.1%, +1.4%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 77.0 ms | 77.0 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | surface/leaf 1.83x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 146 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 76.7 ms | 76.7 ms | +0.0% | [-0.9%, +1.0%] | +0.0% | ~ | surface/leaf 1.90x |
| `ClosestSurface/cloud/closestSurface/double/host` | 157 ms | 157 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.1 ms | 80.2 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | surface/leaf 1.96x |
| `ClosestSurface/union/closestSurface/double/host` | 154 ms | 153 ms | -0.8% | [-2.0%, +0.4%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 81.2 ms | 81.2 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ | surface/leaf 1.89x |
| `ConnectedComponents/shells/build-coarse/float/host` | 148 ms | 148 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 655 ms | 655 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 153 ms | 153 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 678 ms | 678 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.7 ms | 13.7 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.75 ms | 6.76 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.30 ms | -1.2% | [-2.0%, -0.3%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.8 ms | 14.0 ms | +1.2% | [+0.2%, +2.2%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/double/host` | 7.12 ms | 7.14 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.31 ms | 1.31 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 39.4 ms | 39.3 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.1 ms | 21.2 ms | +0.4% | [-0.6%, +1.4%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 561 µs | 559 µs | -0.3% | [-2.3%, +1.7%] | +0.0% | ~ | whole/own 70.36x |
| `DomainObject/partsOwn/labelAt/float/host` | 301 µs | 302 µs | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ | whole/own 70.23x |
| `DomainObject/partsWhole/labels/double/host` | 39.4 ms | 39.3 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 24.2 ms | 22.6 ms | -6.8% | [-13.5%, +0.8%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 578 µs | 577 µs | -0.2% | [-1.6%, +1.2%] | +0.0% | ~ | whole/own 68.06x |
| `DomainObject/partsOwn/labelAt/double/host` | 319 µs | 315 µs | -1.2% | [-1.6%, -0.8%] | +0.0% | ~ | whole/own 71.60x (was 75.93x) |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.3 ms | 63.4 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.3 ms | 59.2 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.7 ms | 77.1 ms | -0.8% | [-1.5%, +0.0%] | +0.0% | ~ | grid/shuffled 0.82x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 67.9 ms | 67.8 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 62.9 ms | 63.0 ms | +0.2% | [-0.1%, +0.4%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.6 ms | 87.6 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | grid/shuffled 0.77x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 189 ms | 190 ms | +0.5% | [+0.2%, +0.7%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 177 ms | 177 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 255 ms | 255 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 201 ms | 201 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 186 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 284 ms | 288 ms | +1.2% | [-0.0%, +2.5%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.47 ms | 4.46 ms | -0.1% | [-0.8%, +0.6%] | - | ~ | tape/fused 2.86x |
| `Fused/smooth/signedDistance/float/host` | 12.2 ms | 12.3 ms | +0.5% | [+0.2%, +0.8%] | - | ~ | tape/fused 2.01x |
| `Fused/chain16/signedDistance/float/host` | 980 µs | 965 µs | -1.5% | [-3.7%, +0.7%] | - | ~ | tape/fused 16.67x |
| `Fused/drilled-mesh/signedDistance/float/host` | 45.9 ms | 45.9 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.2 ms | 46.2 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.55 ms | 4.57 ms | +0.5% | [-0.9%, +1.8%] | - | ~ | tape/fused 2.86x |
| `Fused/smooth/signedDistance/double/host` | 12.8 ms | 12.8 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | tape/fused 2.06x |
| `Fused/chain16/signedDistance/double/host` | 3.86 ms | 3.87 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | tape/fused 4.19x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.2 ms | 51.8 ms | -0.7% | [-1.1%, -0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.5 ms | 52.1 ms | -0.7% | [-1.0%, -0.4%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/float/host` | 82.9 ms | 83.1 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/float/host` | 228 ms | 227 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 114 ms | 114 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/double/host` | 258 ms | 260 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 71.4 ms | 71.2 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/query-random/float/host` | 213 ms | 214 ms | +0.5% | [-0.2%, +1.2%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 96.7 ms | 96.9 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `MeshSDF/refit/float/host` | 28.4 ms | 28.3 ms | -0.6% | [-1.5%, +0.3%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 754 ms | 757 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 118 ms | 118 ms | -0.3% | [-0.3%, -0.3%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 42.2 ms | 42.4 ms | +0.4% | [-4.4%, +5.7%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 841 ms | 843 ms | +0.3% | [-0.0%, +0.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.2 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.6 ms | 15.7 ms | +0.5% | [-0.1%, +1.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 319 ms | 318 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 231 ms | 232 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 90.5 ms | 90.6 ms | +0.0% | [-0.5%, +0.5%] | +0.0% | ~ | tape/fused 3.51x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.3 ms | 81.3 ms | -0.0% | [-0.2%, +0.2%] | +0.0% | ~ | tape/fused 2.85x |
| `MeshCSG/union-tape/firstHit/double/host` | 28.9 ms | 28.8 ms | -0.3% | [-1.2%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.2 ms | 17.2 ms | +0.4% | [-0.7%, +1.5%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 351 ms | 352 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 245 ms | 246 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 96.8 ms | 98.2 ms | +1.5% | [-0.7%, +3.6%] | +0.0% | ~ | tape/fused 3.59x |
| `MeshCSG/smooth-fused/frame/double/host` | 86.5 ms | 86.9 ms | +0.4% | [+0.2%, +0.7%] | +0.0% | ~ | tape/fused 2.83x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 228 ms | 228 ms | -0.0% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 248 ms | 231 ms | -7.1% | [-13.3%, +0.0%] | +0.0% | ~ | signedDistance/closestPoint 0.99x (was 0.92x) |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 304 ms | 305 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 231 ms | 231 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ | closestPoint/gradient 1.00x (was 1.07x) |
| `MeshClosestPoint/tri/signedDistance/double/host` | 257 ms | 258 ms | +0.4% | [+0.2%, +0.5%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 261 ms | 261 ms | +0.2% | [-0.3%, +0.6%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 346 ms | 338 ms | -2.4% | [-6.1%, +1.6%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 261 ms | 261 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshIngest/armadillo/read-soup/float/host` | 53.1 ms | 52.6 ms | -0.9% | [-1.9%, +0.1%] | - | ~ |  |
| `MeshIngest/armadillo/clean/float/host` | 12.5 ms | 12.3 ms | -1.4% | [-2.5%, -0.4%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/float/host` | 94.5 ms | 94.6 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/float/host` | 102 ms | 102 ms | +0.1% | [-0.3%, +0.5%] | - | ~ |  |
| `MeshIngest/armadillo/read-soup/double/host` | 54.2 ms | 54.3 ms | +0.2% | [-0.8%, +1.2%] | - | ~ |  |
| `MeshIngest/armadillo/clean/double/host` | 13.7 ms | 13.6 ms | -1.0% | [-3.3%, +1.4%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/double/host` | 105 ms | 105 ms | +0.1% | [-0.7%, +0.8%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/double/host` | 116 ms | 115 ms | -0.4% | [-1.2%, +0.4%] | - | ~ |  |
| `MeshReconcile/armadillo/reconcile/float/host` | 73.8 ms | 73.0 ms | -1.2% | [-3.2%, +0.9%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/float/host` | 40.9 ms | 41.1 ms | +0.4% | [+0.0%, +0.7%] | +0.0% | ~ | reconcile/scheduled 1.78x |
| `MeshReconcile/armadillo/reconcile/double/host` | 92.6 ms | 92.7 ms | +0.0% | [-0.6%, +1.0%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/double/host` | 55.7 ms | 56.6 ms | +1.7% | [+0.3%, +3.1%] | +0.0% | ~ | reconcile/scheduled 1.64x |
| `MeshTape/mesh/firstHit/float/host` | 48.7 ms | 48.5 ms | -0.5% | [-2.5%, +1.5%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.5 ms | 49.3 ms | +1.7% | [-0.7%, +4.2%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 19.9 ms | 19.7 ms | -1.1% | [-1.7%, -0.4%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/float/host` | 80.6 ms | 81.2 ms | +0.7% | [-0.6%, +2.0%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 49.9 ms | 50.0 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | mesh/tape 0.99x |
| `MeshTape/tape/frame/float/host` | 25.1 ms | 25.1 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | mesh/tape 0.78x |
| `MeshTape/view/firstHit/float/host` | 83.6 ms | 83.8 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.5 ms | 26.2 ms | -1.2% | [-2.4%, -0.0%] | +0.0% | ~ | mesh/view 0.75x |
| `MeshTape/mesh/firstHit/double/host` | 53.2 ms | 53.2 ms | -0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.4 ms | 53.0 ms | -0.7% | [-1.4%, +0.1%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.3 ms | 20.3 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 87.0 ms | 86.7 ms | -0.4% | [-0.4%, -0.3%] | +0.0% | ~ | mesh/tape 0.61x |
| `MeshTape/tape/firstCrossing/double/host` | 54.9 ms | 54.8 ms | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/double/host` | 27.0 ms | 27.2 ms | +0.8% | [+0.0%, +1.5%] | +0.0% | ~ | mesh/tape 0.75x |
| `MeshTape/view/firstHit/double/host` | 90.3 ms | 89.7 ms | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 29.5 ms | 29.8 ms | +1.0% | [-0.4%, +2.4%] | +0.0% | ~ | mesh/view 0.68x |
| `PointCloudBVH/uniform/build/float/host` | 53.1 ms | 53.2 ms | +0.1% | [-0.0%, +0.1%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 142 ms | 142 ms | -0.1% | [-0.4%, +0.1%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 360 ms | 360 ms | -0.1% | [-0.5%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.3 ms | 80.2 ms | -0.2% | [-0.7%, +0.4%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.73 ms | 6.72 ms | -0.2% | [-0.6%, +0.2%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 55.5 ms | 55.6 ms | +0.2% | [-0.3%, +0.6%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 155 ms | 156 ms | +0.1% | [-0.4%, +0.6%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 391 ms | 392 ms | +0.3% | [+0.1%, +0.4%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 86.9 ms | 86.5 ms | -0.5% | [-2.2%, +1.1%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 6.94 ms | 6.98 ms | +0.5% | [+0.1%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.1 ms | 14.1 ms | -0.4% | [-5.6%, +5.0%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 117 ms | 117 ms | -0.1% | [-0.3%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 472 ms | 473 ms | +0.1% | [-0.0%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 141 ms | -0.0% | [-0.4%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 803 ms | 798 ms | -0.6% | [-1.1%, -0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 15.5 ms | 15.0 ms | -3.3% | [-5.7%, -0.9%] | +0.0% | faster |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 120 ms | 120 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 490 ms | 495 ms | +0.9% | [-0.2%, +2.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 144 ms | +0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 796 ms | 797 ms | +0.1% | [-0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 54.3 ms | 54.2 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 129 ms | 128 ms | -0.3% | [-0.6%, +0.1%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 266 ms | 266 ms | +0.0% | [-0.2%, +0.2%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 148 ms | 149 ms | +0.2% | [+0.1%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 134 ms | 134 ms | -0.2% | [-0.6%, +0.3%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 56.8 ms | 57.0 ms | +0.3% | [-0.0%, +0.6%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 139 ms | 139 ms | -0.0% | [-0.5%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 296 ms | 296 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 162 ms | 162 ms | +0.1% | [-0.5%, +0.7%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 148 ms | 147 ms | -0.8% | [-1.3%, -0.3%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 11.9 ms | 12.2 ms | +2.5% | [+0.5%, +4.5%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 114 ms | 114 ms | +0.1% | [-0.1%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 315 ms | 314 ms | -0.2% | [-0.5%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 155 ms | 155 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 320 ms | 320 ms | -0.0% | [-0.1%, +0.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.7 ms | 13.6 ms | -1.0% | [-1.3%, -0.6%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 115 ms | 115 ms | +0.1% | [-0.3%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 345 ms | 346 ms | +0.1% | [+0.1%, +0.1%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 164 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 308 ms | 308 ms | +0.1% | [+0.1%, +0.2%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 35.1 ms | 35.2 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 37.9 ms | 38.1 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.63 ms | 8.36 ms | -3.1% | [-7.1%, +1.1%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.38 ms | 9.44 ms | +0.6% | [-5.6%, +3.3%] | +0.0% | ~ |  |
| `Profiles/nozzle-turned/signedDistance/float/host` | 53.5 ms | 53.4 ms | -0.2% | [-0.5%, +0.2%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.3 ms | 18.3 ms | +0.1% | [-0.3%, +0.6%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.3 ms | 54.3 ms | +0.1% | [-0.2%, +0.3%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 19.9 ms | 19.9 ms | +0.1% | [-0.3%, +0.6%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 58.9 ms | 61.2 ms | +3.8% | [-0.1%, +7.7%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 24.8 ms | 24.8 ms | -0.1% | [-0.3%, +0.2%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 59.9 ms | 59.9 ms | +0.1% | [-0.0%, +0.2%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.3 ms | 21.3 ms | +0.1% | [-0.6%, +0.8%] | - | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 60.9 ms | 61.0 ms | +0.2% | [-0.3%, +0.7%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 222 ms | 223 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 159 ms | 160 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | arrived/ordered 1.40x |
| `QueryOrder/random/mortonOrder/double/host` | 62.3 ms | 62.3 ms | -0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 260 ms | 261 ms | +0.3% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 170 ms | 170 ms | -0.1% | [-0.3%, -0.0%] | +0.0% | ~ | arrived/ordered 1.54x |
| `Ray/mesh/firstHit/float/host` | 48.4 ms | 48.3 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ | hand/api 0.95x |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.8 ms | 45.8 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 40.2 ms | 40.3 ms | +0.2% | [-0.0%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 77.7 ms | 77.8 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | triangles/polygons 0.62x |
| `Ray/mesh-polygons/intersects/float/host` | 65.1 ms | 65.4 ms | +0.6% | [-0.5%, +1.6%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.26 ms | 5.14 ms | -2.3% | [-5.4%, +1.0%] | - | ~ | tape/fused 1.48x (was 1.43x) |
| `Ray/csg-tape/firstHit/float/host` | 7.52 ms | 7.62 ms | +1.4% | [+0.1%, +2.7%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.1 ms | 52.7 ms | -0.8% | [-1.3%, -0.4%] | +0.0% | ~ | hand/api 0.98x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.1 ms | 51.4 ms | +0.6% | [+0.2%, +1.0%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 45.0 ms | 44.7 ms | -0.8% | [-1.3%, -0.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 88.8 ms | 87.5 ms | -1.5% | [-1.6%, -1.4%] | +0.0% | ~ | triangles/polygons 0.60x |
| `Ray/mesh-polygons/intersects/double/host` | 72.7 ms | 73.0 ms | +0.5% | [-0.0%, +1.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.48 ms | 5.57 ms | +1.7% | [+0.6%, +2.8%] | - | ~ | tape/fused 1.41x |
| `Ray/csg-tape/firstHit/double/host` | 7.85 ms | 7.88 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.4 ms | 17.4 ms | +0.4% | [-0.5%, +1.3%] | - | ~ | marched/traced 6.78x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 118 ms | 118 ms | +0.0% | [-0.1%, +0.2%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 22.1 ms | 21.8 ms | -1.0% | [-1.7%, -0.3%] | +0.0% | ~ | marched/traced 6.66x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 145 ms | 145 ms | +0.5% | [-0.3%, +1.3%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.2 ms | 35.3 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 19.0 ms | 18.9 ms | -0.4% | [-1.7%, +0.8%] | - | ~ | marched/traced 6.61x (was 7.39x) |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 140 ms | 125 ms | -10.9% | [-20.1%, +0.6%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.5 ms | 23.3 ms | -1.0% | [-3.3%, +1.3%] | +0.0% | ~ | marched/traced 6.43x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 150 ms | 150 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 38.4 ms | 45.5 ms | +18.5% | [-1.0%, +38.0%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.6 ms | 48.6 ms | +0.1% | [-0.9%, +1.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 48.4 ms | 48.5 ms | +0.3% | [-0.4%, +0.9%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.62 ms | 7.67 ms | +0.7% | [-0.4%, +1.9%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.12 ms | 6.13 ms | +0.1% | [-1.4%, +1.8%] | +0.0% | ~ | hit/crossing 1.25x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 178 ms | 177 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 157 ms | 156 ms | -0.2% | [-0.3%, -0.2%] | +0.0% | ~ | hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 69.4 ms | 68.9 ms | -0.7% | [-1.6%, +0.4%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.5 ms | 56.5 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | hit/crossing 1.22x |
| `RayCrossing/mesh/firstHit/double/host` | 53.3 ms | 52.8 ms | -0.8% | [-1.7%, +0.1%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 52.9 ms | 53.1 ms | +0.5% | [+0.1%, +0.8%] | +0.0% | ~ | hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.82 ms | 7.91 ms | +1.2% | [+0.3%, +2.0%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.31 ms | 6.26 ms | -0.8% | [-1.6%, +0.1%] | +0.0% | ~ | hit/crossing 1.26x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 199 ms | 200 ms | +0.3% | [-0.0%, +0.7%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 177 ms | 177 ms | +0.1% | [-0.5%, +0.8%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 76.8 ms | 76.7 ms | -0.1% | [-0.8%, +0.5%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.0 ms | 63.7 ms | -0.5% | [-1.6%, +0.6%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.1 ms | 11.0 ms | -0.5% | [-0.8%, -0.2%] | +0.0% | ~ | marched/traced 4.78x |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.6 ms | 52.8 ms | +2.2% | [-0.3%, +4.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.00 ms | 7.98 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.98 ms | 2.01 ms | +1.5% | [+0.5%, +2.4%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.83 ms | 6.86 ms | +0.4% | [-0.2%, +1.0%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 11.7 ms | 11.7 ms | -0.8% | [-1.1%, -0.5%] | +0.0% | ~ | marched/traced 5.18x |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.0 ms | 60.4 ms | +0.6% | [+0.4%, +0.8%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.57 ms | 8.73 ms | +1.8% | [+0.4%, +3.2%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.02 ms | 2.04 ms | +0.6% | [-0.2%, +1.3%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.04 ms | 7.02 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 238 ms | 243 ms | +2.2% | [-0.8%, +5.3%] | +0.0% | ~ | marched/traced 1.34x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 327 ms | 327 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 237 ms | 235 ms | -0.6% | [-1.2%, +0.0%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 250 ms | 250 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ | marched/traced 1.45x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 363 ms | 364 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 248 ms | 248 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.30 ms | 7.32 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.8 ms | 11.8 ms | +0.2% | [-0.1%, +0.5%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 265 ms | 265 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.5 ms | +0.3% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.4 ms | 30.5 ms | +0.3% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.0 ms | 22.1 ms | +0.6% | [-0.3%, +1.4%] | +0.0% | ~ | regions/hit 1.38x |
| `Regions/particles/region/double/host` | 7.65 ms | 7.63 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.3 ms | 13.3 ms | +7.8% | [-0.1%, +15.7%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 282 ms | 282 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | one-pass/each 0.05x (was 0.04x) |
| `Regions/particles/domainLabels/double/host` | 21.4 ms | 18.7 ms | -12.4% | [-57.4%, +91.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.6 ms | 32.7 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 24.7 ms | 24.1 ms | -2.5% | [-4.4%, -0.6%] | +0.0% | ~ | regions/hit 1.36x (was 1.32x) |
| `Render/csg/frame/float/host` | 13.1 ms | 13.2 ms | +0.8% | [+0.5%, +1.0%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.1 ms | 13.2 ms | +1.2% | [+0.3%, +2.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.6 ms | 19.5 ms | -0.3% | [-1.0%, +0.3%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.2 ms | +0.5% | [+0.3%, +0.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.0 ms | 14.0 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 24.6 ms | 20.5 ms | -16.9% | [-28.9%, -0.1%] | +0.0% | faster |  |
| `RenderSection/assembly/frame-section/float/host` | 68.2 ms | 68.2 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.4 ms | 70.5 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.6 ms | 16.6 ms | +0.2% | [+0.0%, +0.4%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 12.0 ms | +0.1% | [-0.1%, +0.4%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.41 ms | 3.41 ms | +0.1% | [-0.3%, +0.6%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 17.0 ms | +0.0% | [-0.2%, +0.3%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.4 ms | 17.4 ms | -0.0% | [-0.2%, +0.1%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.4 ms | 10.4 ms | -0.2% | [-0.3%, -0.0%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.1 ms | +0.0% | [-0.0%, +0.1%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 981 µs | 971 µs | -1.0% | [-2.3%, +0.4%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 2.01 ms | 2.01 ms | -0.2% | [-0.9%, +0.5%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.0 ms | 27.0 ms | +0.0% | [-0.3%, +0.3%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.14 ms | 5.09 ms | -0.9% | [-2.0%, +0.2%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 37.2 ms | 36.5 ms | -2.0% | [-5.3%, +1.6%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.8 ms | 16.8 ms | +0.1% | [-0.0%, +0.1%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.1 ms | 12.2 ms | +0.8% | [+0.0%, +1.5%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.27 ms | 3.29 ms | +0.5% | [-0.2%, +1.2%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.7 ms | 27.7 ms | -0.0% | [-0.8%, +0.7%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 28.9 ms | 29.0 ms | +0.0% | [+0.0%, +0.1%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.7 ms | 12.5 ms | -1.2% | [-2.1%, -0.3%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.4 ms | 16.2 ms | -1.0% | [-2.6%, +0.6%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.16 ms | 1.15 ms | -0.7% | [-2.1%, +0.7%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.48 ms | 2.48 ms | -0.0% | [-0.5%, +0.4%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.7 ms | 33.6 ms | -0.3% | [-0.6%, +0.1%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 10.9 ms | 10.9 ms | -0.1% | [-0.5%, +0.3%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.2 ms | 40.3 ms | +0.2% | [-0.0%, +0.4%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.0 ms | 33.0 ms | +0.1% | [-0.1%, +0.2%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 5.01 ms | 5.02 ms | +0.1% | [-0.5%, +0.6%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.18 ms | 4.19 ms | +0.1% | [-0.1%, +0.4%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.2 ms | 17.3 ms | +0.1% | [-0.8%, +1.0%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.34 ms | 4.30 ms | -0.8% | [-1.9%, +0.2%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.18 ms | 4.09 ms | -2.2% | [-3.8%, -0.6%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.23 ms | 2.28 ms | +2.2% | [+1.0%, +3.4%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.45 ms | 1.45 ms | -0.1% | [-0.5%, +0.4%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.06 ms | 2.06 ms | +0.3% | [+0.1%, +0.4%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 25.5 ms | 25.5 ms | +0.3% | [-0.9%, +1.5%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.1 ms | 46.1 ms | -0.0% | [-0.2%, +0.2%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.30 ms | 5.36 ms | +1.1% | [-0.8%, +3.0%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.48 ms | 4.47 ms | -0.1% | [-0.4%, +0.1%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.5 ms | 22.3 ms | -0.8% | [-1.9%, +0.4%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.51 ms | 4.48 ms | -0.6% | [-1.6%, +0.4%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.26 ms | 5.24 ms | -0.4% | [-0.7%, -0.1%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.47 ms | 2.51 ms | +1.7% | [-1.6%, +5.2%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.77 ms | 1.77 ms | -0.5% | [-1.2%, +0.3%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.05 ms | 2.08 ms | +1.5% | [+1.0%, +2.0%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 30.9 ms | 30.8 ms | -0.5% | [-1.4%, +0.3%] | - | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.4 ms | 56.5 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.0 ms | 36.0 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.8 ms | 91.7 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 63.6 ms | 63.5 ms | -0.2% | [-0.7%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.6 ms | 41.6 ms | -0.0% | [-0.5%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 106 ms | 106 ms | -0.4% | [-0.9%, +0.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 74.2 ms | 74.3 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 295 ms | 295 ms | +0.2% | [+0.1%, +0.4%] | +0.0% | ~ | tape/fused 0.99x |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 294 ms | 294 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 85.5 ms | 85.4 ms | -0.1% | [-1.4%, +1.2%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 342 ms | 340 ms | -0.5% | [-1.2%, +0.1%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 344 ms | 345 ms | +0.3% | [-0.6%, +1.2%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 166 ms | 166 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 189 ms | 189 ms | +0.1% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 143 ms | 143 ms | -0.2% | [-0.3%, -0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.7 ms | 89.4 ms | -0.3% | [-0.4%, -0.1%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 130 ms | +0.1% | [+0.0%, +0.2%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.5 ms | 72.6 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ | surface/leaf 1.80x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.4 ms | 61.5 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.1 ms | 34.2 ms | +0.1% | [-0.3%, +0.6%] | +0.0% | ~ | surface/hit 1.80x |
| `SurfaceParts/boxes/closestSurface/double/host` | 143 ms | 143 ms | +0.4% | [+0.3%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.0 ms | 90.9 ms | +0.9% | [+0.6%, +1.1%] | +0.0% | ~ | surface/leaf 1.58x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 82.7 ms | 80.3 ms | -2.9% | [-3.4%, -2.5%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 68.3 ms | 68.5 ms | +0.2% | [-0.4%, +0.7%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 39.2 ms | 39.3 ms | +0.3% | [+0.3%, +0.3%] | +0.0% | ~ | surface/hit 1.74x |
| `Tape/csg/signedDistance/float/host` | 13.0 ms | 12.8 ms | -1.4% | [-2.0%, -0.8%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.53 ms | 4.56 ms | +0.4% | [-1.6%, +2.6%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 25.0 ms | 24.7 ms | -1.4% | [-2.5%, -0.4%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.8 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.77 ms | 1.74 ms | -1.7% | [-3.0%, -0.3%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 133 µs | 134 µs | +0.7% | [-1.7%, +3.1%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 29.9 ms | 29.9 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.62 ms | 5.62 ms | -0.0% | [-0.8%, +0.8%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.1 ms | -0.6% | [-2.1%, +0.9%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.64 ms | 4.62 ms | -0.4% | [-0.9%, -0.0%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.1 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.50 ms | 4.55 ms | +1.3% | [-1.1%, +3.7%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.3 ms | 26.3 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.8 ms | 41.8 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.72 ms | 1.76 ms | +2.1% | [-0.6%, +5.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 270 µs | 270 µs | +0.1% | [-4.7%, +5.2%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.7 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.78 ms | 7.73 ms | -0.6% | [-0.8%, -0.3%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.3 ms | 16.2 ms | -0.9% | [-1.1%, -0.7%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.76 ms | 7.72 ms | -0.4% | [-0.6%, -0.3%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.8 ms | 41.8 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 218 ms | 217 ms | -0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.4 ms | 42.5 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 214 ms | 214 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.76 ms | 7.74 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.4 ms | 12.3 ms | -0.8% | [-0.8%, -0.7%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 413 µs | 408 µs | -1.3% | [-3.0%, +0.5%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 909 µs | 916 µs | +0.7% | [+0.1%, +1.4%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 4.21 ms | 3.83 ms | -9.0% | [-9.9%, -8.1%] | +0.0% | faster |  |
| `Weld/particles/region/double/host` | 8.26 ms | 8.26 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.1 ms | 13.1 ms | -0.0% | [-1.9%, +1.9%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 418 µs | 419 µs | +0.3% | [-1.4%, +1.9%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 938 µs | 939 µs | +0.1% | [-1.6%, +1.8%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.06 ms | 4.12 ms | +1.5% | [-1.6%, +4.5%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 909.5 s → 908.8 s (-0.1%), the largest peak 1637 MB → 1637 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 10.0 s | 9.8 s | -2.4% | 639 MB | 639 MB | -0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.4 s | -0.3% | 532 MB | 532 MB | -0.0% | ~ |
| `BVHUnion` | 19.9 s | 19.7 s | -1.2% | 975 MB | 974 MB | -0.1% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.8 s | -0.0% | 593 MB | 593 MB | +0.0% | ~ |
| `ClosestPrimitive` | 32.5 s | 32.4 s | -0.3% | 1318 MB | 1319 MB | +0.0% | ~ |
| `ClosestSurface` | 30.9 s | 30.5 s | -1.5% | 1324 MB | 1324 MB | -0.0% | ~ |
| `ConnectedComponents` | 16.9 s | 16.9 s | -0.2% | 915 MB | 915 MB | -0.0% | ~ |
| `Domain` | 19.8 s | 19.7 s | -0.4% | 1041 MB | 1041 MB | +0.0% | ~ |
| `DomainObject` | 17.6 s | 17.5 s | -0.3% | 945 MB | 945 MB | -0.0% | ~ |
| `EBGrid` | 15.2 s | 14.8 s | -2.1% | 830 MB | 830 MB | +0.0% | ~ |
| `Fused` | 26.8 s | 26.2 s | -2.2% | 1294 MB | 1292 MB | -0.1% | ~ |
| `LaunchTuning` | 41.4 s | 42.4 s | +2.2% | 1329 MB | 1329 MB | -0.0% | ~ |
| `Mesh` | 16.1 s | 16.0 s | -0.7% | 834 MB | 834 MB | +0.0% | ~ |
| `MeshCSG` | 44.7 s | 43.8 s | -1.9% | 1354 MB | 1354 MB | -0.0% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.7 s | +1.1% | 832 MB | 832 MB | +0.0% | ~ |
| `MeshIngest` | 7.4 s | 7.3 s | -0.8% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshReconcile` | 7.1 s | 7.0 s | -0.7% | 588 MB | 588 MB | +0.1% | ~ |
| `MeshTape` | 46.5 s | 46.3 s | -0.5% | 1384 MB | 1385 MB | +0.1% | ~ |
| `PointCloud` | 7.6 s | 7.5 s | -1.6% | 586 MB | 586 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 3.9 s | -2.4% | 497 MB | 497 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.3 s | -2.4% | 471 MB | 471 MB | +0.1% | ~ |
| `Profiles` | 4.8 s | 4.8 s | -0.3% | 524 MB | 524 MB | +0.0% | ~ |
| `QueryOrder` | 11.6 s | 11.5 s | -0.6% | 756 MB | 756 MB | +0.1% | ~ |
| `Ray` | 39.8 s | 40.0 s | +0.4% | 1339 MB | 1339 MB | +0.0% | ~ |
| `RayCSG` | 36.3 s | 36.3 s | -0.1% | 1270 MB | 1263 MB | -0.5% | ~ |
| `RayCrossing` | 50.0 s | 51.0 s | +1.9% | 1526 MB | 1527 MB | +0.0% | ~ |
| `RayParticles` | 54.3 s | 54.9 s | +1.2% | 1544 MB | 1544 MB | +0.0% | ~ |
| `RayShell` | 42.9 s | 42.1 s | -1.8% | 1320 MB | 1320 MB | +0.0% | ~ |
| `Regions` | 33.0 s | 33.2 s | +0.8% | 1298 MB | 1298 MB | +0.0% | ~ |
| `Render` | 40.2 s | 40.7 s | +1.1% | 1321 MB | 1321 MB | +0.0% | ~ |
| `RenderSection` | 32.8 s | 33.0 s | +0.4% | 1272 MB | 1273 MB | +0.0% | ~ |
| `ShapeFamilies` | 8.9 s | 8.9 s | -0.7% | 584 MB | 584 MB | +0.0% | ~ |
| `Shapes` | 8.7 s | 8.7 s | -0.6% | 585 MB | 585 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.0 s | -1.8% | 550 MB | 550 MB | -0.0% | ~ |
| `SphereCloudRays` | 31.5 s | 31.7 s | +0.6% | 1297 MB | 1297 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.5 s | -0.6% | 516 MB | 516 MB | -0.0% | ~ |
| `SurfaceParts` | 44.9 s | 45.4 s | +1.2% | 1637 MB | 1637 MB | -0.0% | ~ |
| `Tape` | 18.7 s | 18.6 s | -0.6% | 1007 MB | 1007 MB | +0.0% | ~ |
| `TapeBVHUnion` | 16.7 s | 16.6 s | -0.6% | 887 MB | 886 MB | -0.0% | ~ |
| `Weld` | 30.1 s | 30.1 s | -0.2% | 1281 MB | 1281 MB | -0.0% | ~ |
| **all, in both** | 909.5 s | 908.8 s | -0.1% | 1637 MB | 1637 MB | -0.0% | ~ |


Flagged after 2 rounds, and judged on 10 (6 cases): BVHRefit/uniform/refit/double/host, MeshClosestPoint/tri/signedDistance/float/host, MeshReconcile/armadillo/reconcile/double/host, PointCloudHashGridBuild/uniform/rebuild/double/host, RayCrossing/csg-tape/firstCrossing/float/host, SurfaceParts/boxes/closestLeaf/double/host

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: yellow
base: 18394993
base-fingerprint: 70a28a9df2cdfa8e414a003f50b3615160a53dba
head: 475db3b1
head-fingerprint: 56b35d39df16741485e3c72425dc3bf1c7cc1f14
cases: 458
rounds: 2
reps: 3
date: 2026-12-14
-->

## Device comparison (CUDA): yellow

**Accepted:** Accept as noise

`475db3b1` against `18394993` (18394993179b788423291f9166426b5a93134574), 2026-12-14.

**VERDICT: 1 minor regression; look at it before accepting (see Flagged above)**

Performance comparison: 0 major, 1 minor, 3 faster, 0 differ, 0 lost, 458 cases

- base: 18394993 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: 475db3b1 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.63 ms | 1.61 ms | -1.6% | [-3.7%, +0.4%] | - | ~ | device 22.7x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.40 ms | 3.41 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 18.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 1.06 ms | 1.06 ms | +0.3% | [-2.4%, +3.1%] | - | ~ | device 19.3x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.32 ms | 2.31 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 16.6x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.19 ms | 6.17 ms | -0.3% | [-3.5%, +3.1%] | - | ~ | device 7.2x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 11.9 ms | 11.9 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 5.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 33.2 ms | 33.4 ms | +0.4% | [-0.3%, +1.1%] | - | ~ | device 1.1x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 57.1 ms | 56.9 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 20.5 ms | 20.6 ms | +0.8% | [+0.1%, +1.5%] | - | ~ | device 1.0x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 48.0 ms | 47.9 ms | -0.3% | [-1.0%, +0.4%] | - | ~ | device 0.8x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 61.2 ms | 61.1 ms | -0.2% | [-1.5%, +1.1%] | - | ~ | device 0.8x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 110 ms | 109 ms | -0.9% | [-4.8%, +3.1%] | - | ~ | device 0.6x faster than the host |
| `BVHRefit/uniform/refit/float/hostdevice` | 8.17 ms | 8.20 ms | +0.3% | [-2.9%, +3.7%] | +0.0% | ~ | device 4.9x faster than the host |
| `BVHRefit/uniform/refit/double/hostdevice` | 9.86 ms | 9.90 ms | +0.4% | [-0.6%, +1.4%] | +0.0% | ~ | device 8.1x faster than the host |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 387 µs | 389 µs | +0.4% | [-0.2%, +1.0%] | - | ~ | device 15.0x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 843 µs | 845 µs | +0.2% | [+0.2%, +0.3%] | - | ~ | device 10.0x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.51 ms | 4.53 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 1.3x faster than the host |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.65 ms | 4.67 ms | +0.4% | [+0.3%, +0.6%] | - | ~ | device 1.8x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 588 µs | 587 µs | -0.3% | [-0.6%, +0.1%] | - | ~ | device 12.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.37 ms | 1.37 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 8.3x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.76 ms | 6.77 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.00 ms | 7.00 ms | +0.0% | [-0.6%, +0.6%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 905 µs | 906 µs | +0.1% | [-0.2%, +0.5%] | - | ~ | device 14.3x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.23 ms | 2.23 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 8.1x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.46 ms | 9.46 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 850 µs | 852 µs | +0.2% | [-0.2%, +0.6%] | - | ~ | device 13.5x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.06 ms | 2.06 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 8.0x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.08 ms | 9.08 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.82 ms | 9.80 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 351 µs | 349 µs | -0.6% | [-0.7%, -0.6%] | - | ~ | device 10.5x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.44 ms | 1.44 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 5.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.2 ms | 59.3 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 3.3x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.31 ms | 1.31 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.44 ms | 5.44 ms | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 518 ms | 519 ms | +0.2% | [-1.3%, +1.7%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 4.1x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.36 ms | 8.36 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 4.7x faster than the host; surface/leaf 2.39x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.7 ms | 15.7 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 8.6x faster than the host (was 7.9x) |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.22 ms | 6.22 ms | -0.1% | [-0.2%, +0.1%] | - | ~ | device 10.0x faster than the host; surface/leaf 2.52x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 147 ms | 145 ms | -1.1% | [-2.5%, +0.2%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.42x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 72.0 ms | 72.0 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.8x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 4.00 ms | 4.02 ms | +0.5% | [+0.0%, +1.0%] | - | ~ | device 3.5x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.78 ms | 2.78 ms | +0.0% | [-0.4%, +0.5%] | - | ~ | device 2.6x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 113 µs | 115 µs | +1.6% | [+0.0%, +3.1%] | - | ~ | device 12.9x faster than the host |
| `Domain/particles/labels/double/hostdevice` | 7.43 ms | 7.34 ms | -1.2% | [-2.4%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.69 ms | 3.67 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 112 µs | 115 µs | +2.4% | [-0.3%, +5.1%] | - | ~ | device 12.9x faster than the host (was 13.4x) |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.3 ms | 12.3 ms | -0.1% | [-0.8%, +0.5%] | - | ~ | device 3.6x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 8.91 ms | 8.95 ms | +0.4% | [+0.1%, +0.8%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 264 µs | 265 µs | +0.3% | [-0.3%, +0.9%] | - | ~ | device 2.4x faster than the host (was 2.5x); whole/own 46.28x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 151 µs | 153 µs | +1.3% | [+0.7%, +1.9%] | - | ~ | device 2.5x faster than the host (was 2.3x); whole/own 58.30x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 20.3 ms | 20.4 ms | +0.3% | [-0.4%, +1.0%] | - | ~ | device 2.3x faster than the host |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 12.1 ms | 12.1 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 2.0x faster than the host |
| `DomainObject/partsOwn/labels/double/hostdevice` | 411 µs | 414 µs | +0.7% | [-0.7%, +2.1%] | - | ~ | device 1.6x faster than the host; whole/own 49.22x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 240 µs | 242 µs | +1.0% | [+0.6%, +1.4%] | - | ~ | device 1.4x faster than the host (was 1.5x); whole/own 49.91x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 10.4 ms | 10.4 ms | -0.3% | [-0.7%, +0.1%] | +0.0% | ~ | device 10.0x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 10.4 ms | 10.4 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ | device 9.2x faster than the host; grid/morton 1.00x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 17.5 ms | 17.5 ms | -0.3% | [-0.9%, +0.2%] | +0.0% | ~ | device 6.9x faster than the host; grid/shuffled 0.59x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 222 ms | 226 ms | +1.5% | [-0.1%, +3.2%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 160 ms | 163 ms | +1.5% | [+0.7%, +2.4%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.39x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 286 ms | 286 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ | device 0.4x faster than the host; grid/shuffled 0.79x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.1 ms | 27.1 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | device 4.1x faster than the host (was 4.3x) |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.1 ms | 29.3 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ | device 3.8x faster than the host; grid/morton 0.93x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 60.8 ms | 61.0 ms | +0.5% | [+0.4%, +0.6%] | +0.0% | ~ | device 2.4x faster than the host; grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 204 ms | 207 ms | +1.4% | [+0.7%, +2.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 159 ms | 161 ms | +0.7% | [-0.8%, +2.3%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.29x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 251 ms | 251 ms | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.83x |
| `Fused/csg/signedDistance/float/hostdevice` | 48.1 µs | 48.2 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 23.3x faster than the host; tape/fused 4.75x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.7 µs | 49.8 µs | +0.4% | [-0.0%, +0.7%] | - | ~ | device 43.8x faster than the host; tape/fused 7.68x |
| `Fused/chain16/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | -0.1% | [-0.6%, +0.4%] | - | ~ | device 9.2x faster than the host (was 9.7x); tape/fused 10.64x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.4 ms | 17.4 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 6.7x faster than the host; tape/fused 1.80x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.3 ms | 31.3 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.8x faster than the host |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 810 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 0.6x faster than the host; tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 280 ms | 281 ms | +0.2% | [-2.5%, +2.9%] | - | ~ | device 0.4x faster than the host; tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 284 ms | 284 ms | -0.0% | [-1.1%, +1.1%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.22 ms | 8.22 ms | +0.1% | [-1.1%, +1.2%] | +0.0% | ~ | device 10.7x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.36 ms | 8.22 ms | -1.7% | [-2.8%, -0.6%] | +0.0% | ~ | device 10.8x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.15 ms | 8.21 ms | +0.8% | [+0.2%, +1.4%] | +0.0% | ~ | device 11.9x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.35 ms | 8.27 ms | -0.9% | [-1.9%, +0.0%] | +0.0% | ~ | device 10.7x faster than the host; default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 717 µs | 717 µs | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.81 ms | 1.81 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.09 ms | 1.09 ms | +0.1% | [-0.1%, +0.4%] | +0.0% | ~ | device 2.3x faster than the host; default/this 0.66x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 818 µs | 823 µs | +0.6% | [+0.3%, +0.8%] | +0.0% | ~ | device 3.1x faster than the host; default/this 0.87x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 731 µs | 734 µs | +0.4% | [-0.3%, +1.0%] | +0.0% | ~ | device 12.1x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 812 µs | 815 µs | +0.4% | [-0.0%, +0.8%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.90x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 734 µs | 732 µs | -0.3% | [-1.0%, +0.4%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 729 µs | 723 µs | -0.8% | [-1.5%, -0.0%] | +0.0% | ~ | device 12.1x faster than the host; default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 157 ms | 161 ms | +2.2% | [-0.9%, +5.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 158 ms | 157 ms | -0.6% | [-3.4%, +2.3%] | +0.0% | ~ | device 0.7x faster than the host (was 0.6x); default/this 1.02x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 162 ms | 158 ms | -2.5% | [-5.6%, +0.8%] | +0.0% | ~ | device 0.6x faster than the host (was 0.5x); default/this 1.01x (was 0.97x) |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 160 ms | 161 ms | +0.9% | [+0.1%, +1.6%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.41 ms | +0.3% | [-0.1%, +0.8%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.84 ms | 2.83 ms | -0.3% | [-0.8%, +0.1%] | +0.0% | ~ | device 0.9x faster than the host; default/this 0.50x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 1.95 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.72x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.58 ms | 1.58 ms | +0.3% | [+0.1%, +0.4%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.26 ms | 7.22 ms | -0.6% | [-1.4%, +0.2%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.28 ms | 7.27 ms | -0.2% | [-1.1%, +0.7%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.23 ms | 7.25 ms | +0.2% | [+0.1%, +0.3%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.29 ms | 7.30 ms | +0.1% | [-0.8%, +0.9%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 8.51 ms | 8.42 ms | -0.9% | [-2.7%, +0.8%] | - | ~ | device 15.6x faster than the host (was 11.4x) |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 16.6 ms | 16.6 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 8.6x faster than the host (was 8.0x) |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 168 ms | 169 ms | +0.2% | [-1.1%, +1.5%] | - | ~ | device 0.6x faster than the host |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 285 ms | 281 ms | -1.5% | [-3.0%, -0.0%] | - | ~ | device 0.4x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.5 ms | 24.5 ms | -0.0% | [-0.8%, +0.8%] | - | ~ | device 4.0x faster than the host |
| `MeshSDF/query-random/float/hostdevice` | 58.7 ms | 58.8 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 2.5x faster than the host |
| `MeshSDF/query-morton/double/hostdevice` | 156 ms | 157 ms | +0.4% | [-2.6%, +3.5%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 243 ms | 242 ms | -0.3% | [-1.0%, +0.5%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.06 ms | 2.04 ms | -0.9% | [-1.3%, -0.5%] | - | ~ | device 5.1x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.46 ms | 3.45 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 4.1x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.40 ms | 6.39 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.1 ms | 64.0 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 3.1x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 92.8 ms | 93.6 ms | +0.8% | [-0.1%, +1.8%] | - | ~ | device 2.3x faster than the host |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 241 ms | 244 ms | +1.1% | [-0.8%, +2.9%] | - | ~ | device 3.7x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.7 ms | 24.7 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 2.0x faster than the host; tape/fused 2.59x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 26.9 ms | 26.7 ms | -0.7% | [-1.1%, -0.3%] | - | ~ | device 2.2x faster than the host; tape/fused 3.50x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 65.5 ms | 65.1 ms | -0.5% | [-1.3%, +0.3%] | - | ~ | device 3.9x faster than the host; tape/fused 3.74x |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 20.9 ms | 21.8 ms | +4.5% | [-3.9%, +12.9%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 38.6 ms | 38.5 ms | -0.3% | [-1.7%, +1.2%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 41.8 ms | 42.3 ms | +1.3% | [-1.5%, +4.2%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 539 ms | 533 ms | -1.1% | [-2.0%, +4.3%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 871 ms | 867 ms | -0.4% | [-2.5%, +1.7%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.97 s | 2.00 s | +1.5% | [-1.5%, +4.5%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 200 ms | 198 ms | -0.8% | [-8.1%, +7.4%] | - | ~ | device 0.2x faster than the host; tape/fused 2.69x |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 305 ms | 314 ms | +2.9% | [+0.2%, +5.6%] | - | ~ | device 0.2x faster than the host; tape/fused 2.76x (was 2.85x) |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 547 ms | 557 ms | +2.0% | [-2.6%, +6.7%] | - | ~ | device 0.5x faster than the host; tape/fused 3.58x |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.0 ms | 12.1 ms | +0.1% | [-0.9%, +1.2%] | - | ~ | device 9.8x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.2 ms | 59.3 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 3.0x faster than the host (was 2.5x) |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 259 ms | 261 ms | +0.6% | [-1.9%, +3.2%] | - | ~ | device 0.5x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 244 ms | 244 ms | -0.1% | [-1.4%, +1.1%] | - | ~ | device 0.6x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/float/hostdevice` | 2.65 ms | 2.65 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 15.7x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/double/hostdevice` | 5.31 ms | 5.31 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ | device 10.3x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.31 ms | 1.31 ms | +0.1% | [-0.5%, +0.8%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.32 ms | 1.32 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 15.6x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.15 ms | 2.13 ms | -0.7% | [-1.2%, -0.3%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.53 ms | 3.52 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.78 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.48x |
| `MeshTape/tape/frame/float/hostdevice` | 4.59 ms | 4.59 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.46x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.77 ms | 3.78 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 9.8x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.78 ms | 5.79 ms | +0.2% | [-0.2%, +0.5%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.2 ms | 30.4 ms | +0.4% | [+0.2%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.4 ms | 30.2 ms | -0.6% | [-0.9%, -0.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.8 ms | 25.8 ms | +0.3% | [-0.0%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.4 ms | 43.4 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.4 ms | 30.5 ms | +0.5% | [-0.1%, +1.0%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 33.1 ms | 32.8 ms | -0.7% | [-1.2%, -0.2%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.79x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.5 ms | 43.4 ms | -0.2% | [-0.5%, +0.0%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.2 ms | 36.1 ms | -0.3% | [-1.8%, +1.2%] | - | ~ | device 0.7x faster than the host; mesh/view 0.71x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 681 µs | 679 µs | -0.2% | [-0.7%, +0.2%] | - | ~ | device 11.0x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.83 ms | 1.83 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 997 µs | 996 µs | -0.1% | [-0.4%, +0.1%] | - | ~ | device 9.3x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.59 ms | 4.59 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.96 ms | 2.96 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.13 ms | 7.09 ms | -0.5% | [-0.9%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.77 ms | 7.79 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.3 ms | 13.4 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | +0.2% | [+0.1%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.45 ms | 1.46 ms | +1.1% | [-0.4%, +2.5%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.89 ms | 3.89 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 527 µs | 526 µs | -0.2% | [-0.8%, +0.5%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.50 ms | 4.51 ms | +0.4% | [-1.3%, +2.1%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.25 ms | 4.18 ms | -1.7% | [-2.8%, -0.6%] | - | ~ | device 5.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 7.97 ms | 8.13 ms | +1.9% | [+0.7%, +3.2%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.7 ms | 15.7 ms | +0.4% | [+0.0%, +0.7%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.01 ms | -0.1% | [-0.5%, +0.2%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.6 ms | 17.5 ms | -0.4% | [-0.8%, -0.1%] | - | ~ | device 1.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 15.0 ms | 14.9 ms | -0.5% | [-1.7%, +0.7%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.58 ms | 1.58 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 10.4x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.60 ms | 4.60 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 830 µs | 836 µs | +0.7% | [-0.1%, +1.6%] | - | ~ | device 10.2x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.16 ms | 4.13 ms | -0.6% | [-0.8%, -0.5%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.6 ms | 16.6 ms | -0.3% | [-1.2%, +0.7%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.1 ms | 21.1 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.92 ms | 8.96 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.5 ms | 14.5 ms | +0.3% | [-0.0%, +0.7%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.3 ms | 20.2 ms | -0.8% | [-0.9%, -0.6%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.75 ms | 2.72 ms | -0.9% | [-1.0%, -0.8%] | - | ~ | device 4.7x faster than the host (was 4.6x) |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.72 ms | 6.74 ms | +0.3% | [+0.1%, +0.4%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.71 ms | 2.70 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.39 ms | 6.36 ms | -0.6% | [-1.0%, -0.2%] | - | ~ | device 3.0x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.8 ms | 33.8 ms | +0.0% | [-1.6%, +1.6%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.5 ms | 68.3 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.5 ms | 18.4 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.7 ms | -0.5% | [-0.7%, -0.3%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.0 ms | 38.4 ms | +1.1% | [+0.7%, +1.5%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 12.8 ms | 12.8 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | device 3.6x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 9.67 ms | 9.68 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 3.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 12.9 ms | 12.8 ms | -0.3% | [-0.4%, -0.3%] | +0.0% | ~ | device 3.6x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 10.2 ms | 10.2 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ | device 3.7x faster than the host |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 3.28 ms | 3.29 ms | +0.3% | [-0.4%, +1.1%] | +0.0% | ~ | device 3.6x faster than the host (was 4.6x) |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 2.60 ms | 2.59 ms | -0.4% | [-1.4%, +0.5%] | +0.0% | ~ | device 3.5x faster than the host (was 3.4x) |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 4.56 ms | 4.54 ms | -0.3% | [-0.5%, -0.2%] | +0.0% | ~ | device 2.5x faster than the host |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 3.03 ms | 3.05 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ | device 3.3x faster than the host |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 361 µs | 361 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 51.5x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.64 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 419 µs | 418 µs | -0.1% | [-0.4%, +0.3%] | - | ~ | device 46.0x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 646 µs | 647 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 5.7x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.6 ms | 37.7 ms | +0.3% | [-0.1%, +0.7%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.9 ms | 13.9 ms | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.6 ms | 14.6 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 0.3x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 16.8 ms | 16.9 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 3.5x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 9.09 ms | 9.10 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ | device 5.0x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 7.28 ms | 7.30 ms | +0.3% | [-0.3%, +1.0%] | +0.0% | ~ | device 5.4x faster than the host; arrived/ordered 1.25x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 17.6 ms | 17.5 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 3.4x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 113 ms | 113 ms | +0.4% | [-0.8%, +1.7%] | +0.0% | ~ | device 0.4x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 82.3 ms | 78.8 ms | -4.2% | [-5.7%, -2.7%] | +0.0% | faster | device 0.5x faster than the host (was 0.5x); arrived/ordered 1.43x (was 1.37x) |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 701 µs | 707 µs | +0.8% | [+0.6%, +0.9%] | - | ~ | device 17.2x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.32 ms | +0.9% | [+0.7%, +1.1%] | - | ~ | device 15.1x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 658 µs | 659 µs | +0.1% | [-0.8%, +1.1%] | - | ~ | device 17.8x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.23 ms | 1.23 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 15.7x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 627 µs | 634 µs | +1.1% | [+0.3%, +1.8%] | - | ~ | device 15.6x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.16 ms | 1.16 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 14.5x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.19 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 11.9x faster than the host; triangles/polygons 0.59x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.49 ms | 2.49 ms | +0.3% | [-0.2%, +0.7%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | -0.1% | [-0.9%, +0.6%] | - | ~ | device 11.7x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.18 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 618 µs | 635 µs | +2.7% | [-5.3%, +6.1%] | - | ~ | device 2.4x faster than the host; tape/fused 1.15x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 669 µs | 700 µs | +4.6% | [-0.5%, +9.8%] | - | ~ | device 2.6x faster than the host (was 2.7x); tape/fused 1.27x (was 1.33x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 726 µs | 729 µs | +0.3% | [+0.1%, +0.4%] | - | ~ | device 3.4x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 887 µs | 889 µs | +0.2% | [-0.2%, +0.6%] | - | ~ | device 3.3x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.6 ms | 18.6 ms | -0.1% | [-0.7%, +0.5%] | - | ~ | device 0.7x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.1 ms | 30.4 ms | +0.8% | [+0.3%, +1.2%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.2 ms | 18.0 ms | -1.2% | [-1.8%, -0.6%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.2 ms | 29.2 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.7 ms | 15.8 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 25.9 ms | 26.0 ms | +0.0% | [-0.6%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.1 ms | 17.2 ms | +0.6% | [-0.3%, +1.5%] | - | ~ | device 0.8x faster than the host; triangles/polygons 1.08x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.4 ms | 25.4 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.19x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.0 ms | 15.0 ms | +0.4% | [-0.8%, +1.5%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 22.9 ms | 23.1 ms | +0.5% | [+0.0%, +1.1%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.24 ms | 1.25 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.37 ms | 2.37 ms | -0.0% | [-0.5%, +0.5%] | - | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.53 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.0x faster than the host; marched/traced 3.56x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 3.00 ms | 3.00 ms | +0.2% | [+0.1%, +0.2%] | - | ~ | device 2.7x faster than the host; marched/traced 4.61x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.00 ms | 9.01 ms | +0.2% | [+0.0%, +0.4%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.8 ms | 13.9 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.38 ms | 2.38 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 3.6x faster than the host; marched/traced 12.22x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.01 ms | 6.03 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 2.6x faster than the host; marched/traced 9.07x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.2 ms | 29.1 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 54.6 ms | 54.6 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.1x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.82 ms | 5.81 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.74 ms | 9.75 ms | +0.1% | [-0.3%, +0.5%] | - | ~ | device 2.9x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.19 ms | 6.21 ms | +0.4% | [-0.4%, +1.2%] | - | ~ | device 1.1x faster than the host; marched/traced 25.91x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.6 ms | 10.6 ms | +0.4% | [+0.1%, +0.6%] | - | ~ | device 0.7x faster than the host; marched/traced 24.28x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 160 ms | 161 ms | +0.8% | [+0.1%, +1.5%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 254 ms | 257 ms | +1.5% | [+0.5%, +2.4%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.94 ms | 4.95 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 1.7x faster than the host; marched/traced 22.57x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.5 ms | 12.5 ms | -0.1% | [-0.2%, -0.0%] | - | ~ | device 1.2x faster than the host; marched/traced 17.28x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 110 ms | 112 ms | +1.6% | [-0.9%, +4.0%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 218 ms | 216 ms | -0.5% | [-3.6%, +2.6%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 19.4 ms | +0.6% | [+0.3%, +0.9%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 27.0 ms | 26.9 ms | -0.6% | [-1.0%, -0.1%] | - | ~ | device 1.0x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 707 µs | 707 µs | -0.0% | [-1.2%, +1.2%] | - | ~ | device 17.2x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.31 ms | 1.32 ms | +0.7% | [+0.4%, +0.9%] | - | ~ | device 15.1x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 704 µs | 707 µs | +0.5% | [-0.7%, +1.7%] | - | ~ | device 17.2x faster than the host; hit/crossing 1.00x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.31 ms | 1.31 ms | +0.3% | [+0.1%, +0.5%] | - | ~ | device 15.2x faster than the host; hit/crossing 1.01x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 774 µs | 772 µs | -0.2% | [-0.5%, +0.1%] | - | ~ | device 3.3x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 895 µs | 897 µs | +0.2% | [-0.4%, +0.8%] | - | ~ | device 3.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 628 µs | 628 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 3.2x faster than the host; hit/crossing 1.23x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 651 µs | 650 µs | -0.2% | [-0.7%, +0.3%] | - | ~ | device 3.5x faster than the host; hit/crossing 1.38x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.81 ms | 4.80 ms | -0.3% | [-0.6%, +0.0%] | - | ~ | device 10.1x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.3 ms | 10.4 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 6.8x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.20 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 10.0x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.11 ms | 9.10 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 6.8x faster than the host; hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 58.6 ms | 57.9 ms | -1.2% | [-2.8%, +0.4%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 82.0 ms | 82.8 ms | +0.9% | [-0.9%, +2.8%] | - | ~ | device 2.3x faster than the host (was 2.5x) |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 48.2 ms | 48.3 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 3.0x faster than the host; hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 63.5 ms | 63.2 ms | -0.5% | [-0.8%, -0.1%] | - | ~ | device 2.5x faster than the host; hit/crossing 1.31x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.9 ms | 18.7 ms | -0.8% | [-1.2%, -0.4%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.2 ms | 30.2 ms | -0.0% | [-0.8%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.9 ms | +1.0% | [+0.1%, +1.8%] | - | ~ | device 0.7x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.3 ms | 30.1 ms | -0.5% | [-0.8%, -0.3%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.40 ms | 1.40 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.4% | [-0.7%, +0.0%] | - | ~ | device 1.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.13 ms | 1.13 ms | -0.5% | [-0.6%, -0.3%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.24x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.18 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 2.0x faster than the host; hit/crossing 2.12x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.9 ms | 68.7 ms | -0.4% | [-0.8%, +0.1%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 129 ms | 129 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.3 ms | 62.2 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 119 ms | 117 ms | -1.8% | [-2.7%, -0.9%] | - | ~ | device 0.5x faster than the host; hit/crossing 1.10x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 460 ms | 473 ms | +2.9% | [+0.2%, +5.5%] | - | ~ | device 0.4x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 716 ms | 705 ms | -1.6% | [-2.7%, -0.4%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 371 ms | 379 ms | +2.2% | [-0.0%, +4.5%] | - | ~ | device 0.4x faster than the host (was 0.4x); hit/crossing 1.25x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 535 ms | 524 ms | -2.0% | [-3.5%, -0.5%] | - | ~ | device 0.3x faster than the host; hit/crossing 1.35x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.61 ms | 3.58 ms | -0.8% | [-4.0%, +2.6%] | - | ~ | device 1.2x faster than the host; marched/traced 3.35x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.77 ms | 4.75 ms | -0.5% | [-1.6%, +0.6%] | - | ~ | device 0.9x faster than the host; marched/traced 5.60x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.0 ms | 12.0 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.6 ms | 26.6 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.23 ms | 1.23 ms | -0.0% | [-1.0%, +0.9%] | - | ~ | device 2.5x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.86 ms | 1.85 ms | -0.7% | [-1.8%, +0.4%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 98.8 µs | 95.7 µs | -3.2% | [-4.5%, -1.9%] | - | faster | device 15.4x faster than the host (was 14.7x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 155 µs | 155 µs | +0.4% | [-2.4%, +3.3%] | - | ~ | device 10.8x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 827 µs | 826 µs | -0.2% | [-0.4%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 969 µs | 966 µs | -0.3% | [-0.8%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 34.8 ms | 35.1 ms | +1.0% | [-3.4%, +5.5%] | - | ~ | device 0.1x faster than the host; marched/traced 3.41x (was 3.51x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 37.1 ms | 36.9 ms | -0.4% | [-3.0%, +2.1%] | - | ~ | device 0.1x faster than the host; marched/traced 6.36x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 122 ms | 120 ms | -2.2% | [-3.7%, -0.6%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 233 ms | 235 ms | +0.9% | [-2.6%, +4.4%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.0 ms | 16.2 ms | +1.1% | [-1.5%, +3.8%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 22.0 ms | 21.7 ms | -1.3% | [-2.4%, -0.1%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.20 ms | 1.15 ms | -3.7% | [-10.4%, +3.5%] | - | ~ | device 1.3x faster than the host (was 1.2x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.54 ms | 2.55 ms | +0.4% | [-0.8%, +1.6%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 5.99 ms | 5.99 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.73 ms | 6.70 ms | -0.4% | [-1.1%, +0.2%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.0 ms | 23.2 ms | +0.9% | [-0.0%, +1.8%] | - | ~ | device 2.1x faster than the host; marched/traced 2.70x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.5 ms | +0.4% | [-0.2%, +0.9%] | - | ~ | device 1.9x faster than the host; marched/traced 3.65x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.7 ms | 62.8 ms | +0.2% | [-0.5%, +1.0%] | - | ~ | device 3.5x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 106 ms | 104 ms | -2.0% | [-2.4%, -1.5%] | - | ~ | device 2.3x faster than the host (was 2.2x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.9 ms | 13.8 ms | -0.6% | [-0.8%, -0.3%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.5 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 3.1x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 311 ms | 303 ms | -2.5% | [-6.4%, +1.6%] | - | ~ | device 0.2x faster than the host (was 0.2x); marched/traced 1.86x (was 1.78x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 356 ms | 344 ms | -3.4% | [-5.9%, -0.8%] | - | faster | device 0.2x faster than the host (was 0.2x); marched/traced 2.87x (was 2.75x) |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 554 ms | 564 ms | +1.9% | [+1.0%, +2.7%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 979 ms | 987 ms | +0.8% | [-2.0%, +3.7%] | - | ~ | device 0.4x faster than the host (was 0.2x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 190 ms | 188 ms | -0.9% | [-3.9%, +2.2%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 236 ms | 242 ms | +2.3% | [-1.4%, +6.1%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.79 ms | 2.79 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 2.7x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.62 ms | 3.62 ms | +0.0% | [-0.5%, +0.6%] | - | ~ | device 3.6x faster than the host |
| `Regions/particles/regionByRegion/float/hostdevice` | 88.6 ms | 88.1 ms | -0.6% | [-1.0%, -0.2%] | - | ~ | device 3.7x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.66 ms | 3.66 ms | -0.2% | [-0.4%, +0.1%] | - | ~ | device 3.8x faster than the host (was 3.6x) |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.59 ms | 7.58 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 3.3x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 6.01 ms | 6.02 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 2.9x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.51 ms | 3.52 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | device 2.1x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.93 ms | 5.96 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 140 ms | 140 ms | +0.2% | [-0.7%, +1.1%] | - | ~ | device 2.4x faster than the host (was 2.2x); one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/hostdevice` | 5.92 ms | 5.97 ms | +0.8% | [+0.4%, +1.2%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.9 ms | 15.9 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 13.1 ms | 13.1 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.3x faster than the host; regions/hit 1.22x |
| `Render/csg/frame/float/hostdevice` | 2.58 ms | 2.58 ms | -0.1% | [-0.3%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.56 ms | 2.57 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.15 ms | 2.15 ms | -0.2% | [-0.2%, -0.2%] | - | ~ | device 7.9x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.70 ms | 5.71 ms | +0.2% | [+0.2%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.70 ms | 5.70 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 25.9 ms | 25.9 ms | -0.1% | [-1.7%, +1.7%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.7 ms | 16.7 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 2.2x faster than the host |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.3 ms | 35.3 ms | -0.1% | [-0.6%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 393 µs | 393 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 16.9x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 22.9x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.2 µs | 48.2 µs | +0.1% | [-0.3%, +0.4%] | - | ~ | device 25.8x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 270 µs | 270 µs | -0.1% | [-0.1%, +0.0%] | - | ~ | device 18.7x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 277 µs | 277 µs | -0.2% | [-0.4%, -0.0%] | - | ~ | device 17.6x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.6 µs | 48.5 µs | -0.1% | [-0.7%, +0.5%] | - | ~ | device 65.8x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.5 µs | 90.9 µs | +0.4% | [+0.3%, +0.5%] | - | ~ | device 40.4x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.9 µs | 47.8 µs | -0.3% | [-0.7%, +0.1%] | - | ~ | device 9.7x faster than the host |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.3 µs | 48.4 µs | +0.3% | [-0.1%, +0.6%] | - | ~ | device 17.1x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 31.7x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | -0.1% | [-0.3%, +0.2%] | - | ~ | device 37.6x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.25 ms | 2.26 ms | +0.4% | [-0.4%, +1.2%] | - | ~ | device 3.6x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 907 µs | 906 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.1 ms | 25.0 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 381 µs | +0.1% | [-0.0%, +0.1%] | - | ~ | device 1.6x faster than the host (was 1.5x) |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 885 µs | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 0.9x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.5 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 155 µs | -0.0% | [-0.2%, +0.2%] | - | ~ | device 33.2x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.6 µs | 47.6 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 18.3x faster than the host |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 47.7 µs | 47.8 µs | +0.2% | [-0.1%, +0.6%] | - | ~ | device 14.7x faster than the host (was 15.4x) |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.5 µs | 48.3 µs | -0.5% | [-1.5%, +0.5%] | - | ~ | device 64.5x faster than the host |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.7 µs | 47.7 µs | +0.0% | [-0.3%, +0.4%] | - | ~ | device 15.6x faster than the host |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.1% | [-0.3%, +0.0%] | - | ~ | device 17.4x faster than the host |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 48.0 µs | 47.8 µs | -0.2% | [-0.3%, -0.2%] | - | ~ | device 9.9x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 48.0 µs | 47.7 µs | -0.6% | [-0.8%, -0.4%] | - | ~ | device 7.1x faster than the host (was 7.4x) |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.6 µs | 48.1 µs | +0.9% | [-0.3%, +2.2%] | - | ~ | device 8.4x faster than the host (was 8.8x) |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 558 µs | 558 µs | -0.2% | [-0.2%, -0.1%] | - | ~ | device 8.2x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.23 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.1x faster than the host |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 2.0x faster than the host (was 1.9x) |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.2x faster than the host (was 2.4x) |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host (was 1.6x) |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 414 µs | 414 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.3x faster than the host (was 1.4x) |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.3x faster than the host |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.8x faster than the host |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.01 ms | 8.04 ms | +0.4% | [+0.2%, +0.6%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 888 µs | 891 µs | +0.4% | [-0.2%, +0.9%] | +0.0% | ~ | device 10.4x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.66 ms | 2.65 ms | -0.2% | [-0.4%, -0.0%] | +0.0% | ~ | device 4.7x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 13.5 ms | 13.5 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | device 3.6x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 10.2 ms | 10.2 ms | +0.1% | [-0.0%, +0.3%] | +0.0% | ~ | device 3.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.4 ms | 14.4 ms | -0.1% | [-0.4%, +0.1%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 14.0 ms | 14.0 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 11.0 ms | 11.0 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 2.99 ms | 3.01 ms | +0.5% | [+0.3%, +0.8%] | +0.0% | ~ | device 7.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.71 ms | 4.71 ms | -0.1% | [-0.4%, +0.2%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.7 ms | 16.7 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 5.1x faster than the host; tape/fused 1.39x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.2 ms | 24.2 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.2 ms | 23.2 ms | -0.1% | [-0.1%, -0.0%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.6 ms | 30.7 ms | +0.1% | [+0.1%, +0.2%] | +0.0% | ~ | device 3.0x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.4 ms | 44.1 ms | -0.7% | [-1.5%, +0.1%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.6 ms | 45.8 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 122 ms | 124 ms | +1.4% | [+0.4%, +2.5%] | +0.0% | ~ | device 0.7x faster than the host; tape/fused 1.04x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 125 ms | 130 ms | +4.0% | [+2.9%, +4.9%] | +0.0% | minor | device 0.8x faster than the host (was 0.8x); tape/fused 1.04x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 127 ms | 129 ms | +1.9% | [+1.3%, +2.4%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 132 ms | 135 ms | +2.0% | [-0.2%, +4.3%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.60 ms | 1.59 ms | -0.6% | [-0.7%, -0.5%] | +0.0% | ~ | device 10.8x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.30 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 11.8x faster than the host (was 11.3x) |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.91 ms | 5.90 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 9.9x faster than the host; surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.4 ms | 96.2 ms | -0.2% | [-1.7%, +1.4%] | - | ~ | device 4.0x faster than the host |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 62.8 ms | 62.8 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 3.5x faster than the host (was 3.2x); surface/leaf 1.53x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.8 ms | 29.8 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 4.9x faster than the host (was 5.4x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.98 ms | 9.99 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 6.9x faster than the host; surface/hit 2.99x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.0 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 1.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 782 ms | 782 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 527 ms | 531 ms | +0.8% | [-0.1%, +1.6%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.47x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 313 ms | 318 ms | +1.6% | [+1.4%, +1.8%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 126 ms | 128 ms | +1.3% | [+0.7%, +1.9%] | - | ~ | device 0.6x faster than the host; surface/hit 2.48x |
| `Tape/csg/signedDistance/float/hostdevice` | 228 µs | 229 µs | +0.2% | [+0.0%, +0.4%] | - | ~ | device 10.8x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | -0.0% | [-0.1%, +0.0%] | - | ~ | device 23.7x faster than the host |
| `Tape/smooth/signedDistance/float/hostdevice` | 384 µs | 383 µs | -0.2% | [-0.6%, +0.1%] | - | ~ | device 11.9x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.55 ms | 1.55 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 9.2x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.6 µs | 75.4 µs | -0.2% | [-0.4%, -0.0%] | - | ~ | device 6.6x faster than the host |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | +0.1% | [-0.3%, +0.5%] | - | ~ | device 4.7x faster than the host |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 657 µs | 654 µs | -0.4% | [-0.9%, +0.0%] | - | ~ | device 10.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 11.8x faster than the host |
| `Tape/chain16/signedDistance/float/hostdevice` | 510 µs | 510 µs | -0.0% | [-0.5%, +0.5%] | - | ~ | device 7.0x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.2 µs | 48.2 µs | +0.1% | [-0.2%, +0.3%] | - | ~ | device 27.4x faster than the host (was 26.6x) |
| `Tape/csg/signedDistance/double/hostdevice` | 859 µs | 860 µs | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.0x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 810 µs | 811 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.8x faster than the host |
| `Tape/union64/signedDistance/double/hostdevice` | 6.65 ms | 6.65 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 193 µs | 192 µs | -0.1% | [-0.4%, +0.2%] | - | ~ | device 2.9x faster than the host (was 3.0x) |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | -0.1% | [-0.2%, -0.1%] | - | ~ | device 2.1x faster than the host (was 2.1x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.13 ms | 2.14 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.59 ms | 1.59 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 8.2x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.81 ms | 3.81 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 10.6x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.51 ms | 6.52 ms | +0.1% | [+0.0%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.41 ms | 3.43 ms | +0.6% | [+0.1%, +1.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.47 ms | 4.47 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 3.1x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 201 µs | 200 µs | -0.3% | [-0.7%, +0.1%] | - | ~ | device 1.8x faster than the host (was 2.0x) |
| `Weld/blocks/closestSurface/float/hostdevice` | 808 µs | 805 µs | -0.4% | [-0.6%, -0.1%] | - | ~ | device 1.1x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.35 ms | 2.35 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.34 ms | 5.34 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 1.5x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.99 ms | 6.98 ms | -0.1% | [-0.8%, +0.5%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 264 µs | 264 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.6x faster than the host |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.44 ms | 1.20 ms | -16.2% | [-28.0%, +0.2%] | - | ~ | device 0.7x faster than the host (was 0.6x) |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.49 ms | 3.49 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6045.7 s → 6041.3 s (-0.1%), the largest peak 6248 MB → 6248 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.9 s | 14.1 s | +1.4% | 658 MB | 659 MB | +0.1% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | +0.4% | 566 MB | 566 MB | +0.1% | ~ |
| `BVHUnion` | 26.2 s | 26.2 s | +0.3% | 1081 MB | 1082 MB | +0.1% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.8 s | -0.2% | 677 MB | 677 MB | +0.0% | ~ |
| `ClosestPrimitive` | 112.5 s | 113.8 s | +1.1% | 1527 MB | 1526 MB | -0.0% | ~ |
| `ClosestSurface` | 145.1 s | 146.2 s | +0.8% | 1415 MB | 1415 MB | -0.0% | ~ |
| `ConnectedComponents` | 22.8 s | 22.8 s | +0.4% | 1083 MB | 1083 MB | +0.0% | ~ |
| `Domain` | 57.0 s | 56.7 s | -0.6% | 1131 MB | 1131 MB | -0.1% | ~ |
| `DomainObject` | 54.5 s | 55.2 s | +1.3% | 1092 MB | 1092 MB | -0.1% | ~ |
| `EBGrid` | 20.9 s | 20.9 s | -0.0% | 806 MB | 806 MB | -0.0% | ~ |
| `Fused` | 55.1 s | 55.5 s | +0.8% | 1312 MB | 1312 MB | -0.1% | ~ |
| `LaunchTuning` | 525.0 s | 522.8 s | -0.4% | 3564 MB | 3564 MB | -0.0% | ~ |
| `Mesh` | 22.5 s | 22.7 s | +0.9% | 864 MB | 864 MB | -0.0% | ~ |
| `MeshCSG` | 415.4 s | 409.4 s | -1.4% | 5407 MB | 5407 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.2 s | 19.6 s | -3.1% | 816 MB | 816 MB | +0.0% | ~ |
| `MeshIngest` | 11.4 s | 11.3 s | -0.4% | 591 MB | 590 MB | -0.0% | ~ |
| `MeshReconcile` | 11.1 s | 11.5 s | +3.1% | 568 MB | 568 MB | -0.0% | ~ |
| `MeshTape` | 788.0 s | 787.6 s | -0.1% | 6248 MB | 6248 MB | +0.0% | ~ |
| `PointCloud` | 13.4 s | 13.2 s | -1.1% | 620 MB | 620 MB | +0.0% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.9 s | +0.7% | 566 MB | 566 MB | +0.0% | ~ |
| `PointCloudHashGridBuild` | 6.9 s | 7.2 s | +4.1% | 566 MB | 566 MB | -0.0% | ~ |
| `Profiles` | 11.5 s | 11.6 s | +0.8% | 566 MB | 566 MB | +0.0% | ~ |
| `QueryOrder` | 16.8 s | 16.7 s | -0.3% | 747 MB | 748 MB | +0.0% | ~ |
| `Ray` | 189.2 s | 189.1 s | -0.1% | 3428 MB | 3429 MB | +0.0% | ~ |
| `RayCSG` | 218.4 s | 217.3 s | -0.5% | 3750 MB | 3750 MB | +0.0% | ~ |
| `RayCrossing` | 452.9 s | 452.7 s | -0.1% | 3732 MB | 3732 MB | +0.0% | ~ |
| `RayParticles` | 572.7 s | 575.1 s | +0.4% | 5344 MB | 5344 MB | -0.0% | ~ |
| `RayShell` | 349.8 s | 349.8 s | +0.0% | 5095 MB | 5095 MB | -0.0% | ~ |
| `Regions` | 365.7 s | 364.5 s | -0.3% | 3912 MB | 3912 MB | +0.0% | ~ |
| `Render` | 270.0 s | 269.5 s | -0.2% | 5382 MB | 5383 MB | +0.0% | ~ |
| `RenderSection` | 295.4 s | 298.7 s | +1.1% | 5962 MB | 5962 MB | +0.0% | ~ |
| `ShapeFamilies` | 24.3 s | 23.7 s | -2.6% | 628 MB | 628 MB | -0.0% | ~ |
| `Shapes` | 24.4 s | 24.8 s | +1.6% | 641 MB | 641 MB | -0.0% | ~ |
| `SphereCloudBVH` | 9.3 s | 9.4 s | +1.3% | 567 MB | 567 MB | -0.0% | ~ |
| `SphereCloudRays` | 179.4 s | 179.3 s | -0.1% | 3701 MB | 3702 MB | +0.0% | ~ |
| `SphereContacts` | 9.0 s | 8.9 s | -0.8% | 566 MB | 566 MB | +0.0% | ~ |
| `SurfaceParts` | 379.2 s | 377.6 s | -0.4% | 4015 MB | 4016 MB | +0.0% | ~ |
| `Tape` | 62.5 s | 63.1 s | +0.9% | 1126 MB | 1126 MB | +0.0% | ~ |
| `TapeBVHUnion` | 44.8 s | 44.8 s | +0.1% | 1066 MB | 1066 MB | +0.0% | ~ |
| `Weld` | 221.2 s | 220.6 s | -0.3% | 3967 MB | 3967 MB | +0.0% | ~ |
| **all, in both** | 6045.7 s | 6041.3 s | -0.1% | 6248 MB | 6248 MB | +0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


Flagged after 2 rounds, and judged on 10 (4 cases): EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice, MeshCSG/smooth-tape/firstHit-morton/double/hostdevice, Ray/csg-fused/firstHit-morton/float/hostdevice, SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice

<!-- END receipt cuda -->
