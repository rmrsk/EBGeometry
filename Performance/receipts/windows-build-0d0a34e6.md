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
head: e31f6c0c
head-fingerprint: 0d0a34e6cc3597def6095f7c76896b5200646082
cases: 376
rounds: 2
reps: 3
date: 2026-12-16
-->

## Host comparison: green

**Accepted:** -

`e31f6c0c` against `18394993` (18394993179b788423291f9166426b5a93134574), 2026-12-16.

**VERDICT: no regression (0 major, 0 minor across 376 cases)**

Performance comparison: 0 major, 0 minor, 8 faster, 0 differ, 0 lost, 376 cases

- base: 18394993 (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- head: e31f6c0c (gcc 13.3.0, simd avx2, gpu host, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest/float/host` | 330 ms | 333 ms | +1.1% | [+0.2%, +2.0%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/float/host` | 179 ms | 179 ms | -0.3% | [-2.1%, +1.5%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/float/host` | 515 ms | 515 ms | +0.0% | [-1.0%, +1.0%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-nearest/double/host` | 347 ms | 348 ms | +0.5% | [+0.0%, +0.9%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/ray-any/double/host` | 187 ms | 186 ms | -0.2% | [-0.7%, +0.3%] | +0.0% | ~ |  |
| `BVH/mesh-boxes/point-nearest/double/host` | 561 ms | 561 ms | -0.1% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/float/host` | 42.1 ms | 41.4 ms | -1.7% | [-5.0%, +1.9%] | +0.0% | ~ |  |
| `BVHRefit/uniform/refit/double/host` | 75.7 ms | 76.1 ms | +0.5% | [-0.6%, +1.5%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/float/host` | 55.8 ms | 56.2 ms | +0.7% | [-0.4%, +1.7%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/float/host` | 51.3 ms | 51.8 ms | +1.0% | [-0.5%, +2.5%] | +0.0% | ~ |  |
| `BVHUnion/spheres/build/double/host` | 64.5 ms | 64.7 ms | +0.3% | [-0.7%, +1.4%] | +0.0% | ~ |  |
| `BVHUnion/spheres/query-random/double/host` | 55.0 ms | 54.9 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/float/host` | 61.0 ms | 61.4 ms | +0.7% | [-2.1%, +3.6%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/float/host` | 72.4 ms | 72.6 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/build/double/host` | 72.6 ms | 72.4 ms | -0.2% | [-0.8%, +0.4%] | +0.0% | ~ |  |
| `BVHUnion/capsules-diagonal/query-random/double/host` | 77.6 ms | 77.7 ms | +0.2% | [-0.8%, +1.1%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/float/host` | 67.4 ms | 64.7 ms | -4.0% | [-8.7%, +1.2%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/float/host` | 105 ms | 101 ms | -3.9% | [-8.2%, +0.8%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/build/double/host` | 77.9 ms | 77.5 ms | -0.6% | [-1.8%, +0.7%] | +0.0% | ~ |  |
| `BVHUnion/cylinders-random/query-random/double/host` | 108 ms | 108 ms | +0.1% | [-1.1%, +1.4%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/float/host` | 63.9 ms | 64.4 ms | +0.8% | [-0.5%, +2.1%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/host` | 95.7 ms | 95.7 ms | +0.1% | [-0.6%, +0.7%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/build/double/host` | 76.3 ms | 76.2 ms | -0.2% | [-0.6%, +0.3%] | +0.0% | ~ |  |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/host` | 101 ms | 101 ms | +0.0% | [-0.6%, +0.7%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/float/host` | 18.9 ms | 19.6 ms | +3.4% | [-2.9%, +4.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/parts/closestPrimitive/float/host` | 39.8 ms | 39.8 ms | +0.0% | [-0.7%, +0.7%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/host` | 72.9 ms | 73.2 ms | +0.4% | [-0.2%, +1.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/csg/closestPrimitive/double/host` | 19.7 ms | 19.0 ms | -3.3% | [-4.0%, -2.6%] | +0.0% | faster |  |
| `ClosestPrimitive/parts/closestPrimitive/double/host` | 41.9 ms | 41.9 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ |  |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/host` | 80.7 ms | 81.4 ms | +0.8% | [-1.0%, +2.7%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestSurface/float/host` | 140 ms | 140 ms | -0.0% | [-1.3%, +1.3%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/float/host` | 75.5 ms | 75.4 ms | -0.1% | [-0.3%, +0.1%] | +0.0% | ~ | surface/leaf 1.85x |
| `ClosestSurface/union/closestSurface/float/host` | 146 ms | 147 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/float/host` | 93.2 ms | 76.6 ms | -17.9% | [-30.5%, +0.3%] | +0.0% | ~ | surface/leaf 1.91x (was 1.57x) |
| `ClosestSurface/cloud/closestSurface/double/host` | 157 ms | 158 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `ClosestSurface/cloud/closestLeaf/double/host` | 80.1 ms | 80.6 ms | +0.6% | [+0.4%, +0.7%] | +0.0% | ~ | surface/leaf 1.96x |
| `ClosestSurface/union/closestSurface/double/host` | 153 ms | 153 ms | -0.0% | [-0.2%, +0.1%] | +0.0% | ~ |  |
| `ClosestSurface/union/closestLeaf/double/host` | 82.7 ms | 81.3 ms | -1.7% | [-3.6%, +0.2%] | +0.0% | ~ | surface/leaf 1.88x |
| `ConnectedComponents/shells/build-coarse/float/host` | 147 ms | 148 ms | +0.3% | [+0.1%, +0.5%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/float/host` | 658 ms | 659 ms | +0.2% | [-0.3%, +0.8%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-coarse/double/host` | 153 ms | 153 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `ConnectedComponents/shells/build-fine/double/host` | 677 ms | 676 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `Domain/particles/labels/float/host` | 13.8 ms | 13.7 ms | -0.3% | [-0.8%, +0.3%] | +0.0% | ~ |  |
| `Domain/particles/labelAt/float/host` | 6.77 ms | 6.76 ms | -0.2% | [-0.4%, +0.0%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/float/host` | 1.31 ms | 1.31 ms | +0.1% | [-0.7%, +1.0%] | +0.0% | ~ |  |
| `Domain/particles/labels/double/host` | 13.9 ms | 13.4 ms | -3.7% | [-3.9%, -3.6%] | +0.0% | faster |  |
| `Domain/particles/labelAt/double/host` | 7.11 ms | 7.01 ms | -1.4% | [-1.9%, -1.0%] | +0.0% | ~ |  |
| `Domain/particles/surfaceGroups/double/host` | 1.31 ms | 1.29 ms | -0.9% | [-2.4%, +0.5%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labels/float/host` | 39.3 ms | 39.4 ms | +0.4% | [-0.0%, +0.9%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/float/host` | 21.4 ms | 21.2 ms | -1.3% | [-1.6%, -0.9%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/float/host` | 563 µs | 565 µs | +0.4% | [-0.4%, +1.1%] | +0.0% | ~ | whole/own 69.84x |
| `DomainObject/partsOwn/labelAt/float/host` | 301 µs | 301 µs | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | whole/own 70.26x |
| `DomainObject/partsWhole/labels/double/host` | 39.3 ms | 39.5 ms | +0.5% | [+0.2%, +0.8%] | +0.0% | ~ |  |
| `DomainObject/partsWhole/labelAt/double/host` | 22.7 ms | 22.7 ms | +0.1% | [-0.6%, +0.7%] | +0.0% | ~ |  |
| `DomainObject/partsOwn/labels/double/host` | 577 µs | 578 µs | +0.3% | [-1.5%, +2.1%] | +0.0% | ~ | whole/own 68.25x |
| `DomainObject/partsOwn/labelAt/double/host` | 315 µs | 316 µs | +0.5% | [-0.2%, +1.3%] | +0.0% | ~ | whole/own 71.72x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/host` | 63.5 ms | 63.7 ms | +0.5% | [-0.3%, +1.2%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/host` | 59.3 ms | 59.3 ms | +0.1% | [-0.3%, +0.5%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/host` | 77.1 ms | 77.1 ms | -0.0% | [-0.3%, +0.2%] | +0.0% | ~ | grid/shuffled 0.83x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/host` | 68.0 ms | 68.0 ms | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ |  |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/host` | 63.2 ms | 63.2 ms | -0.0% | [-0.6%, +0.6%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/host` | 87.6 ms | 87.6 ms | -0.0% | [-0.6%, +0.5%] | +0.0% | ~ | grid/shuffled 0.78x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/host` | 190 ms | 189 ms | -0.4% | [-0.5%, -0.2%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/host` | 178 ms | 177 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ | grid/morton 1.07x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/host` | 255 ms | 255 ms | +0.1% | [-0.6%, +0.8%] | +0.0% | ~ | grid/shuffled 0.74x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/host` | 200 ms | 200 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ |  |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/host` | 186 ms | 186 ms | -0.2% | [-0.8%, +0.5%] | +0.0% | ~ | grid/morton 1.08x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/host` | 287 ms | 286 ms | -0.5% | [-1.2%, +0.3%] | +0.0% | ~ | grid/shuffled 0.70x |
| `Fused/csg/signedDistance/float/host` | 4.50 ms | 4.47 ms | -0.6% | [-1.7%, +0.4%] | - | ~ | tape/fused 3.25x (was 2.87x) |
| `Fused/smooth/signedDistance/float/host` | 13.8 ms | 12.1 ms | -12.2% | [-21.8%, -0.3%] | - | faster | tape/fused 2.05x (was 1.80x) |
| `Fused/chain16/signedDistance/float/host` | 983 µs | 1.26 ms | +27.7% | [-1.2%, +57.0%] | - | ~ | tape/fused 12.94x (was 16.52x) |
| `Fused/drilled-mesh/signedDistance/float/host` | 46.0 ms | 45.9 ms | -0.3% | [-0.8%, +0.3%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/float/host` | 46.2 ms | 46.3 ms | +0.2% | [-0.2%, +0.5%] | +0.0% | ~ |  |
| `Fused/csg/signedDistance/double/host` | 4.62 ms | 4.57 ms | -1.2% | [-3.1%, +0.8%] | - | ~ | tape/fused 2.86x |
| `Fused/smooth/signedDistance/double/host` | 12.7 ms | 12.8 ms | +1.0% | [-0.1%, +2.1%] | - | ~ | tape/fused 2.05x |
| `Fused/chain16/signedDistance/double/host` | 3.90 ms | 3.86 ms | -1.0% | [-1.2%, -0.8%] | - | ~ | tape/fused 4.18x |
| `Fused/drilled-mesh/signedDistance/double/host` | 52.2 ms | 52.0 ms | -0.3% | [-0.9%, +0.4%] | +0.0% | ~ | tape/fused 1.01x |
| `Fused/drilled-mesh-tape/signedDistance/double/host` | 52.4 ms | 52.6 ms | +0.2% | [-0.5%, +1.0%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/float/host` | 88.7 ms | 83.0 ms | -6.5% | [-12.4%, +0.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/float/host` | 228 ms | 227 ms | -0.2% | [-0.2%, -0.2%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/build/double/host` | 114 ms | 116 ms | +1.2% | [+0.1%, +2.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w4/query-random/double/host` | 267 ms | 268 ms | +0.5% | [-5.1%, +6.3%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/build/float/host` | 72.2 ms | 71.7 ms | -0.8% | [-1.6%, -0.0%] | +0.0% | ~ |  |
| `TriMeshSDF/w8/query-random/float/host` | 217 ms | 215 ms | -1.0% | [-3.5%, +1.7%] | +0.0% | ~ |  |
| `MeshSDF/build/float/host` | 97.5 ms | 97.5 ms | +0.1% | [-0.8%, +1.0%] | +0.0% | ~ |  |
| `MeshSDF/refit/float/host` | 28.9 ms | 28.7 ms | -0.8% | [-3.5%, +2.0%] | - | ~ |  |
| `MeshSDF/query-random/float/host` | 775 ms | 779 ms | +0.5% | [-5.4%, +6.8%] | +0.0% | ~ |  |
| `MeshSDF/build/double/host` | 119 ms | 119 ms | -0.2% | [-1.1%, +0.8%] | +0.0% | ~ |  |
| `MeshSDF/refit/double/host` | 42.6 ms | 43.1 ms | +1.0% | [-4.5%, +6.8%] | - | ~ |  |
| `MeshSDF/query-random/double/host` | 865 ms | 853 ms | -1.5% | [-5.2%, +2.5%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/firstHit/float/host` | 26.1 ms | 26.5 ms | +1.3% | [+0.9%, +1.8%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/float/host` | 15.6 ms | 15.7 ms | +0.8% | [-0.2%, +1.8%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/float/host` | 320 ms | 320 ms | +0.1% | [-1.1%, +1.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/float/host` | 232 ms | 233 ms | +0.1% | [-1.0%, +1.2%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/float/host` | 91.3 ms | 90.5 ms | -0.8% | [-2.2%, +0.5%] | +0.0% | ~ | tape/fused 3.54x |
| `MeshCSG/smooth-fused/frame/float/host` | 81.6 ms | 81.9 ms | +0.4% | [-0.1%, +0.9%] | +0.0% | ~ | tape/fused 2.84x |
| `MeshCSG/union-tape/firstHit/double/host` | 29.4 ms | 29.1 ms | -0.7% | [-3.6%, +2.2%] | +0.0% | ~ |  |
| `MeshCSG/union-tape/frame/double/host` | 17.3 ms | 17.1 ms | -0.7% | [-1.7%, +0.3%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/firstHit/double/host` | 360 ms | 367 ms | +1.9% | [-3.1%, +7.0%] | +0.0% | ~ |  |
| `MeshCSG/smooth-tape/frame/double/host` | 247 ms | 246 ms | -0.3% | [-1.3%, +0.6%] | +0.0% | ~ |  |
| `MeshCSG/smooth-fused/firstHit/double/host` | 97.9 ms | 97.5 ms | -0.4% | [-1.5%, +0.7%] | +0.0% | ~ | tape/fused 3.77x |
| `MeshCSG/smooth-fused/frame/double/host` | 87.3 ms | 87.3 ms | -0.1% | [-1.1%, +1.0%] | +0.0% | ~ | tape/fused 2.82x |
| `MeshClosestPoint/tri/signedDistance/float/host` | 229 ms | 229 ms | +0.3% | [-0.7%, +1.2%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/float/host` | 232 ms | 231 ms | -0.4% | [-1.2%, +0.4%] | +0.0% | ~ | signedDistance/closestPoint 0.99x |
| `MeshClosestPoint/mesh/closestPoint/float/host` | 307 ms | 305 ms | -0.6% | [-2.0%, +0.7%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/float/host` | 231 ms | 231 ms | -0.1% | [-0.5%, +0.4%] | +0.0% | ~ | closestPoint/gradient 1.00x |
| `MeshClosestPoint/tri/signedDistance/double/host` | 260 ms | 259 ms | -0.5% | [-2.0%, +1.0%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/closestPoint/double/host` | 263 ms | 267 ms | +1.2% | [-0.3%, +2.8%] | +0.0% | ~ | signedDistance/closestPoint 0.97x |
| `MeshClosestPoint/mesh/closestPoint/double/host` | 339 ms | 349 ms | +3.1% | [-2.3%, +8.7%] | +0.0% | ~ |  |
| `MeshClosestPoint/tri/gradient/double/host` | 263 ms | 263 ms | +0.2% | [-1.3%, +1.6%] | +0.0% | ~ | closestPoint/gradient 1.01x |
| `MeshIngest/armadillo/read-soup/float/host` | 52.7 ms | 53.6 ms | +1.6% | [-0.3%, +3.6%] | - | ~ |  |
| `MeshIngest/armadillo/clean/float/host` | 12.5 ms | 12.6 ms | +0.3% | [-1.8%, +2.5%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/float/host` | 95.3 ms | 99.0 ms | +3.9% | [-0.8%, +8.6%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/float/host` | 102 ms | 103 ms | +0.2% | [-1.5%, +1.9%] | - | ~ |  |
| `MeshIngest/armadillo/read-soup/double/host` | 60.1 ms | 54.6 ms | -9.1% | [-16.8%, +0.1%] | - | ~ |  |
| `MeshIngest/armadillo/clean/double/host` | 13.6 ms | 13.8 ms | +1.5% | [-1.3%, +4.4%] | - | ~ |  |
| `MeshIngest/armadillo/read-dcel/double/host` | 106 ms | 111 ms | +4.9% | [-1.3%, +11.1%] | +0.0% | ~ |  |
| `MeshIngest/armadillo/read-triangles/double/host` | 115 ms | 116 ms | +1.0% | [-0.1%, +2.0%] | - | ~ |  |
| `MeshReconcile/armadillo/reconcile/float/host` | 74.1 ms | 72.8 ms | -1.7% | [-3.3%, -0.0%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/float/host` | 41.2 ms | 44.2 ms | +7.1% | [-1.2%, +15.5%] | +0.0% | ~ | reconcile/scheduled 1.65x (was 1.80x) |
| `MeshReconcile/armadillo/reconcile/double/host` | 93.0 ms | 93.2 ms | +0.3% | [-2.1%, +2.7%] | +0.0% | ~ |  |
| `MeshReconcile/armadillo/reconcile-scheduled/double/host` | 55.6 ms | 55.6 ms | +0.0% | [-0.5%, +3.2%] | +0.0% | ~ | reconcile/scheduled 1.68x |
| `MeshTape/mesh/firstHit/float/host` | 48.5 ms | 49.1 ms | +1.2% | [-0.5%, +3.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/float/host` | 48.6 ms | 48.7 ms | +0.2% | [-0.4%, +0.8%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/float/host` | 20.6 ms | 19.9 ms | -3.8% | [-7.4%, -0.1%] | +0.0% | faster |  |
| `MeshTape/tape/firstHit/float/host` | 81.0 ms | 81.6 ms | +0.8% | [-0.1%, +1.7%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/float/host` | 50.4 ms | 50.3 ms | -0.1% | [-1.3%, +1.1%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/float/host` | 25.3 ms | 25.5 ms | +0.9% | [-0.9%, +2.8%] | +0.0% | ~ | mesh/tape 0.78x (was 0.82x) |
| `MeshTape/view/firstHit/float/host` | 84.6 ms | 83.9 ms | -0.8% | [-2.6%, +1.0%] | +0.0% | ~ | mesh/view 0.58x |
| `MeshTape/view/frame/float/host` | 26.6 ms | 26.6 ms | -0.1% | [-2.4%, +2.2%] | +0.0% | ~ | mesh/view 0.75x (was 0.77x) |
| `MeshTape/mesh/firstHit/double/host` | 53.2 ms | 53.5 ms | +0.4% | [-1.1%, +2.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/firstCrossing/double/host` | 53.3 ms | 53.4 ms | +0.2% | [-1.5%, +2.0%] | +0.0% | ~ |  |
| `MeshTape/mesh/frame/double/host` | 20.6 ms | 20.4 ms | -1.2% | [-2.6%, +0.2%] | +0.0% | ~ |  |
| `MeshTape/tape/firstHit/double/host` | 88.3 ms | 89.5 ms | +1.4% | [-3.7%, +6.7%] | +0.0% | ~ | mesh/tape 0.60x |
| `MeshTape/tape/firstCrossing/double/host` | 56.6 ms | 55.4 ms | -2.3% | [-6.1%, +1.8%] | +0.0% | ~ | mesh/tape 0.97x |
| `MeshTape/tape/frame/double/host` | 27.7 ms | 27.4 ms | -0.8% | [-4.2%, +2.8%] | +0.0% | ~ | mesh/tape 0.74x |
| `MeshTape/view/firstHit/double/host` | 91.8 ms | 90.8 ms | -1.1% | [-3.2%, +1.1%] | +0.0% | ~ | mesh/view 0.59x |
| `MeshTape/view/frame/double/host` | 30.3 ms | 29.7 ms | -2.0% | [-6.2%, +2.5%] | +0.0% | ~ | mesh/view 0.69x |
| `PointCloudBVH/uniform/build/float/host` | 53.2 ms | 54.0 ms | +1.4% | [-0.9%, +3.7%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/float/host` | 144 ms | 144 ms | -0.2% | [-1.9%, +1.7%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/float/host` | 378 ms | 361 ms | -4.3% | [-7.4%, -1.1%] | - | faster |  |
| `PointCloudBVH/uniform/closest-random/float/host` | 80.3 ms | 80.4 ms | +0.1% | [-0.5%, +0.8%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/float/host` | 6.77 ms | 6.88 ms | +1.7% | [-0.5%, +3.9%] | - | ~ |  |
| `PointCloudBVH/uniform/build/double/host` | 57.4 ms | 56.4 ms | -1.7% | [-6.5%, +3.6%] | +0.0% | ~ |  |
| `PointCloudBVH/uniform/all1nn/double/host` | 161 ms | 160 ms | -0.7% | [-6.1%, +5.2%] | - | ~ |  |
| `PointCloudBVH/uniform/all8nn/double/host` | 393 ms | 393 ms | -0.1% | [-1.4%, +1.3%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-random/double/host` | 95.3 ms | 88.4 ms | -7.3% | [-16.2%, +3.4%] | - | ~ |  |
| `PointCloudBVH/uniform/closest-outside-random/double/host` | 7.03 ms | 6.98 ms | -0.7% | [-1.6%, +0.3%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/float/host` | 14.2 ms | 13.7 ms | -3.4% | [-8.7%, +1.9%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/float/host` | 118 ms | 118 ms | -0.3% | [-2.1%, +1.7%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/float/host` | 477 ms | 474 ms | -0.5% | [-1.4%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/float/host` | 141 ms | 141 ms | +0.1% | [-0.9%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/float/host` | 803 ms | 808 ms | +0.6% | [-1.3%, +2.6%] | - | ~ |  |
| `PointCloudHashGrid/uniform/build/double/host` | 15.3 ms | 14.9 ms | -2.7% | [-6.3%, +1.2%] | +0.0% | ~ |  |
| `PointCloudHashGrid/uniform/all1nn/double/host` | 121 ms | 120 ms | -0.1% | [-1.0%, +0.7%] | - | ~ |  |
| `PointCloudHashGrid/uniform/all8nn/double/host` | 494 ms | 496 ms | +0.4% | [-1.0%, +1.8%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-random/double/host` | 144 ms | 145 ms | +1.0% | [-0.7%, +2.7%] | - | ~ |  |
| `PointCloudHashGrid/uniform/closest-outside-random/double/host` | 799 ms | 798 ms | -0.2% | [-1.0%, +0.7%] | - | ~ |  |
| `PointCloudBVH/sphere/build/float/host` | 54.6 ms | 55.0 ms | +0.7% | [-0.1%, +1.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/float/host` | 133 ms | 130 ms | -2.1% | [-5.5%, +1.6%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/float/host` | 267 ms | 270 ms | +1.0% | [-0.5%, +2.6%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/float/host` | 150 ms | 149 ms | -0.5% | [-1.7%, +0.6%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/float/host` | 136 ms | 136 ms | +0.1% | [-2.5%, +2.8%] | - | ~ |  |
| `PointCloudBVH/sphere/build/double/host` | 57.3 ms | 57.5 ms | +0.3% | [-1.8%, +2.5%] | +0.0% | ~ |  |
| `PointCloudBVH/sphere/all1nn/double/host` | 142 ms | 144 ms | +1.5% | [-3.8%, +7.0%] | - | ~ |  |
| `PointCloudBVH/sphere/all8nn/double/host` | 299 ms | 298 ms | -0.3% | [-1.8%, +1.3%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-random/double/host` | 163 ms | 165 ms | +0.9% | [-0.7%, +2.5%] | - | ~ |  |
| `PointCloudBVH/sphere/closest-outside-random/double/host` | 147 ms | 147 ms | +0.0% | [-0.3%, +4.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/float/host` | 12.0 ms | 11.7 ms | -2.3% | [-4.5%, +0.0%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/float/host` | 115 ms | 114 ms | -0.4% | [-1.7%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/float/host` | 316 ms | 317 ms | +0.4% | [-1.1%, +1.8%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/float/host` | 155 ms | 155 ms | +0.1% | [-0.5%, +0.6%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/float/host` | 321 ms | 322 ms | +0.2% | [-0.5%, +1.0%] | - | ~ |  |
| `PointCloudHashGrid/sphere/build/double/host` | 13.8 ms | 13.6 ms | -1.8% | [-4.2%, +0.8%] | +0.0% | ~ |  |
| `PointCloudHashGrid/sphere/all1nn/double/host` | 116 ms | 116 ms | -0.2% | [-0.9%, +0.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/all8nn/double/host` | 347 ms | 346 ms | -0.1% | [-1.1%, +0.9%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-random/double/host` | 164 ms | 165 ms | +0.3% | [-0.9%, +1.5%] | - | ~ |  |
| `PointCloudHashGrid/sphere/closest-outside-random/double/host` | 309 ms | 310 ms | +0.2% | [-0.8%, +1.3%] | - | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/float/host` | 35.3 ms | 35.3 ms | +0.2% | [-0.6%, +1.0%] | +0.0% | ~ |  |
| `PointCloudBVHBuild/uniform/rebuild/double/host` | 38.1 ms | 38.2 ms | +0.1% | [-0.9%, +1.2%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/float/host` | 8.28 ms | 8.52 ms | +2.9% | [+0.8%, +5.1%] | +0.0% | ~ |  |
| `PointCloudHashGridBuild/uniform/rebuild/double/host` | 9.55 ms | 8.92 ms | -6.7% | [-12.8%, -0.1%] | +0.0% | faster |  |
| `Profiles/nozzle-turned/signedDistance/float/host` | 65.3 ms | 54.5 ms | -16.6% | [-30.6%, +3.4%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/float/host` | 18.3 ms | 18.3 ms | +0.0% | [-2.0%, +2.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/float/host` | 54.6 ms | 54.4 ms | -0.4% | [-0.8%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/float/host` | 19.9 ms | 20.0 ms | +0.3% | [-0.3%, +1.0%] | - | ~ |  |
| `Profiles/nozzle-turned/signedDistance/double/host` | 59.0 ms | 59.0 ms | -0.1% | [-0.2%, +0.1%] | - | ~ |  |
| `Profiles/nozzle-turned/firstHit/double/host` | 24.8 ms | 24.9 ms | +0.3% | [-0.0%, +0.6%] | - | ~ |  |
| `Profiles/nozzle-extruded/signedDistance/double/host` | 60.0 ms | 60.4 ms | +0.7% | [-0.4%, +1.8%] | - | ~ |  |
| `Profiles/nozzle-extruded/firstHit/double/host` | 21.8 ms | 21.6 ms | -0.8% | [-4.0%, +2.3%] | - | ~ |  |
| `QueryOrder/random/mortonOrder/float/host` | 61.0 ms | 61.3 ms | +0.6% | [+0.1%, +1.2%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/float/host` | 223 ms | 224 ms | +0.3% | [-1.2%, +1.9%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/float/host` | 161 ms | 160 ms | -0.2% | [-0.9%, +0.4%] | +0.0% | ~ | arrived/ordered 1.40x |
| `QueryOrder/random/mortonOrder/double/host` | 62.6 ms | 62.6 ms | +0.0% | [-1.3%, +1.3%] | - | ~ |  |
| `QueryOrder/armadillo/distance-arrived/double/host` | 268 ms | 264 ms | -1.4% | [-5.9%, +3.3%] | +0.0% | ~ |  |
| `QueryOrder/armadillo/distance-ordered/double/host` | 172 ms | 170 ms | -1.1% | [-2.8%, +0.7%] | +0.0% | ~ | arrived/ordered 1.55x |
| `Ray/mesh/firstHit/float/host` | 48.7 ms | 48.4 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ | hand/api 0.95x |
| `Ray/mesh/firstHit-handrolled/float/host` | 45.9 ms | 46.1 ms | +0.3% | [-0.8%, +1.4%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/float/host` | 41.6 ms | 40.4 ms | -2.9% | [-5.9%, +0.3%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/float/host` | 78.6 ms | 79.1 ms | +0.6% | [-2.4%, +3.6%] | +0.0% | ~ | triangles/polygons 0.61x |
| `Ray/mesh-polygons/intersects/float/host` | 65.8 ms | 66.1 ms | +0.5% | [-2.9%, +4.1%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/float/host` | 5.73 ms | 5.24 ms | -8.5% | [-16.1%, +0.7%] | - | ~ | tape/fused 1.44x (was 1.32x) |
| `Ray/csg-tape/firstHit/float/host` | 7.56 ms | 7.53 ms | -0.4% | [-1.4%, +0.6%] | +0.0% | ~ |  |
| `Ray/mesh/firstHit/double/host` | 53.1 ms | 52.9 ms | -0.3% | [-2.4%, +1.7%] | +0.0% | ~ | hand/api 0.99x |
| `Ray/mesh/firstHit-handrolled/double/host` | 51.4 ms | 52.2 ms | +1.5% | [-1.2%, +4.3%] | +0.0% | ~ |  |
| `Ray/mesh/intersects/double/host` | 44.8 ms | 44.7 ms | -0.1% | [-0.8%, +0.6%] | +0.0% | ~ |  |
| `Ray/mesh-polygons/firstHit/double/host` | 89.3 ms | 89.4 ms | +0.2% | [-4.2%, +4.7%] | +0.0% | ~ | triangles/polygons 0.59x |
| `Ray/mesh-polygons/intersects/double/host` | 73.9 ms | 102 ms | +37.7% | [-3.7%, +80.5%] | +0.0% | ~ |  |
| `Ray/csg-fused/firstHit/double/host` | 5.48 ms | 5.51 ms | +0.5% | [-0.7%, +1.8%] | - | ~ | tape/fused 1.44x |
| `Ray/csg-tape/firstHit/double/host` | 7.95 ms | 7.92 ms | -0.4% | [-1.1%, +0.2%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/float/host` | 17.5 ms | 17.6 ms | +0.2% | [-0.0%, +0.5%] | - | ~ | marched/traced 6.74x |
| `RayCSG/scene-fused/firstHit-marched/float/host` | 119 ms | 118 ms | -0.2% | [-0.7%, +0.3%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/float/host` | 21.8 ms | 22.2 ms | +1.6% | [-0.3%, +3.5%] | +0.0% | ~ | marched/traced 6.57x |
| `RayCSG/scene-tape/firstHit-marched/float/host` | 145 ms | 146 ms | +0.5% | [-0.0%, +1.0%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/float/host` | 35.4 ms | 35.2 ms | -0.4% | [-0.8%, -0.0%] | +0.0% | ~ |  |
| `RayCSG/scene-fused/firstHit/double/host` | 18.9 ms | 19.0 ms | +0.8% | [-1.1%, +2.8%] | - | ~ | marched/traced 6.56x |
| `RayCSG/scene-fused/firstHit-marched/double/host` | 125 ms | 125 ms | -0.1% | [-0.2%, -0.1%] | - | ~ |  |
| `RayCSG/scene-tape/firstHit/double/host` | 23.5 ms | 23.3 ms | -1.0% | [-2.6%, +0.7%] | +0.0% | ~ | marched/traced 6.45x |
| `RayCSG/scene-tape/firstHit-marched/double/host` | 151 ms | 150 ms | -0.6% | [-1.4%, +0.1%] | +0.0% | ~ |  |
| `RayCSG/crowd-tape/firstHit/double/host` | 38.0 ms | 38.2 ms | +0.3% | [-1.0%, +1.7%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstHit/float/host` | 48.5 ms | 48.6 ms | +0.2% | [-0.5%, +0.9%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/float/host` | 49.1 ms | 48.5 ms | -1.2% | [-2.6%, +0.3%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/float/host` | 7.58 ms | 7.50 ms | -1.0% | [-1.5%, -0.5%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/float/host` | 6.23 ms | 6.19 ms | -0.7% | [-1.5%, +0.1%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayCrossing/drilled-mesh-tape/firstHit/float/host` | 178 ms | 179 ms | +0.7% | [-0.7%, +2.1%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/float/host` | 157 ms | 158 ms | +0.4% | [-1.3%, +2.2%] | +0.0% | ~ | hit/crossing 1.13x |
| `RayCrossing/smooth-mesh-tape/firstHit/float/host` | 68.7 ms | 70.1 ms | +2.0% | [-0.6%, +4.7%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/float/host` | 56.7 ms | 56.6 ms | -0.2% | [-1.9%, +1.7%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/mesh/firstHit/double/host` | 53.3 ms | 52.8 ms | -0.9% | [-3.2%, +1.4%] | +0.0% | ~ |  |
| `RayCrossing/mesh/firstCrossing/double/host` | 53.4 ms | 53.1 ms | -0.7% | [-1.8%, +0.5%] | +0.0% | ~ | hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit/double/host` | 7.92 ms | 7.82 ms | -1.3% | [-2.5%, -0.1%] | +0.0% | ~ |  |
| `RayCrossing/csg-tape/firstCrossing/double/host` | 6.37 ms | 6.28 ms | -1.4% | [-3.7%, +1.0%] | +0.0% | ~ | hit/crossing 1.24x |
| `RayCrossing/drilled-mesh-tape/firstHit/double/host` | 201 ms | 202 ms | +0.5% | [-1.6%, +2.5%] | +0.0% | ~ |  |
| `RayCrossing/drilled-mesh-tape/firstCrossing/double/host` | 179 ms | 182 ms | +1.5% | [-0.9%, +4.0%] | +0.0% | ~ | hit/crossing 1.11x |
| `RayCrossing/smooth-mesh-tape/firstHit/double/host` | 77.5 ms | 77.9 ms | +0.5% | [-0.9%, +2.0%] | +0.0% | ~ |  |
| `RayCrossing/smooth-mesh-tape/firstCrossing/double/host` | 64.7 ms | 64.5 ms | -0.2% | [-2.7%, +2.3%] | +0.0% | ~ | hit/crossing 1.21x |
| `RayParticles/armadillo-shell-tape/step/float/host` | 11.1 ms | 11.1 ms | +0.2% | [-1.4%, +3.0%] | +0.0% | ~ | marched/traced 5.19x (was 4.69x) |
| `RayParticles/armadillo-shell-tape/step-marched/float/host` | 51.8 ms | 57.6 ms | +11.1% | [-1.1%, +23.4%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/float/host` | 8.01 ms | 8.04 ms | +0.4% | [+0.1%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/float/host` | 1.98 ms | 1.99 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/float/host` | 6.77 ms | 6.78 ms | +0.2% | [-0.3%, +0.7%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-tape/step/double/host` | 15.5 ms | 11.8 ms | -23.7% | [-38.1%, -0.9%] | +0.0% | faster | marched/traced 5.17x (was 3.93x) |
| `RayParticles/armadillo-shell-tape/step-marched/double/host` | 60.9 ms | 61.2 ms | +0.5% | [-2.9%, +3.9%] | +0.0% | ~ |  |
| `RayParticles/armadillo-shell-fused/step/double/host` | 8.65 ms | 8.66 ms | +0.2% | [-0.9%, +1.3%] | +0.0% | ~ |  |
| `RayParticles/armadillo/step/double/host` | 2.04 ms | 2.08 ms | +1.7% | [+0.7%, +2.7%] | +0.0% | ~ |  |
| `RayParticles/box-shell-tape/step/double/host` | 7.09 ms | 7.05 ms | -0.5% | [-1.7%, +0.7%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/float/host` | 238 ms | 238 ms | +0.0% | [-0.9%, +0.9%] | +0.0% | ~ | marched/traced 1.38x |
| `RayShell/armadillo-tape/firstHit-marched/float/host` | 328 ms | 328 ms | -0.1% | [-1.0%, +0.8%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/float/host` | 237 ms | 240 ms | +1.1% | [-1.4%, +3.6%] | +0.0% | ~ |  |
| `RayShell/armadillo-tape/firstHit/double/host` | 252 ms | 250 ms | -0.8% | [-1.3%, -0.2%] | +0.0% | ~ | marched/traced 1.46x |
| `RayShell/armadillo-tape/firstHit-marched/double/host` | 366 ms | 366 ms | -0.2% | [-1.9%, +1.5%] | +0.0% | ~ |  |
| `RayShell/armadillo-fused/firstHit/double/host` | 249 ms | 249 ms | +0.0% | [-0.9%, +1.0%] | +0.0% | ~ |  |
| `Regions/particles/region/float/host` | 7.27 ms | 7.32 ms | +0.7% | [-0.3%, +1.7%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/float/host` | 11.9 ms | 11.9 ms | -0.3% | [-1.2%, +0.7%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/float/host` | 266 ms | 271 ms | +1.6% | [-1.1%, +4.5%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/host` | 12.4 ms | 12.5 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/float/host` | 30.9 ms | 30.8 ms | -0.2% | [-1.2%, +0.8%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/float/host` | 22.2 ms | 22.5 ms | +1.1% | [+0.1%, +2.1%] | +0.0% | ~ | regions/hit 1.37x |
| `Regions/particles/region/double/host` | 7.63 ms | 7.61 ms | -0.3% | [-1.0%, +0.4%] | +0.0% | ~ |  |
| `Regions/particles/regionDistances/double/host` | 12.4 ms | 12.4 ms | +0.4% | [+0.1%, +0.6%] | +0.0% | ~ |  |
| `Regions/particles/regionByRegion/double/host` | 283 ms | 284 ms | +0.3% | [-0.6%, +1.3%] | +0.0% | ~ | one-pass/each 0.04x |
| `Regions/particles/domainLabels/double/host` | 12.9 ms | 12.9 ms | +0.1% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Regions/assembly/firstRegionChange/double/host` | 32.7 ms | 32.6 ms | -0.6% | [-0.8%, -0.3%] | +0.0% | ~ |  |
| `Regions/assembly/firstHit/double/host` | 24.0 ms | 24.0 ms | +0.0% | [-0.4%, +0.5%] | +0.0% | ~ | regions/hit 1.36x |
| `Render/csg/frame/float/host` | 13.2 ms | 13.2 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/float/host` | 13.2 ms | 13.2 ms | +0.2% | [-0.1%, +0.6%] | +0.0% | ~ |  |
| `Render/mesh/frame/float/host` | 19.5 ms | 19.8 ms | +1.1% | [+0.1%, +2.2%] | +0.0% | ~ |  |
| `Render/csg/frame/double/host` | 14.1 ms | 14.3 ms | +1.1% | [+0.0%, +2.2%] | +0.0% | ~ |  |
| `Render/csg/frame-orthographic/double/host` | 14.0 ms | 14.0 ms | +0.2% | [-0.0%, +0.4%] | +0.0% | ~ |  |
| `Render/mesh/frame/double/host` | 20.7 ms | 20.7 ms | +0.2% | [-1.8%, +2.2%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/float/host` | 68.3 ms | 68.3 ms | +0.1% | [-0.2%, +0.3%] | +0.0% | ~ |  |
| `RenderSection/assembly/frame-section/double/host` | 70.5 ms | 71.3 ms | +1.2% | [+0.7%, +1.8%] | +0.0% | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/float/host` | 16.7 ms | 16.7 ms | -0.0% | [-0.1%, +0.1%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/float/host` | 12.0 ms | 12.0 ms | -0.4% | [-0.6%, -0.2%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/float/host` | 3.40 ms | 3.24 ms | -4.7% | [-5.3%, -4.1%] | - | faster |  |
| `ShapeFamilies/hyperboloid/signedDistance/float/host` | 17.0 ms | 17.1 ms | +0.7% | [+0.1%, +1.3%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/host` | 17.4 ms | 17.3 ms | -0.4% | [-0.6%, -0.2%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/float/host` | 10.5 ms | 10.4 ms | -0.1% | [-0.7%, +0.6%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/float/host` | 10.1 ms | 10.1 ms | -0.0% | [-0.3%, +0.2%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/float/host` | 972 µs | 991 µs | +1.9% | [+1.8%, +2.0%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/float/host` | 1.99 ms | 2.00 ms | +0.4% | [-0.7%, +1.6%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/float/host` | 27.1 ms | 27.1 ms | -0.1% | [-0.9%, +0.7%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/float/host` | 5.12 ms | 5.09 ms | -0.7% | [-1.4%, +0.0%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/float/host` | 36.5 ms | 36.4 ms | -0.4% | [-1.3%, +0.5%] | - | ~ |  |
| `ShapeFamilies/icosahedron/signedDistance/double/host` | 16.8 ms | 16.7 ms | -0.2% | [-0.9%, +0.5%] | - | ~ |  |
| `ShapeFamilies/pyramid/signedDistance/double/host` | 12.3 ms | 12.2 ms | -0.6% | [-1.2%, -0.0%] | - | ~ |  |
| `ShapeFamilies/box-frame/signedDistance/double/host` | 3.27 ms | 3.30 ms | +0.6% | [-0.9%, +2.2%] | - | ~ |  |
| `ShapeFamilies/hyperboloid/signedDistance/double/host` | 27.7 ms | 27.6 ms | -0.3% | [-0.7%, +0.0%] | - | ~ |  |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/host` | 29.1 ms | 29.0 ms | -0.2% | [-1.4%, +0.9%] | - | ~ |  |
| `ShapeFamilies/paraboloid/signedDistance/double/host` | 12.7 ms | 12.8 ms | +0.5% | [+0.0%, +0.9%] | - | ~ |  |
| `ShapeFamilies/superellipsoid/signedDistance/double/host` | 16.3 ms | 16.3 ms | -0.0% | [-0.8%, +0.7%] | - | ~ |  |
| `ShapeFamilies/solid-angle/signedDistance/double/host` | 1.16 ms | 1.14 ms | -1.6% | [-3.1%, -0.0%] | - | ~ |  |
| `ShapeFamilies/vesica/signedDistance/double/host` | 2.47 ms | 2.46 ms | -0.2% | [-0.8%, +0.5%] | - | ~ |  |
| `ShapeFamilies/helix/signedDistance/double/host` | 33.7 ms | 33.7 ms | +0.1% | [-0.5%, +0.7%] | - | ~ |  |
| `ShapeFamilies/gyroid/signedDistance/double/host` | 11.0 ms | 10.8 ms | -1.2% | [-1.9%, -0.6%] | - | ~ |  |
| `ShapeFamilies/ray-forms/firstHit/double/host` | 40.4 ms | 40.3 ms | -0.3% | [-1.2%, +0.6%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/float/host` | 33.1 ms | 33.0 ms | -0.2% | [-0.8%, +0.3%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/float/host` | 4.98 ms | 5.00 ms | +0.5% | [-0.8%, +1.7%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/float/host` | 4.18 ms | 4.19 ms | +0.2% | [-0.1%, +0.5%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/float/host` | 17.3 ms | 17.3 ms | +0.1% | [-1.2%, +1.5%] | - | ~ |  |
| `Shapes/tube/signedDistance/float/host` | 4.33 ms | 4.29 ms | -0.9% | [-2.3%, +0.6%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/float/host` | 4.15 ms | 4.11 ms | -0.9% | [-3.6%, +1.8%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/float/host` | 2.25 ms | 2.24 ms | -0.8% | [-1.1%, -0.4%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/float/host` | 1.44 ms | 1.44 ms | +0.2% | [-0.2%, +0.7%] | - | ~ |  |
| `Shapes/wedge/signedDistance/float/host` | 2.08 ms | 2.04 ms | -1.9% | [-3.1%, -0.8%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/float/host` | 25.7 ms | 25.5 ms | -0.7% | [-1.9%, +0.5%] | - | ~ |  |
| `Shapes/ellipsoid/signedDistance/double/host` | 46.7 ms | 46.2 ms | -0.9% | [-1.8%, -0.0%] | - | ~ |  |
| `Shapes/capped-cone/signedDistance/double/host` | 5.39 ms | 5.40 ms | +0.1% | [-0.7%, +0.9%] | - | ~ |  |
| `Shapes/round-cone/signedDistance/double/host` | 4.47 ms | 4.46 ms | -0.2% | [-0.4%, -0.0%] | - | ~ |  |
| `Shapes/polygon-prism/signedDistance/double/host` | 22.4 ms | 22.7 ms | +1.3% | [+0.9%, +1.7%] | - | ~ |  |
| `Shapes/tube/signedDistance/double/host` | 4.58 ms | 4.55 ms | -0.7% | [-2.7%, +1.4%] | - | ~ |  |
| `Shapes/capped-torus/signedDistance/double/host` | 5.31 ms | 5.34 ms | +0.5% | [-2.7%, +3.8%] | - | ~ |  |
| `Shapes/cut-sphere/signedDistance/double/host` | 2.55 ms | 2.56 ms | +0.4% | [-1.9%, +2.9%] | - | ~ |  |
| `Shapes/cut-hollow-sphere/signedDistance/double/host` | 1.80 ms | 1.78 ms | -0.9% | [-1.7%, -0.1%] | - | ~ |  |
| `Shapes/wedge/signedDistance/double/host` | 2.07 ms | 2.06 ms | -0.6% | [-1.1%, -0.1%] | - | ~ |  |
| `Shapes/ray-forms/firstHit/double/host` | 31.3 ms | 30.9 ms | -1.0% | [-1.8%, -0.2%] | - | ~ |  |
| `SphereCloudBVH/polydisperse/build/float/host` | 56.8 ms | 56.4 ms | -0.6% | [-2.1%, +0.8%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/float/host` | 36.0 ms | 36.0 ms | -0.2% | [-0.6%, +0.2%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/float/host` | 91.7 ms | 91.8 ms | +0.0% | [-0.3%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/build/double/host` | 63.4 ms | 63.4 ms | +0.0% | [-0.4%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/rebuild/double/host` | 41.6 ms | 41.4 ms | -0.3% | [-0.5%, -0.1%] | +0.0% | ~ |  |
| `SphereCloudBVH/polydisperse/closest-random/double/host` | 106 ms | 106 ms | -0.5% | [-1.5%, +0.4%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/float/host` | 74.6 ms | 74.5 ms | -0.2% | [-1.0%, +0.7%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/float/host` | 295 ms | 293 ms | -0.6% | [-1.0%, -0.1%] | +0.0% | ~ | tape/fused 1.03x (was 1.00x) |
| `SphereCloudRays/bed-in-box/firstHit/float/host` | 294 ms | 303 ms | +2.9% | [-0.1%, +6.0%] | +0.0% | ~ |  |
| `SphereCloudRays/polydisperse/firstHit/double/host` | 85.4 ms | 85.8 ms | +0.4% | [-0.7%, +1.5%] | +0.0% | ~ |  |
| `SphereCloudRays/bed-in-box-fused/firstHit/double/host` | 340 ms | 341 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | tape/fused 1.01x |
| `SphereCloudRays/bed-in-box/firstHit/double/host` | 343 ms | 343 ms | +0.2% | [-0.2%, +0.6%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/float/host` | 165 ms | 165 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ |  |
| `SphereContacts/polydisperse/force-morton/double/host` | 189 ms | 189 ms | -0.1% | [-0.7%, +0.5%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestSurface/float/host` | 145 ms | 143 ms | -1.3% | [-2.5%, -0.1%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/float/host` | 89.7 ms | 89.4 ms | -0.4% | [-0.5%, -0.3%] | +0.0% | ~ | surface/leaf 1.60x |
| `SurfaceParts/mesh-groups/closestSurface/float/host` | 130 ms | 131 ms | +0.5% | [-0.1%, +1.1%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/float/host` | 72.6 ms | 72.7 ms | +0.0% | [-0.0%, +0.1%] | +0.0% | ~ | surface/leaf 1.80x |
| `SurfaceParts/mesh-groups/firstSurface/float/host` | 61.4 ms | 61.5 ms | +0.2% | [+0.0%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/float/host` | 34.2 ms | 34.5 ms | +0.9% | [+0.5%, +1.3%] | +0.0% | ~ | surface/hit 1.78x |
| `SurfaceParts/boxes/closestSurface/double/host` | 143 ms | 144 ms | +0.9% | [+0.0%, +1.7%] | +0.0% | ~ |  |
| `SurfaceParts/boxes/closestLeaf/double/host` | 90.0 ms | 90.6 ms | +0.7% | [+0.4%, +1.0%] | +0.0% | ~ | surface/leaf 1.59x |
| `SurfaceParts/mesh-groups/closestSurface/double/host` | 143 ms | 143 ms | -0.1% | [-0.6%, +0.4%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/closestLeaf/double/host` | 80.2 ms | 80.3 ms | +0.1% | [-0.4%, +0.6%] | +0.0% | ~ | surface/leaf 1.78x |
| `SurfaceParts/mesh-groups/firstSurface/double/host` | 68.6 ms | 68.0 ms | -0.8% | [-1.1%, -0.6%] | +0.0% | ~ |  |
| `SurfaceParts/mesh-groups/firstHit/double/host` | 39.1 ms | 38.8 ms | -0.9% | [-1.5%, -0.4%] | +0.0% | ~ | surface/hit 1.75x |
| `Tape/csg/signedDistance/float/host` | 12.9 ms | 14.5 ms | +12.6% | [-0.4%, +25.7%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/float/host` | 4.55 ms | 4.87 ms | +7.0% | [-0.2%, +14.3%] | - | ~ |  |
| `Tape/smooth/signedDistance/float/host` | 24.9 ms | 24.8 ms | -0.2% | [-0.5%, +0.2%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/float/host` | 39.8 ms | 39.8 ms | +0.0% | [-0.1%, +0.2%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/float/host` | 1.74 ms | 1.77 ms | +1.6% | [+0.5%, +2.7%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/float/host` | 134 µs | 132 µs | -1.7% | [-5.8%, +2.6%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/float/host` | 30.0 ms | 29.8 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/float/host` | 5.68 ms | 5.65 ms | -0.4% | [-0.6%, -0.3%] | - | ~ |  |
| `Tape/chain16/signedDistance/float/host` | 16.2 ms | 16.2 ms | -0.0% | [-0.7%, +0.7%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/float/host` | 4.63 ms | 4.70 ms | +1.6% | [+0.4%, +2.8%] | - | ~ |  |
| `Tape/csg/signedDistance/double/host` | 13.1 ms | 13.1 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ |  |
| `Tape/csg-handwritten/signedDistance/double/host` | 4.61 ms | 4.55 ms | -1.2% | [-1.3%, -1.0%] | - | ~ |  |
| `Tape/smooth/signedDistance/double/host` | 26.5 ms | 26.2 ms | -0.9% | [-1.3%, -0.4%] | +0.0% | ~ |  |
| `Tape/union64/signedDistance/double/host` | 41.8 ms | 41.8 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `Tape/sphere/signedDistance/double/host` | 1.75 ms | 1.75 ms | -0.1% | [-2.0%, +1.8%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance/double/host` | 278 µs | 268 µs | -3.4% | [-13.1%, +7.6%] | - | ~ |  |
| `Tape/sphere/signedDistance-x16/double/host` | 29.7 ms | 29.8 ms | +0.2% | [-0.5%, +1.0%] | +0.0% | ~ |  |
| `Tape/sphere-handwritten/signedDistance-x16/double/host` | 7.78 ms | 7.72 ms | -0.7% | [-1.0%, -0.5%] | - | ~ |  |
| `Tape/chain16/signedDistance/double/host` | 16.2 ms | 16.1 ms | -0.3% | [-1.1%, +0.5%] | +0.0% | ~ |  |
| `Tape/chain16-handwritten/signedDistance/double/host` | 7.72 ms | 7.76 ms | +0.5% | [-0.0%, +1.0%] | - | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/host` | 41.8 ms | 41.8 ms | -0.1% | [-0.2%, +0.4%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/host` | 217 ms | 217 ms | +0.1% | [-0.1%, +0.3%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/host` | 42.6 ms | 42.5 ms | -0.3% | [-0.9%, +0.3%] | +0.0% | ~ |  |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/host` | 214 ms | 213 ms | -0.6% | [-0.7%, -0.5%] | +0.0% | ~ |  |
| `Weld/particles/region/float/host` | 7.76 ms | 7.74 ms | -0.2% | [-0.6%, +0.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/float/host` | 12.3 ms | 12.4 ms | +0.8% | [+0.5%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/region/float/host` | 410 µs | 408 µs | -0.5% | [-1.3%, +0.4%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/float/host` | 929 µs | 922 µs | -0.8% | [-2.8%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/float/host` | 3.77 ms | 3.84 ms | +1.7% | [+1.3%, +2.2%] | +0.0% | ~ |  |
| `Weld/particles/region/double/host` | 8.32 ms | 8.28 ms | -0.5% | [-3.0%, +2.1%] | +0.0% | ~ |  |
| `Weld/particles/regionDistances/double/host` | 13.0 ms | 13.2 ms | +2.1% | [+1.8%, +2.4%] | +0.0% | ~ |  |
| `Weld/blocks/region/double/host` | 422 µs | 416 µs | -1.3% | [-2.5%, -0.1%] | +0.0% | ~ |  |
| `Weld/blocks/closestSurface/double/host` | 941 µs | 941 µs | +0.0% | [-1.1%, +1.2%] | +0.0% | ~ |  |
| `Weld/blocks/regionChanges/double/host` | 4.04 ms | 4.16 ms | +3.0% | [-0.6%, +6.7%] | +0.0% | ~ |  |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 909.5 s → 917.3 s (+0.9%), the largest peak 1637 MB → 1673 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 10.0 s | 9.8 s | -1.6% | 639 MB | 639 MB | -0.0% | ~ |
| `BVHRefit` | 4.4 s | 4.5 s | +1.4% | 532 MB | 532 MB | +0.0% | ~ |
| `BVHUnion` | 19.9 s | 19.8 s | -0.6% | 975 MB | 974 MB | -0.1% | ~ |
| `BVHUnionMixed` | 7.8 s | 7.9 s | +0.9% | 593 MB | 593 MB | -0.1% | ~ |
| `ClosestPrimitive` | 32.5 s | 32.8 s | +1.0% | 1318 MB | 1318 MB | -0.0% | ~ |
| `ClosestSurface` | 30.9 s | 30.8 s | -0.5% | 1324 MB | 1324 MB | -0.1% | ~ |
| `ConnectedComponents` | 16.9 s | 17.1 s | +1.0% | 915 MB | 915 MB | +0.0% | ~ |
| `Domain` | 19.8 s | 20.3 s | +2.5% | 1041 MB | 1041 MB | +0.0% | ~ |
| `DomainObject` | 17.6 s | 17.9 s | +1.7% | 945 MB | 945 MB | +0.0% | ~ |
| `EBGrid` | 15.2 s | 14.9 s | -2.0% | 830 MB | 830 MB | -0.0% | ~ |
| `Fused` | 26.8 s | 26.8 s | -0.2% | 1294 MB | 1294 MB | -0.0% | ~ |
| `LaunchTuning` | 41.4 s | 42.6 s | +2.7% | 1329 MB | 1329 MB | -0.0% | ~ |
| `Mesh` | 16.1 s | 16.3 s | +1.3% | 834 MB | 834 MB | +0.0% | ~ |
| `MeshCSG` | 44.7 s | 44.3 s | -0.8% | 1354 MB | 1354 MB | -0.1% | ~ |
| `MeshClosestPoint` | 14.6 s | 14.9 s | +2.6% | 832 MB | 832 MB | -0.1% | ~ |
| `MeshIngest` | 7.4 s | 7.4 s | +0.1% | 586 MB | 586 MB | +0.0% | ~ |
| `MeshReconcile` | 7.1 s | 7.5 s | +5.8% | 588 MB | 587 MB | -0.2% | ~ |
| `MeshTape` | 46.5 s | 46.7 s | +0.5% | 1384 MB | 1384 MB | +0.0% | ~ |
| `PointCloud` | 7.6 s | 7.8 s | +1.6% | 586 MB | 585 MB | -0.2% | ~ |
| `PointCloudBVHBuild` | 4.0 s | 4.0 s | +0.3% | 497 MB | 497 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 3.4 s | 3.4 s | -0.3% | 471 MB | 471 MB | +0.2% | ~ |
| `Profiles` | 4.8 s | 5.0 s | +2.2% | 524 MB | 525 MB | +0.1% | ~ |
| `QueryOrder` | 11.6 s | 11.8 s | +2.2% | 756 MB | 757 MB | +0.2% | ~ |
| `Ray` | 39.8 s | 40.2 s | +1.0% | 1339 MB | 1339 MB | +0.1% | ~ |
| `RayCSG` | 36.3 s | 36.7 s | +1.0% | 1270 MB | 1266 MB | -0.3% | ~ |
| `RayCrossing` | 50.0 s | 50.3 s | +0.6% | 1526 MB | 1527 MB | +0.0% | ~ |
| `RayParticles` | 54.3 s | 54.6 s | +0.5% | 1544 MB | 1544 MB | -0.0% | ~ |
| `RayShell` | 42.9 s | 42.6 s | -0.6% | 1320 MB | 1322 MB | +0.1% | ~ |
| `Regions` | 33.0 s | 34.0 s | +3.1% | 1298 MB | 1299 MB | +0.0% | ~ |
| `Render` | 40.2 s | 40.6 s | +1.0% | 1321 MB | 1322 MB | +0.1% | ~ |
| `RenderSection` | 32.8 s | 32.9 s | +0.4% | 1272 MB | 1272 MB | -0.0% | ~ |
| `ShapeFamilies` | 8.9 s | 8.8 s | -2.1% | 584 MB | 584 MB | -0.0% | ~ |
| `Shapes` | 8.7 s | 8.6 s | -0.7% | 585 MB | 585 MB | +0.0% | ~ |
| `SphereCloudBVH` | 5.1 s | 5.0 s | -1.5% | 550 MB | 550 MB | +0.0% | ~ |
| `SphereCloudRays` | 31.5 s | 32.0 s | +1.3% | 1297 MB | 1297 MB | -0.0% | ~ |
| `SphereContacts` | 4.5 s | 4.6 s | +1.6% | 516 MB | 516 MB | +0.0% | ~ |
| `SurfaceParts` | 44.9 s | 46.3 s | +3.2% | 1637 MB | 1673 MB | +2.2% | ~ |
| `Tape` | 18.7 s | 18.7 s | +0.1% | 1007 MB | 1007 MB | +0.0% | ~ |
| `TapeBVHUnion` | 16.7 s | 16.9 s | +1.0% | 887 MB | 888 MB | +0.1% | ~ |
| `Weld` | 30.1 s | 30.5 s | +1.2% | 1281 MB | 1281 MB | +0.0% | ~ |
| **all, in both** | 909.5 s | 917.3 s | +0.9% | 1637 MB | 1673 MB | +2.2% | ~ |


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (6 cases): BVH/mesh-boxes/point-nearest/double/host, ClosestPrimitive/csg/closestPrimitive/float/host, MeshReconcile/armadillo/reconcile-scheduled/double/host, PointCloudBVH/sphere/closest-outside-random/double/host, RayParticles/armadillo-shell-tape/step/float/host, TapeBVHUnion/maps64-bvh/signedDistance/float/host

<!-- END receipt host -->

<!-- BEGIN receipt cuda -->
<!--receipt
version: 3
side: cuda
verdict: green
base: 18394993
base-fingerprint: 70a28a9df2cdfa8e414a003f50b3615160a53dba
head: e31f6c0c
head-fingerprint: 0d0a34e6cc3597def6095f7c76896b5200646082
cases: 458
rounds: 2
reps: 3
date: 2026-12-16
-->

## Device comparison (CUDA): green

**Accepted:** -

`e31f6c0c` against `18394993` (18394993179b788423291f9166426b5a93134574), 2026-12-16.

**VERDICT: no regression (0 major, 0 minor across 458 cases)**

Performance comparison: 0 major, 0 minor, 4 faster, 0 differ, 0 lost, 458 cases

- base: 18394993 (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- head: e31f6c0c (gcc 13.3.0, simd none, gpu CUDA, allocator glibc, heap only, freed memory returned before each repetition)
- CPU: 12th Gen Intel(R) Core(TM) i9-12900K
- Thresholds: minor >= 3%, major >= 10% slower, and outside the 95% bootstrap interval over the runs

| case | base | head | change | 95% interval | pool | verdict | note |
|---|---:|---:|---:|---:|---:|---|---|
| `BVH/mesh-boxes/ray-nearest-morton/float/hostdevice` | 1.60 ms | 1.63 ms | +1.4% | [-0.2%, +3.1%] | - | ~ | device 22.4x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/float/hostdevice` | 3.40 ms | 3.41 ms | +0.1% | [-0.5%, +0.7%] | - | ~ | device 18.6x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/float/hostdevice` | 1.06 ms | 1.06 ms | +0.3% | [-1.5%, +2.2%] | - | ~ | device 19.3x faster than the host |
| `BVH/mesh-boxes/ray-any-random/float/hostdevice` | 2.31 ms | 2.30 ms | -0.7% | [-1.2%, -0.1%] | - | ~ | device 16.6x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/float/hostdevice` | 6.22 ms | 6.19 ms | -0.5% | [-1.5%, +0.5%] | - | ~ | device 7.2x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/float/hostdevice` | 11.8 ms | 11.9 ms | +0.6% | [-1.7%, +2.9%] | - | ~ | device 5.3x faster than the host |
| `BVH/mesh-boxes/ray-nearest-morton/double/hostdevice` | 33.5 ms | 33.6 ms | +0.4% | [-0.3%, +1.0%] | - | ~ | device 1.1x faster than the host |
| `BVH/mesh-boxes/ray-nearest-random/double/hostdevice` | 56.9 ms | 57.0 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.1x faster than the host |
| `BVH/mesh-boxes/ray-any-morton/double/hostdevice` | 20.6 ms | 20.6 ms | +0.2% | [-0.5%, +1.0%] | - | ~ | device 1.0x faster than the host |
| `BVH/mesh-boxes/ray-any-random/double/hostdevice` | 48.1 ms | 47.8 ms | -0.6% | [-0.7%, -0.5%] | - | ~ | device 0.8x faster than the host |
| `BVH/mesh-boxes/point-nearest-morton/double/hostdevice` | 62.0 ms | 61.9 ms | -0.2% | [-1.6%, +1.3%] | - | ~ | device 0.7x faster than the host |
| `BVH/mesh-boxes/point-nearest-random/double/hostdevice` | 108 ms | 110 ms | +1.3% | [-2.5%, +5.2%] | - | ~ | device 0.6x faster than the host |
| `BVHRefit/uniform/refit/float/hostdevice` | 8.30 ms | 8.29 ms | -0.1% | [-4.8%, +4.8%] | +0.0% | ~ | device 4.8x faster than the host |
| `BVHRefit/uniform/refit/double/hostdevice` | 10.0 ms | 9.83 ms | -2.2% | [-4.2%, -0.1%] | +0.0% | ~ | device 8.2x faster than the host |
| `BVHUnion/spheres/query-morton/float/hostdevice` | 388 µs | 386 µs | -0.6% | [-1.1%, -0.2%] | - | ~ | device 15.1x faster than the host |
| `BVHUnion/spheres/query-random/float/hostdevice` | 843 µs | 843 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 10.0x faster than the host |
| `BVHUnion/spheres/query-morton/double/hostdevice` | 4.52 ms | 4.51 ms | -0.2% | [-0.8%, +0.3%] | - | ~ | device 1.3x faster than the host (was 1.3x) |
| `BVHUnion/spheres/query-random/double/hostdevice` | 4.67 ms | 4.68 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 1.9x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/float/hostdevice` | 580 µs | 581 µs | +0.2% | [-0.1%, +0.5%] | - | ~ | device 13.0x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/float/hostdevice` | 1.38 ms | 1.38 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 8.3x faster than the host |
| `BVHUnion/capsules-diagonal/query-morton/double/hostdevice` | 6.76 ms | 6.75 ms | -0.2% | [-0.6%, +0.2%] | - | ~ | device 1.1x faster than the host |
| `BVHUnion/capsules-diagonal/query-random/double/hostdevice` | 7.01 ms | 7.00 ms | -0.3% | [-0.5%, -0.0%] | - | ~ | device 1.7x faster than the host |
| `BVHUnion/cylinders-random/query-morton/float/hostdevice` | 897 µs | 896 µs | -0.0% | [-0.7%, +0.6%] | - | ~ | device 14.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/float/hostdevice` | 2.22 ms | 2.22 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 8.0x faster than the host |
| `BVHUnion/cylinders-random/query-morton/double/hostdevice` | 9.45 ms | 9.45 ms | +0.0% | [-0.3%, +0.3%] | - | ~ | device 1.4x faster than the host |
| `BVHUnion/cylinders-random/query-random/double/hostdevice` | 10.1 ms | 10.1 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/float/hostdevice` | 845 µs | 841 µs | -0.5% | [-0.8%, -0.2%] | - | ~ | device 13.6x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/float/hostdevice` | 2.05 ms | 2.04 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 8.0x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-morton/double/hostdevice` | 9.09 ms | 9.11 ms | +0.2% | [-0.2%, +0.6%] | - | ~ | device 1.3x faster than the host |
| `BVHUnionMixed/spheres-capsules-cylinders/query-random/double/hostdevice` | 9.81 ms | 9.80 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.7x faster than the host |
| `ClosestPrimitive/csg/closestPrimitive/float/hostdevice` | 376 µs | 376 µs | -0.0% | [-0.7%, +0.6%] | - | ~ | device 9.7x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/float/hostdevice` | 1.44 ms | 1.44 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 5.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/float/hostdevice` | 59.2 ms | 59.3 ms | +0.3% | [+0.2%, +0.5%] | - | ~ | device 3.3x faster than the host (was 3.8x) |
| `ClosestPrimitive/csg/closestPrimitive/double/hostdevice` | 1.32 ms | 1.31 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 2.9x faster than the host |
| `ClosestPrimitive/parts/closestPrimitive/double/hostdevice` | 5.44 ms | 5.44 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 1.6x faster than the host |
| `ClosestPrimitive/drilled-mesh/closestPrimitive/double/hostdevice` | 517 ms | 518 ms | +0.1% | [-1.5%, +1.7%] | - | ~ | device 0.4x faster than the host |
| `ClosestSurface/cloud/closestSurface/float/hostdevice` | 19.9 ms | 19.9 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 4.1x faster than the host |
| `ClosestSurface/cloud/closestLeaf/float/hostdevice` | 8.39 ms | 8.39 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 4.7x faster than the host; surface/leaf 2.37x |
| `ClosestSurface/union/closestSurface/float/hostdevice` | 15.6 ms | 15.6 ms | +0.0% | [-0.1%, +0.2%] | - | ~ | device 8.1x faster than the host |
| `ClosestSurface/union/closestLeaf/float/hostdevice` | 6.25 ms | 6.25 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 9.9x faster than the host; surface/leaf 2.50x |
| `ClosestSurface/cloud/closestSurface/double/hostdevice` | 148 ms | 145 ms | -1.9% | [-2.2%, -1.6%] | - | ~ | device 0.5x faster than the host |
| `ClosestSurface/cloud/closestLeaf/double/hostdevice` | 60.0 ms | 60.0 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 0.7x faster than the host; surface/leaf 2.41x |
| `ClosestSurface/union/closestSurface/double/hostdevice` | 71.5 ms | 72.0 ms | +0.7% | [+0.1%, +1.4%] | - | ~ | device 1.7x faster than the host |
| `ClosestSurface/union/closestLeaf/double/hostdevice` | 28.0 ms | 28.0 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.3x faster than the host; surface/leaf 2.57x |
| `Domain/particles/labels/float/hostdevice` | 3.97 ms | 3.99 ms | +0.6% | [-0.2%, +1.4%] | - | ~ | device 3.6x faster than the host |
| `Domain/particles/labelAt/float/hostdevice` | 2.80 ms | 2.80 ms | +0.0% | [-0.5%, +0.5%] | - | ~ | device 2.6x faster than the host |
| `Domain/particles/surfaceGroups/float/hostdevice` | 114 µs | 114 µs | -0.3% | [-0.9%, +0.3%] | - | ~ | device 13.2x faster than the host (was 12.7x) |
| `Domain/particles/labels/double/hostdevice` | 7.43 ms | 7.61 ms | +2.4% | [-0.4%, +5.1%] | - | ~ | device 1.9x faster than the host |
| `Domain/particles/labelAt/double/hostdevice` | 3.66 ms | 3.65 ms | -0.2% | [-0.4%, -0.0%] | - | ~ | device 2.0x faster than the host |
| `Domain/particles/surfaceGroups/double/hostdevice` | 118 µs | 113 µs | -3.6% | [-5.4%, -1.7%] | - | faster | device 13.2x faster than the host (was 12.6x) |
| `DomainObject/partsWhole/labels/float/hostdevice` | 12.5 ms | 12.5 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 3.6x faster than the host |
| `DomainObject/partsWhole/labelAt/float/hostdevice` | 9.02 ms | 9.00 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `DomainObject/partsOwn/labels/float/hostdevice` | 270 µs | 271 µs | +0.3% | [-0.7%, +1.3%] | - | ~ | device 2.5x faster than the host; whole/own 46.18x |
| `DomainObject/partsOwn/labelAt/float/hostdevice` | 167 µs | 167 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 2.2x faster than the host (was 2.1x); whole/own 53.85x |
| `DomainObject/partsWhole/labels/double/hostdevice` | 20.3 ms | 20.3 ms | +0.1% | [-0.4%, +0.5%] | - | ~ | device 2.3x faster than the host (was 2.6x) |
| `DomainObject/partsWhole/labelAt/double/hostdevice` | 12.1 ms | 12.0 ms | -0.7% | [-1.1%, -0.2%] | - | ~ | device 2.4x faster than the host (was 2.5x) |
| `DomainObject/partsOwn/labels/double/hostdevice` | 414 µs | 423 µs | +2.4% | [+0.2%, +4.5%] | - | ~ | device 2.4x faster than the host (was 1.8x); whole/own 47.88x |
| `DomainObject/partsOwn/labelAt/double/hostdevice` | 235 µs | 238 µs | +1.3% | [+0.4%, +2.2%] | - | ~ | device 1.6x faster than the host; whole/own 50.30x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/float/hostdevice` | 10.4 ms | 10.5 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | device 11.0x faster than the host (was 9.9x) |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/float/hostdevice` | 10.4 ms | 10.5 ms | +1.0% | [-0.5%, +2.6%] | +0.0% | ~ | device 10.2x faster than the host (was 9.2x); grid/morton 1.00x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/float/hostdevice` | 17.6 ms | 17.5 ms | -0.7% | [-2.2%, +0.9%] | +0.0% | ~ | device 7.7x faster than the host (was 9.7x); grid/shuffled 0.60x |
| `EBGrid/TriMeshSDF/armadillo/distance-grid/double/hostdevice` | 221 ms | 222 ms | +0.6% | [-0.8%, +2.0%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/TriMeshSDF/armadillo/distance-morton/double/hostdevice` | 164 ms | 163 ms | -0.5% | [-4.2%, +3.4%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.36x |
| `EBGrid/TriMeshSDF/armadillo/distance-shuffled/double/hostdevice` | 288 ms | 286 ms | -0.7% | [-4.7%, +3.5%] | +0.0% | ~ | device 0.4x faster than the host; grid/shuffled 0.78x |
| `EBGrid/MeshSDF/armadillo/distance-grid/float/hostdevice` | 27.1 ms | 26.9 ms | -0.7% | [-1.3%, -0.2%] | +0.0% | ~ | device 5.1x faster than the host (was 4.3x) |
| `EBGrid/MeshSDF/armadillo/distance-morton/float/hostdevice` | 29.1 ms | 29.1 ms | -0.1% | [-1.2%, +1.1%] | +0.0% | ~ | device 3.4x faster than the host; grid/morton 0.92x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/float/hostdevice` | 61.6 ms | 61.3 ms | -0.4% | [-0.6%, -0.2%] | +0.0% | ~ | device 2.6x faster than the host (was 2.4x); grid/shuffled 0.44x |
| `EBGrid/MeshSDF/armadillo/distance-grid/double/hostdevice` | 204 ms | 201 ms | -1.6% | [-2.1%, -1.0%] | +0.0% | ~ | device 0.5x faster than the host |
| `EBGrid/MeshSDF/armadillo/distance-morton/double/hostdevice` | 159 ms | 156 ms | -1.5% | [-2.9%, -0.0%] | +0.0% | ~ | device 0.6x faster than the host; grid/morton 1.28x |
| `EBGrid/MeshSDF/armadillo/distance-shuffled/double/hostdevice` | 251 ms | 250 ms | -0.3% | [-1.7%, +1.0%] | +0.0% | ~ | device 0.6x faster than the host; grid/shuffled 0.80x |
| `Fused/csg/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | +0.0% | [-0.2%, +0.2%] | - | ~ | device 23.2x faster than the host; tape/fused 4.77x |
| `Fused/smooth/signedDistance/float/hostdevice` | 49.8 µs | 49.9 µs | +0.3% | [-0.0%, +0.6%] | - | ~ | device 43.2x faster than the host; tape/fused 7.70x |
| `Fused/chain16/signedDistance/float/hostdevice` | 48.1 µs | 48.0 µs | -0.3% | [-0.6%, +0.0%] | - | ~ | device 9.2x faster than the host (was 9.7x); tape/fused 10.62x |
| `Fused/drilled-mesh/signedDistance/float/hostdevice` | 17.5 ms | 17.3 ms | -1.1% | [-1.9%, -0.4%] | - | ~ | device 6.8x faster than the host; tape/fused 1.81x |
| `Fused/drilled-mesh-tape/signedDistance/float/hostdevice` | 31.3 ms | 31.3 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 4.1x faster than the host (was 3.9x) |
| `Fused/csg/signedDistance/double/hostdevice` | 810 µs | 809 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.5x faster than the host; tape/fused 1.06x |
| `Fused/smooth/signedDistance/double/hostdevice` | 1.55 ms | 1.55 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host; tape/fused 1.12x |
| `Fused/chain16/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.6x faster than the host (was 0.6x); tape/fused 1.01x |
| `Fused/drilled-mesh/signedDistance/double/hostdevice` | 286 ms | 286 ms | -0.1% | [-0.9%, +0.8%] | - | ~ | device 0.4x faster than the host; tape/fused 1.00x |
| `Fused/drilled-mesh-tape/signedDistance/double/hostdevice` | 285 ms | 286 ms | +0.6% | [-0.0%, +1.3%] | - | ~ | device 0.4x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r384/float/hostdevice` | 8.21 ms | 8.25 ms | +0.4% | [+0.2%, +0.7%] | +0.0% | ~ | device 11.8x faster than the host (was 10.7x) |
| `LaunchTuning/mesh/signedDistance-b128-r0/float/hostdevice` | 8.34 ms | 8.30 ms | -0.5% | [-1.4%, +0.4%] | +0.0% | ~ | device 10.6x faster than the host; default/this 0.99x |
| `LaunchTuning/mesh/signedDistance-b128-r768/float/hostdevice` | 8.29 ms | 8.13 ms | -1.9% | [-3.1%, -0.7%] | +0.0% | ~ | device 10.9x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b256-r384/float/hostdevice` | 8.33 ms | 8.23 ms | -1.2% | [-1.8%, -0.6%] | +0.0% | ~ | device 10.8x faster than the host; default/this 1.00x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/float/hostdevice` | 712 µs | 712 µs | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 3.5x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/float/hostdevice` | 1.81 ms | 1.81 ms | +0.0% | [-0.5%, +0.5%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.39x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/float/hostdevice` | 1.07 ms | 1.07 ms | -0.3% | [-0.5%, -0.0%] | +0.0% | ~ | device 2.4x faster than the host; default/this 0.67x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/float/hostdevice` | 837 µs | 837 µs | -0.0% | [-0.4%, +0.3%] | +0.0% | ~ | device 3.0x faster than the host; default/this 0.85x |
| `LaunchTuning/cloud/closestPoint-b128-r384/float/hostdevice` | 732 µs | 728 µs | -0.6% | [-1.1%, -0.2%] | +0.0% | ~ | device 12.2x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/float/hostdevice` | 816 µs | 814 µs | -0.2% | [-0.9%, +0.5%] | +0.0% | ~ | device 10.9x faster than the host; default/this 0.89x |
| `LaunchTuning/cloud/closestPoint-b128-r768/float/hostdevice` | 724 µs | 729 µs | +0.6% | [+0.3%, +0.9%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/float/hostdevice` | 722 µs | 718 µs | -0.6% | [-1.0%, -0.1%] | +0.0% | ~ | device 12.2x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r384/double/hostdevice` | 161 ms | 159 ms | -0.9% | [-2.0%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host |
| `LaunchTuning/mesh/signedDistance-b128-r0/double/hostdevice` | 159 ms | 157 ms | -1.1% | [-3.3%, +1.2%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.01x |
| `LaunchTuning/mesh/signedDistance-b128-r768/double/hostdevice` | 164 ms | 160 ms | -2.6% | [-4.9%, -0.3%] | +0.0% | ~ | device 0.6x faster than the host; default/this 1.00x |
| `LaunchTuning/mesh/signedDistance-b256-r384/double/hostdevice` | 161 ms | 161 ms | -0.1% | [-1.7%, +1.5%] | +0.0% | ~ | device 0.6x faster than the host; default/this 0.99x |
| `LaunchTuning/csg-tape/firstHit-b128-r384/double/hostdevice` | 1.41 ms | 1.40 ms | -0.4% | [-0.6%, -0.1%] | +0.0% | ~ | device 1.9x faster than the host |
| `LaunchTuning/csg-tape/firstHit-b128-r0/double/hostdevice` | 2.84 ms | 2.84 ms | +0.0% | [-0.2%, +0.2%] | +0.0% | ~ | device 1.0x faster than the host; default/this 0.49x |
| `LaunchTuning/csg-tape/firstHit-b128-r768/double/hostdevice` | 1.96 ms | 1.96 ms | -0.1% | [-0.7%, +0.6%] | +0.0% | ~ | device 1.4x faster than the host; default/this 0.71x |
| `LaunchTuning/csg-tape/firstHit-b256-r384/double/hostdevice` | 1.59 ms | 1.59 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | device 1.7x faster than the host; default/this 0.88x |
| `LaunchTuning/cloud/closestPoint-b128-r384/double/hostdevice` | 7.30 ms | 7.25 ms | -0.7% | [-1.1%, -0.4%] | +0.0% | ~ | device 1.3x faster than the host |
| `LaunchTuning/cloud/closestPoint-b128-r0/double/hostdevice` | 7.29 ms | 7.30 ms | +0.1% | [-0.2%, +0.4%] | +0.0% | ~ | device 1.2x faster than the host; default/this 0.99x |
| `LaunchTuning/cloud/closestPoint-b128-r768/double/hostdevice` | 7.22 ms | 7.26 ms | +0.6% | [-0.0%, +1.1%] | +0.0% | ~ | device 1.3x faster than the host; default/this 1.00x |
| `LaunchTuning/cloud/closestPoint-b256-r384/double/hostdevice` | 7.30 ms | 7.26 ms | -0.6% | [-1.1%, -0.1%] | +0.0% | ~ | device 1.2x faster than the host; default/this 1.00x |
| `TriMeshSDF/w4/query-morton/float/hostdevice` | 8.46 ms | 8.48 ms | +0.2% | [-0.6%, +1.1%] | - | ~ | device 11.1x faster than the host |
| `TriMeshSDF/w4/query-random/float/hostdevice` | 16.7 ms | 16.7 ms | -0.2% | [-1.5%, +1.1%] | - | ~ | device 7.1x faster than the host |
| `TriMeshSDF/w4/query-morton/double/hostdevice` | 167 ms | 164 ms | -2.1% | [-3.4%, -0.8%] | - | ~ | device 0.6x faster than the host |
| `TriMeshSDF/w4/query-random/double/hostdevice` | 286 ms | 285 ms | -0.1% | [-2.1%, +1.9%] | - | ~ | device 0.4x faster than the host |
| `MeshSDF/query-morton/float/hostdevice` | 24.6 ms | 24.5 ms | -0.5% | [-1.7%, +0.6%] | - | ~ | device 4.1x faster than the host |
| `MeshSDF/query-random/float/hostdevice` | 59.2 ms | 59.2 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 2.4x faster than the host (was 2.7x) |
| `MeshSDF/query-morton/double/hostdevice` | 158 ms | 158 ms | +0.1% | [-2.0%, +2.2%] | - | ~ | device 0.6x faster than the host |
| `MeshSDF/query-random/double/hostdevice` | 248 ms | 249 ms | +0.5% | [-0.0%, +1.1%] | - | ~ | device 0.6x faster than the host |
| `MeshCSG/union-tape/firstHit-morton/float/hostdevice` | 2.05 ms | 2.07 ms | +0.8% | [+0.0%, +1.6%] | - | ~ | device 5.0x faster than the host |
| `MeshCSG/union-tape/firstHit-random/float/hostdevice` | 3.46 ms | 3.46 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 4.0x faster than the host |
| `MeshCSG/union-tape/frame/float/hostdevice` | 6.42 ms | 6.44 ms | +0.2% | [-0.4%, +0.8%] | - | ~ | device 4.5x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/float/hostdevice` | 64.4 ms | 64.5 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 3.1x faster than the host (was 3.3x) |
| `MeshCSG/smooth-tape/firstHit-random/float/hostdevice` | 94.2 ms | 93.4 ms | -0.8% | [-3.9%, +2.3%] | - | ~ | device 2.3x faster than the host (was 2.4x) |
| `MeshCSG/smooth-tape/frame/float/hostdevice` | 242 ms | 236 ms | -2.3% | [-4.1%, -0.4%] | - | ~ | device 3.6x faster than the host |
| `MeshCSG/smooth-fused/firstHit-morton/float/hostdevice` | 24.6 ms | 24.7 ms | +0.1% | [-0.7%, +0.8%] | - | ~ | device 2.0x faster than the host; tape/fused 2.61x |
| `MeshCSG/smooth-fused/firstHit-random/float/hostdevice` | 27.0 ms | 26.7 ms | -1.0% | [-1.5%, -0.6%] | - | ~ | device 2.2x faster than the host; tape/fused 3.50x |
| `MeshCSG/smooth-fused/frame/float/hostdevice` | 64.7 ms | 65.5 ms | +1.2% | [-0.4%, +2.8%] | - | ~ | device 3.9x faster than the host (was 4.3x); tape/fused 3.61x (was 3.73x) |
| `MeshCSG/union-tape/firstHit-morton/double/hostdevice` | 21.2 ms | 20.8 ms | -1.7% | [-3.7%, +0.3%] | - | ~ | device 0.5x faster than the host |
| `MeshCSG/union-tape/firstHit-random/double/hostdevice` | 39.2 ms | 38.9 ms | -0.8% | [-3.2%, +1.7%] | - | ~ | device 0.4x faster than the host |
| `MeshCSG/union-tape/frame/double/hostdevice` | 43.1 ms | 41.8 ms | -2.9% | [-5.0%, -0.7%] | - | ~ | device 0.7x faster than the host |
| `MeshCSG/smooth-tape/firstHit-morton/double/hostdevice` | 554 ms | 524 ms | -5.5% | [-7.8%, -3.1%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `MeshCSG/smooth-tape/firstHit-random/double/hostdevice` | 854 ms | 846 ms | -1.0% | [-1.3%, -0.7%] | - | ~ | device 0.3x faster than the host |
| `MeshCSG/smooth-tape/frame/double/hostdevice` | 1.95 s | 1.93 s | -0.8% | [-1.1%, -0.5%] | - | ~ | device 0.5x faster than the host (was 0.5x) |
| `MeshCSG/smooth-fused/firstHit-morton/double/hostdevice` | 199 ms | 195 ms | -2.2% | [-2.9%, -1.5%] | - | ~ | device 0.2x faster than the host; tape/fused 2.68x (was 2.78x) |
| `MeshCSG/smooth-fused/firstHit-random/double/hostdevice` | 301 ms | 298 ms | -1.0% | [-3.1%, +1.1%] | - | ~ | device 0.2x faster than the host; tape/fused 2.84x |
| `MeshCSG/smooth-fused/frame/double/hostdevice` | 542 ms | 552 ms | +1.9% | [-6.8%, +11.3%] | - | ~ | device 0.5x faster than the host; tape/fused 3.50x |
| `MeshClosestPoint/tri/closestPoint/float/hostdevice` | 12.2 ms | 12.0 ms | -1.9% | [-2.8%, -1.1%] | - | ~ | device 10.9x faster than the host (was 9.7x) |
| `MeshClosestPoint/mesh/closestPoint/float/hostdevice` | 59.5 ms | 59.6 ms | +0.3% | [-0.0%, +0.5%] | - | ~ | device 2.5x faster than the host |
| `MeshClosestPoint/tri/closestPoint/double/hostdevice` | 258 ms | 263 ms | +2.0% | [-0.0%, +4.0%] | - | ~ | device 0.5x faster than the host |
| `MeshClosestPoint/mesh/closestPoint/double/hostdevice` | 242 ms | 241 ms | -0.1% | [-0.4%, +0.3%] | - | ~ | device 0.7x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/float/hostdevice` | 2.66 ms | 2.66 ms | -0.2% | [-0.4%, +0.1%] | +0.0% | ~ | device 15.5x faster than the host |
| `MeshReconcile/armadillo/reconcile-scheduled/double/hostdevice` | 5.31 ms | 5.31 ms | +0.0% | [-0.1%, +0.1%] | +0.0% | ~ | device 10.2x faster than the host |
| `MeshTape/mesh/firstHit/float/hostdevice` | 1.32 ms | 1.31 ms | -0.2% | [-1.1%, +0.6%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/firstCrossing/float/hostdevice` | 1.31 ms | 1.31 ms | +0.3% | [-0.3%, +0.9%] | - | ~ | device 15.7x faster than the host |
| `MeshTape/mesh/frame/float/hostdevice` | 2.13 ms | 2.15 ms | +1.0% | [+0.2%, +1.8%] | - | ~ | device 7.9x faster than the host |
| `MeshTape/tape/firstHit/float/hostdevice` | 3.52 ms | 3.53 ms | +0.1% | [-0.1%, +0.3%] | - | ~ | device 10.2x faster than the host; mesh/tape 0.37x |
| `MeshTape/tape/firstCrossing/float/hostdevice` | 2.77 ms | 2.77 ms | -0.1% | [-0.3%, +0.2%] | - | ~ | device 7.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/tape/frame/float/hostdevice` | 4.57 ms | 4.57 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 4.8x faster than the host; mesh/tape 0.47x |
| `MeshTape/view/firstHit/float/hostdevice` | 3.78 ms | 3.78 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 9.6x faster than the host; mesh/view 0.35x |
| `MeshTape/view/frame/float/hostdevice` | 5.77 ms | 5.80 ms | +0.5% | [-0.0%, +1.0%] | - | ~ | device 4.1x faster than the host; mesh/view 0.37x |
| `MeshTape/mesh/firstHit/double/hostdevice` | 30.3 ms | 30.2 ms | -0.2% | [-0.9%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/firstCrossing/double/hostdevice` | 30.2 ms | 30.2 ms | -0.2% | [-0.3%, -0.0%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/mesh/frame/double/hostdevice` | 25.7 ms | 25.9 ms | +0.8% | [-1.5%, +3.2%] | - | ~ | device 0.7x faster than the host |
| `MeshTape/tape/firstHit/double/hostdevice` | 43.3 ms | 43.3 ms | +0.0% | [-0.4%, +0.4%] | - | ~ | device 0.8x faster than the host; mesh/tape 0.70x |
| `MeshTape/tape/firstCrossing/double/hostdevice` | 30.5 ms | 30.5 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.99x |
| `MeshTape/tape/frame/double/hostdevice` | 32.9 ms | 33.0 ms | +0.5% | [+0.1%, +1.0%] | - | ~ | device 0.7x faster than the host; mesh/tape 0.78x |
| `MeshTape/view/firstHit/double/hostdevice` | 43.4 ms | 43.3 ms | -0.2% | [-0.2%, -0.1%] | - | ~ | device 0.9x faster than the host; mesh/view 0.70x |
| `MeshTape/view/frame/double/hostdevice` | 36.1 ms | 36.4 ms | +1.0% | [+0.3%, +1.7%] | - | ~ | device 0.7x faster than the host; mesh/view 0.71x |
| `PointCloudBVH/uniform/closest-morton/float/hostdevice` | 677 µs | 678 µs | +0.1% | [-0.3%, +0.4%] | - | ~ | device 11.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/float/hostdevice` | 1.82 ms | 1.82 ms | +0.2% | [+0.0%, +0.3%] | - | ~ | device 5.7x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/float/hostdevice` | 994 µs | 995 µs | +0.1% | [+0.0%, +0.2%] | - | ~ | device 9.4x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/float/hostdevice` | 4.61 ms | 4.60 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 5.5x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/float/hostdevice` | 2.97 ms | 2.97 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/uniform/closest-morton/double/hostdevice` | 7.09 ms | 7.09 ms | -0.0% | [-0.3%, +0.3%] | - | ~ | device 1.1x faster than the host |
| `PointCloudBVH/uniform/closest-random/double/hostdevice` | 7.82 ms | 7.81 ms | -0.1% | [-0.6%, +0.4%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/uniform/neighbor-morton/double/hostdevice` | 13.4 ms | 13.3 ms | -0.1% | [-0.4%, +0.2%] | - | ~ | device 0.8x faster than the host |
| `PointCloudBVH/uniform/neighbors8-morton/double/hostdevice` | 20.9 ms | 20.9 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 1.3x faster than the host |
| `PointCloudBVH/uniform/closest8-morton/double/hostdevice` | 11.9 ms | 11.9 ms | -0.2% | [-0.5%, +0.1%] | - | ~ | device 1.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/float/hostdevice` | 1.49 ms | 1.46 ms | -2.4% | [-3.0%, -1.7%] | - | ~ | device 6.4x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/float/hostdevice` | 3.88 ms | 3.89 ms | +0.2% | [-0.1%, +0.4%] | - | ~ | device 3.3x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/float/hostdevice` | 524 µs | 524 µs | -0.1% | [-0.5%, +0.3%] | - | ~ | device 15.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/float/hostdevice` | 4.56 ms | 4.53 ms | -0.7% | [-1.5%, +0.0%] | - | ~ | device 6.7x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/float/hostdevice` | 4.27 ms | 4.34 ms | +1.6% | [+0.0%, +3.1%] | - | ~ | device 5.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-morton/double/hostdevice` | 8.24 ms | 8.09 ms | -1.8% | [-2.3%, -1.3%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/uniform/closest-random/double/hostdevice` | 15.7 ms | 15.7 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 0.8x faster than the host |
| `PointCloudHashGrid/uniform/neighbor-morton/double/hostdevice` | 4.01 ms | 4.01 ms | +0.1% | [-0.4%, +0.6%] | - | ~ | device 2.1x faster than the host |
| `PointCloudHashGrid/uniform/neighbors8-morton/double/hostdevice` | 17.4 ms | 17.4 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 1.8x faster than the host |
| `PointCloudHashGrid/uniform/closest8-morton/double/hostdevice` | 14.8 ms | 14.8 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 1.5x faster than the host |
| `PointCloudBVH/sphere/closest-morton/float/hostdevice` | 1.58 ms | 1.58 ms | -0.2% | [-0.6%, +0.3%] | - | ~ | device 10.4x faster than the host |
| `PointCloudBVH/sphere/closest-random/float/hostdevice` | 4.60 ms | 4.61 ms | +0.2% | [-0.2%, +0.7%] | - | ~ | device 5.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/float/hostdevice` | 828 µs | 826 µs | -0.3% | [-1.1%, +0.6%] | - | ~ | device 10.6x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/float/hostdevice` | 2.86 ms | 2.86 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 6.9x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/float/hostdevice` | 4.15 ms | 4.16 ms | +0.2% | [-0.3%, +0.7%] | - | ~ | device 5.4x faster than the host |
| `PointCloudBVH/sphere/closest-morton/double/hostdevice` | 16.5 ms | 16.6 ms | +0.7% | [-0.6%, +2.1%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/closest-random/double/hostdevice` | 21.1 ms | 21.1 ms | -0.1% | [-0.4%, +0.1%] | - | ~ | device 1.2x faster than the host |
| `PointCloudBVH/sphere/neighbor-morton/double/hostdevice` | 8.95 ms | 8.92 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 1.0x faster than the host |
| `PointCloudBVH/sphere/neighbors8-morton/double/hostdevice` | 14.6 ms | 14.5 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 1.4x faster than the host |
| `PointCloudBVH/sphere/closest8-morton/double/hostdevice` | 20.0 ms | 20.3 ms | +1.4% | [+0.9%, +1.9%] | - | ~ | device 1.2x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/float/hostdevice` | 2.74 ms | 2.77 ms | +0.9% | [-0.8%, +2.7%] | - | ~ | device 4.5x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/float/hostdevice` | 6.72 ms | 6.74 ms | +0.2% | [+0.0%, +0.5%] | - | ~ | device 2.3x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/float/hostdevice` | 1.38 ms | 1.38 ms | -0.0% | [-0.6%, +0.6%] | - | ~ | device 6.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/float/hostdevice` | 2.72 ms | 2.72 ms | -0.3% | [-0.9%, +0.4%] | - | ~ | device 7.9x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/float/hostdevice` | 6.49 ms | 6.58 ms | +1.3% | [+0.7%, +1.8%] | - | ~ | device 2.9x faster than the host |
| `PointCloudHashGrid/sphere/closest-morton/double/hostdevice` | 33.9 ms | 33.8 ms | -0.3% | [-0.9%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `PointCloudHashGrid/sphere/closest-random/double/hostdevice` | 68.3 ms | 68.6 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.2x faster than the host |
| `PointCloudHashGrid/sphere/neighbor-morton/double/hostdevice` | 18.5 ms | 18.4 ms | -0.6% | [-1.2%, -0.1%] | - | ~ | device 0.5x faster than the host |
| `PointCloudHashGrid/sphere/neighbors8-morton/double/hostdevice` | 20.7 ms | 20.8 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 1.0x faster than the host |
| `PointCloudHashGrid/sphere/closest8-morton/double/hostdevice` | 38.1 ms | 38.2 ms | +0.4% | [-0.3%, +1.2%] | - | ~ | device 0.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/float/hostdevice` | 12.8 ms | 12.7 ms | -0.1% | [-0.2%, +0.1%] | +0.0% | ~ | device 3.7x faster than the host |
| `PointCloudBVHBuild/uniform/rebuild/float/hostdevice` | 9.66 ms | 9.65 ms | -0.2% | [-0.3%, -0.0%] | +0.0% | ~ | device 3.5x faster than the host |
| `PointCloudBVHBuild/uniform/build/double/hostdevice` | 12.8 ms | 12.8 ms | +0.3% | [+0.2%, +0.4%] | +0.0% | ~ | device 3.6x faster than the host (was 3.8x) |
| `PointCloudBVHBuild/uniform/rebuild/double/hostdevice` | 10.2 ms | 10.2 ms | -0.2% | [-0.5%, +0.1%] | +0.0% | ~ | device 3.7x faster than the host |
| `PointCloudHashGridBuild/uniform/build/float/hostdevice` | 3.26 ms | 3.25 ms | -0.2% | [-0.8%, +0.3%] | +0.0% | ~ | device 3.7x faster than the host |
| `PointCloudHashGridBuild/uniform/rebuild/float/hostdevice` | 2.58 ms | 2.58 ms | +0.2% | [-0.2%, +0.7%] | +0.0% | ~ | device 3.5x faster than the host |
| `PointCloudHashGridBuild/uniform/build/double/hostdevice` | 4.59 ms | 4.57 ms | -0.4% | [-0.9%, +0.0%] | +0.0% | ~ | device 2.5x faster than the host |
| `PointCloudHashGridBuild/uniform/rebuild/double/hostdevice` | 3.06 ms | 3.04 ms | -0.7% | [-2.4%, +1.1%] | +0.0% | ~ | device 3.3x faster than the host |
| `Profiles/nozzle-turned/signedDistance/float/hostdevice` | 360 µs | 361 µs | +0.2% | [+0.2%, +0.3%] | - | ~ | device 51.3x faster than the host |
| `Profiles/nozzle-turned/firstHit/float/hostdevice` | 1.64 ms | 1.64 ms | -0.2% | [-0.4%, +0.0%] | - | ~ | device 1.9x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/float/hostdevice` | 418 µs | 418 µs | -0.2% | [-0.3%, -0.1%] | - | ~ | device 46.0x faster than the host |
| `Profiles/nozzle-extruded/firstHit/float/hostdevice` | 646 µs | 646 µs | +0.1% | [-0.0%, +0.2%] | - | ~ | device 5.7x faster than the host |
| `Profiles/nozzle-turned/signedDistance/double/hostdevice` | 11.7 ms | 11.7 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 1.7x faster than the host |
| `Profiles/nozzle-turned/firstHit/double/hostdevice` | 37.5 ms | 37.7 ms | +0.5% | [+0.1%, +1.0%] | - | ~ | device 0.1x faster than the host |
| `Profiles/nozzle-extruded/signedDistance/double/hostdevice` | 13.8 ms | 13.8 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 1.5x faster than the host |
| `Profiles/nozzle-extruded/firstHit/double/hostdevice` | 14.6 ms | 14.6 ms | +0.1% | [-0.3%, +0.6%] | - | ~ | device 0.3x faster than the host |
| `QueryOrder/random/mortonOrder/float/hostdevice` | 16.8 ms | 16.9 ms | +0.2% | [+0.1%, +0.4%] | - | ~ | device 3.5x faster than the host |
| `QueryOrder/armadillo/distance-arrived/float/hostdevice` | 9.26 ms | 9.21 ms | -0.5% | [-0.9%, -0.1%] | +0.0% | ~ | device 4.9x faster than the host |
| `QueryOrder/armadillo/distance-ordered/float/hostdevice` | 7.36 ms | 7.36 ms | +0.0% | [-1.3%, +1.4%] | +0.0% | ~ | device 5.4x faster than the host; arrived/ordered 1.25x |
| `QueryOrder/random/mortonOrder/double/hostdevice` | 17.5 ms | 17.6 ms | +0.1% | [-0.0%, +0.3%] | - | ~ | device 3.4x faster than the host |
| `QueryOrder/armadillo/distance-arrived/double/hostdevice` | 113 ms | 113 ms | +0.6% | [-0.6%, +1.8%] | +0.0% | ~ | device 0.4x faster than the host |
| `QueryOrder/armadillo/distance-ordered/double/hostdevice` | 80.2 ms | 79.3 ms | -1.1% | [-2.0%, -0.1%] | +0.0% | ~ | device 0.5x faster than the host; arrived/ordered 1.43x |
| `Ray/mesh/firstHit-morton/float/hostdevice` | 706 µs | 703 µs | -0.4% | [-1.5%, +0.8%] | - | ~ | device 17.3x faster than the host; hand/api 0.93x |
| `Ray/mesh/firstHit-random/float/hostdevice` | 1.32 ms | 1.31 ms | -0.8% | [-0.9%, -0.6%] | - | ~ | device 15.3x faster than the host; hand/api 0.94x |
| `Ray/mesh/firstHit-handrolled-morton/float/hostdevice` | 653 µs | 655 µs | +0.4% | [-0.8%, +1.6%] | - | ~ | device 17.3x faster than the host (was 18.0x) |
| `Ray/mesh/firstHit-handrolled-random/float/hostdevice` | 1.24 ms | 1.23 ms | -0.5% | [-0.8%, -0.2%] | - | ~ | device 15.2x faster than the host |
| `Ray/mesh/intersects-morton/float/hostdevice` | 638 µs | 634 µs | -0.7% | [-2.1%, +0.8%] | - | ~ | device 15.6x faster than the host |
| `Ray/mesh/intersects-random/float/hostdevice` | 1.15 ms | 1.16 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 14.4x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/float/hostdevice` | 1.19 ms | 1.19 ms | -0.6% | [-0.7%, -0.5%] | - | ~ | device 11.9x faster than the host; triangles/polygons 0.59x |
| `Ray/mesh-polygons/firstHit-random/float/hostdevice` | 2.48 ms | 2.48 ms | +0.0% | [-0.3%, +0.4%] | - | ~ | device 9.6x faster than the host; triangles/polygons 0.53x |
| `Ray/mesh-polygons/intersects-morton/float/hostdevice` | 1.07 ms | 1.07 ms | +0.1% | [-0.5%, +0.6%] | - | ~ | device 11.8x faster than the host |
| `Ray/mesh-polygons/intersects-random/float/hostdevice` | 2.18 ms | 2.18 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 9.8x faster than the host |
| `Ray/csg-fused/firstHit-morton/float/hostdevice` | 595 µs | 609 µs | +2.4% | [-0.5%, +5.3%] | - | ~ | device 2.5x faster than the host; tape/fused 1.17x |
| `Ray/csg-fused/firstHit-random/float/hostdevice` | 727 µs | 697 µs | -4.1% | [-8.7%, +0.6%] | - | ~ | device 2.6x faster than the host (was 2.5x); tape/fused 1.27x (was 1.21x) |
| `Ray/csg-tape/firstHit-morton/float/hostdevice` | 717 µs | 715 µs | -0.3% | [-0.7%, +0.1%] | - | ~ | device 3.5x faster than the host |
| `Ray/csg-tape/firstHit-random/float/hostdevice` | 881 µs | 883 µs | +0.2% | [-0.9%, +1.3%] | - | ~ | device 3.4x faster than the host |
| `Ray/mesh/firstHit-morton/double/hostdevice` | 18.9 ms | 18.7 ms | -1.3% | [-1.7%, -1.0%] | - | ~ | device 0.7x faster than the host; hand/api 0.97x |
| `Ray/mesh/firstHit-random/double/hostdevice` | 30.2 ms | 30.3 ms | +0.5% | [+0.2%, +0.9%] | - | ~ | device 0.7x faster than the host; hand/api 0.96x |
| `Ray/mesh/firstHit-handrolled-morton/double/hostdevice` | 18.0 ms | 18.1 ms | +0.5% | [+0.3%, +0.8%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/firstHit-handrolled-random/double/hostdevice` | 29.2 ms | 29.2 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh/intersects-morton/double/hostdevice` | 15.8 ms | 15.7 ms | -0.6% | [-1.0%, -0.1%] | - | ~ | device 0.6x faster than the host |
| `Ray/mesh/intersects-random/double/hostdevice` | 25.9 ms | 26.0 ms | +0.4% | [-0.0%, +0.8%] | - | ~ | device 0.7x faster than the host |
| `Ray/mesh-polygons/firstHit-morton/double/hostdevice` | 17.3 ms | 17.1 ms | -0.7% | [-0.9%, -0.5%] | - | ~ | device 0.8x faster than the host; triangles/polygons 1.09x |
| `Ray/mesh-polygons/firstHit-random/double/hostdevice` | 25.5 ms | 25.5 ms | -0.1% | [-0.5%, +0.4%] | - | ~ | device 1.0x faster than the host; triangles/polygons 1.19x |
| `Ray/mesh-polygons/intersects-morton/double/hostdevice` | 15.1 ms | 14.9 ms | -0.8% | [-1.5%, -0.2%] | - | ~ | device 0.9x faster than the host |
| `Ray/mesh-polygons/intersects-random/double/hostdevice` | 23.1 ms | 23.1 ms | -0.1% | [-0.6%, +0.5%] | - | ~ | device 1.0x faster than the host |
| `Ray/csg-fused/firstHit-morton/double/hostdevice` | 1.25 ms | 1.25 ms | -0.7% | [-1.2%, -0.2%] | - | ~ | device 1.3x faster than the host; tape/fused 1.13x |
| `Ray/csg-fused/firstHit-random/double/hostdevice` | 2.38 ms | 2.37 ms | -0.6% | [-1.0%, -0.1%] | - | ~ | device 0.8x faster than the host; tape/fused 1.05x |
| `Ray/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 1.9x faster than the host |
| `Ray/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.6% | [-1.1%, -0.2%] | - | ~ | device 1.3x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/float/hostdevice` | 2.54 ms | 2.54 ms | +0.1% | [-0.2%, +0.3%] | - | ~ | device 2.9x faster than the host; marched/traced 3.54x |
| `RayCSG/scene-fused/firstHit-random/float/hostdevice` | 2.99 ms | 3.00 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.7x faster than the host; marched/traced 4.64x |
| `RayCSG/scene-fused/firstHit-marched-morton/float/hostdevice` | 9.04 ms | 8.99 ms | -0.5% | [-0.7%, -0.3%] | - | ~ | device 4.2x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/float/hostdevice` | 13.8 ms | 13.9 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 3.1x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/float/hostdevice` | 2.38 ms | 2.38 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 3.6x faster than the host; marched/traced 12.27x |
| `RayCSG/scene-tape/firstHit-random/float/hostdevice` | 6.03 ms | 6.04 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 2.6x faster than the host; marched/traced 9.02x |
| `RayCSG/scene-tape/firstHit-marched-morton/float/hostdevice` | 29.2 ms | 29.1 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 2.3x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/float/hostdevice` | 54.6 ms | 54.5 ms | -0.2% | [-0.3%, -0.1%] | - | ~ | device 2.1x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/float/hostdevice` | 5.84 ms | 5.82 ms | -0.3% | [-0.7%, +0.1%] | - | ~ | device 2.7x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/float/hostdevice` | 9.77 ms | 9.74 ms | -0.3% | [-0.6%, -0.0%] | - | ~ | device 2.8x faster than the host |
| `RayCSG/scene-fused/firstHit-morton/double/hostdevice` | 6.17 ms | 6.19 ms | +0.4% | [-0.2%, +0.9%] | - | ~ | device 1.2x faster than the host (was 1.2x); marched/traced 26.01x |
| `RayCSG/scene-fused/firstHit-random/double/hostdevice` | 10.5 ms | 10.6 ms | +0.6% | [+0.2%, +1.0%] | - | ~ | device 0.8x faster than the host (was 0.7x); marched/traced 24.37x |
| `RayCSG/scene-fused/firstHit-marched-morton/double/hostdevice` | 159 ms | 161 ms | +1.0% | [-1.3%, +3.3%] | - | ~ | device 0.3x faster than the host |
| `RayCSG/scene-fused/firstHit-marched-random/double/hostdevice` | 259 ms | 258 ms | -0.3% | [-2.5%, +2.1%] | - | ~ | device 0.2x faster than the host |
| `RayCSG/scene-tape/firstHit-morton/double/hostdevice` | 4.97 ms | 4.96 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 1.7x faster than the host; marched/traced 22.08x |
| `RayCSG/scene-tape/firstHit-random/double/hostdevice` | 12.5 ms | 12.6 ms | +0.3% | [+0.1%, +0.6%] | - | ~ | device 1.2x faster than the host; marched/traced 17.33x |
| `RayCSG/scene-tape/firstHit-marched-morton/double/hostdevice` | 111 ms | 110 ms | -1.1% | [-5.0%, +2.9%] | - | ~ | device 0.6x faster than the host |
| `RayCSG/scene-tape/firstHit-marched-random/double/hostdevice` | 218 ms | 218 ms | -0.1% | [-2.8%, +2.7%] | - | ~ | device 0.5x faster than the host |
| `RayCSG/crowd-tape/firstHit-morton/double/hostdevice` | 19.3 ms | 19.3 ms | +0.1% | [-0.9%, +1.0%] | - | ~ | device 0.8x faster than the host |
| `RayCSG/crowd-tape/firstHit-random/double/hostdevice` | 27.0 ms | 27.2 ms | +0.6% | [+0.3%, +0.8%] | - | ~ | device 1.0x faster than the host |
| `RayCrossing/mesh/firstHit-morton/float/hostdevice` | 704 µs | 709 µs | +0.6% | [-0.4%, +1.7%] | - | ~ | device 17.1x faster than the host |
| `RayCrossing/mesh/firstHit-random/float/hostdevice` | 1.33 ms | 1.31 ms | -0.9% | [-1.3%, -0.5%] | - | ~ | device 15.2x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/float/hostdevice` | 704 µs | 703 µs | -0.2% | [-0.7%, +0.4%] | - | ~ | device 17.3x faster than the host; hit/crossing 1.01x |
| `RayCrossing/mesh/firstCrossing-random/float/hostdevice` | 1.32 ms | 1.32 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 15.1x faster than the host; hit/crossing 1.00x |
| `RayCrossing/csg-tape/firstHit-morton/float/hostdevice` | 760 µs | 763 µs | +0.5% | [+0.1%, +0.8%] | - | ~ | device 3.3x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/float/hostdevice` | 900 µs | 899 µs | -0.1% | [-0.3%, +0.1%] | - | ~ | device 3.3x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/float/hostdevice` | 639 µs | 641 µs | +0.3% | [+0.1%, +0.5%] | - | ~ | device 3.1x faster than the host; hit/crossing 1.19x |
| `RayCrossing/csg-tape/firstCrossing-random/float/hostdevice` | 657 µs | 657 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 3.5x faster than the host; hit/crossing 1.37x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/float/hostdevice` | 4.81 ms | 4.80 ms | -0.1% | [-0.3%, +0.1%] | - | ~ | device 10.0x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/float/hostdevice` | 10.4 ms | 10.4 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 6.8x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/float/hostdevice` | 4.20 ms | 4.20 ms | -0.0% | [-0.1%, +0.1%] | - | ~ | device 10.3x faster than the host; hit/crossing 1.14x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/float/hostdevice` | 9.10 ms | 9.11 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 7.7x faster than the host (was 7.4x); hit/crossing 1.14x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/float/hostdevice` | 56.6 ms | 57.1 ms | +0.9% | [+0.4%, +1.5%] | - | ~ | device 3.0x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstHit-random/float/hostdevice` | 83.3 ms | 82.6 ms | -0.9% | [-1.5%, -0.2%] | - | ~ | device 2.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/float/hostdevice` | 48.2 ms | 47.5 ms | -1.4% | [-2.3%, -0.5%] | - | ~ | device 3.1x faster than the host; hit/crossing 1.20x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/float/hostdevice` | 63.4 ms | 63.3 ms | -0.2% | [-0.8%, +0.4%] | - | ~ | device 2.7x faster than the host (was 3.0x); hit/crossing 1.30x |
| `RayCrossing/mesh/firstHit-morton/double/hostdevice` | 18.7 ms | 18.7 ms | -0.3% | [-1.4%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstHit-random/double/hostdevice` | 30.3 ms | 30.1 ms | -0.8% | [-1.2%, -0.4%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/mesh/firstCrossing-morton/double/hostdevice` | 18.7 ms | 18.8 ms | +0.3% | [-0.6%, +1.2%] | - | ~ | device 0.7x faster than the host; hit/crossing 0.99x |
| `RayCrossing/mesh/firstCrossing-random/double/hostdevice` | 30.2 ms | 30.3 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 0.7x faster than the host; hit/crossing 0.99x |
| `RayCrossing/csg-tape/firstHit-morton/double/hostdevice` | 1.41 ms | 1.41 ms | +0.2% | [-0.1%, +0.6%] | - | ~ | device 1.9x faster than the host |
| `RayCrossing/csg-tape/firstHit-random/double/hostdevice` | 2.51 ms | 2.50 ms | -0.2% | [-0.6%, +0.1%] | - | ~ | device 1.2x faster than the host |
| `RayCrossing/csg-tape/firstCrossing-morton/double/hostdevice` | 1.11 ms | 1.11 ms | -0.4% | [-0.6%, -0.2%] | - | ~ | device 1.8x faster than the host; hit/crossing 1.27x |
| `RayCrossing/csg-tape/firstCrossing-random/double/hostdevice` | 1.17 ms | 1.18 ms | +0.8% | [+0.3%, +1.4%] | - | ~ | device 2.0x faster than the host; hit/crossing 2.13x |
| `RayCrossing/drilled-mesh-tape/firstHit-morton/double/hostdevice` | 68.6 ms | 68.4 ms | -0.4% | [-0.5%, -0.2%] | - | ~ | device 0.7x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstHit-random/double/hostdevice` | 131 ms | 129 ms | -1.7% | [-2.6%, -0.7%] | - | ~ | device 0.6x faster than the host |
| `RayCrossing/drilled-mesh-tape/firstCrossing-morton/double/hostdevice` | 62.0 ms | 62.3 ms | +0.5% | [+0.3%, +0.7%] | - | ~ | device 0.7x faster than the host; hit/crossing 1.10x |
| `RayCrossing/drilled-mesh-tape/firstCrossing-random/double/hostdevice` | 119 ms | 116 ms | -2.4% | [-3.9%, -1.0%] | - | ~ | device 0.6x faster than the host; hit/crossing 1.11x |
| `RayCrossing/smooth-mesh-tape/firstHit-morton/double/hostdevice` | 477 ms | 455 ms | -4.6% | [-5.7%, -3.4%] | - | faster | device 0.4x faster than the host (was 0.4x) |
| `RayCrossing/smooth-mesh-tape/firstHit-random/double/hostdevice` | 715 ms | 711 ms | -0.6% | [-1.0%, -0.1%] | - | ~ | device 0.3x faster than the host |
| `RayCrossing/smooth-mesh-tape/firstCrossing-morton/double/hostdevice` | 383 ms | 375 ms | -2.1% | [-7.8%, +3.8%] | - | ~ | device 0.4x faster than the host; hit/crossing 1.21x |
| `RayCrossing/smooth-mesh-tape/firstCrossing-random/double/hostdevice` | 538 ms | 524 ms | -2.5% | [-3.8%, -1.2%] | - | ~ | device 0.3x faster than the host (was 0.3x); hit/crossing 1.36x |
| `RayParticles/armadillo-shell-tape/step-morton/float/hostdevice` | 3.66 ms | 3.57 ms | -2.5% | [-3.9%, -1.1%] | - | ~ | device 1.2x faster than the host; marched/traced 3.36x |
| `RayParticles/armadillo-shell-tape/step-random/float/hostdevice` | 4.77 ms | 4.79 ms | +0.5% | [-0.2%, +1.1%] | - | ~ | device 0.9x faster than the host; marched/traced 5.55x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/float/hostdevice` | 12.0 ms | 12.0 ms | -0.3% | [-0.4%, -0.2%] | - | ~ | device 3.9x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/float/hostdevice` | 26.6 ms | 26.6 ms | -0.0% | [-0.4%, +0.3%] | - | ~ | device 2.0x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/float/hostdevice` | 1.24 ms | 1.25 ms | +0.8% | [-0.0%, +1.6%] | - | ~ | device 2.4x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/float/hostdevice` | 1.85 ms | 1.85 ms | +0.1% | [-0.8%, +1.0%] | - | ~ | device 1.8x faster than the host |
| `RayParticles/armadillo/step-morton/float/hostdevice` | 98.6 µs | 94.7 µs | -4.0% | [-4.7%, -3.3%] | - | faster | device 15.5x faster than the host (was 14.7x) |
| `RayParticles/armadillo/step-random/float/hostdevice` | 154 µs | 153 µs | -0.8% | [-1.2%, -0.3%] | - | ~ | device 10.8x faster than the host |
| `RayParticles/box-shell-tape/step-morton/float/hostdevice` | 825 µs | 826 µs | +0.1% | [-0.0%, +0.3%] | - | ~ | device 2.9x faster than the host |
| `RayParticles/box-shell-tape/step-random/float/hostdevice` | 965 µs | 965 µs | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.6x faster than the host |
| `RayParticles/armadillo-shell-tape/step-morton/double/hostdevice` | 34.2 ms | 35.6 ms | +4.1% | [-1.6%, +10.1%] | - | ~ | device 0.1x faster than the host; marched/traced 3.34x (was 3.54x) |
| `RayParticles/armadillo-shell-tape/step-random/double/hostdevice` | 37.0 ms | 36.4 ms | -1.8% | [-2.7%, -1.0%] | - | ~ | device 0.1x faster than the host; marched/traced 6.43x |
| `RayParticles/armadillo-shell-tape/step-marched-morton/double/hostdevice` | 121 ms | 119 ms | -1.6% | [-2.7%, -0.4%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/armadillo-shell-tape/step-marched-random/double/hostdevice` | 233 ms | 234 ms | +0.3% | [-3.3%, +4.0%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-morton/double/hostdevice` | 16.0 ms | 16.1 ms | +0.8% | [-0.5%, +2.1%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo-shell-fused/step-random/double/hostdevice` | 21.6 ms | 21.7 ms | +0.6% | [+0.4%, +0.7%] | - | ~ | device 0.2x faster than the host |
| `RayParticles/armadillo/step-morton/double/hostdevice` | 1.11 ms | 1.15 ms | +3.6% | [-0.5%, +7.9%] | - | ~ | device 1.3x faster than the host (was 1.3x) |
| `RayParticles/armadillo/step-random/double/hostdevice` | 2.51 ms | 2.49 ms | -0.9% | [-1.3%, -0.6%] | - | ~ | device 0.7x faster than the host |
| `RayParticles/box-shell-tape/step-morton/double/hostdevice` | 6.00 ms | 5.98 ms | -0.3% | [-0.5%, -0.1%] | - | ~ | device 0.4x faster than the host |
| `RayParticles/box-shell-tape/step-random/double/hostdevice` | 6.73 ms | 6.71 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 0.4x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/float/hostdevice` | 23.1 ms | 23.2 ms | +0.5% | [-0.5%, +1.5%] | - | ~ | device 2.2x faster than the host; marched/traced 2.69x |
| `RayShell/armadillo-tape/firstHit-random/float/hostdevice` | 28.4 ms | 28.8 ms | +1.5% | [+0.5%, +2.5%] | - | ~ | device 1.9x faster than the host; marched/traced 3.66x |
| `RayShell/armadillo-tape/firstHit-marched-morton/float/hostdevice` | 62.4 ms | 62.6 ms | +0.3% | [-0.1%, +0.8%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-tape/firstHit-marched-random/float/hostdevice` | 105 ms | 106 ms | +0.1% | [-0.7%, +1.0%] | - | ~ | device 2.5x faster than the host (was 2.3x) |
| `RayShell/armadillo-fused/firstHit-morton/float/hostdevice` | 13.8 ms | 13.8 ms | +0.2% | [-0.6%, +0.9%] | - | ~ | device 3.6x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/float/hostdevice` | 17.4 ms | 17.5 ms | +0.6% | [-0.2%, +1.3%] | - | ~ | device 3.1x faster than the host |
| `RayShell/armadillo-tape/firstHit-morton/double/hostdevice` | 314 ms | 314 ms | -0.2% | [-2.8%, +2.5%] | - | ~ | device 0.2x faster than the host; marched/traced 1.82x (was 1.76x) |
| `RayShell/armadillo-tape/firstHit-random/double/hostdevice` | 344 ms | 349 ms | +1.6% | [-0.3%, +3.5%] | - | ~ | device 0.2x faster than the host; marched/traced 2.85x |
| `RayShell/armadillo-tape/firstHit-marched-morton/double/hostdevice` | 555 ms | 571 ms | +2.9% | [-0.1%, +6.0%] | - | ~ | device 0.4x faster than the host (was 0.4x) |
| `RayShell/armadillo-tape/firstHit-marched-random/double/hostdevice` | 1.01 s | 994 ms | -1.3% | [-2.2%, -0.4%] | - | ~ | device 0.2x faster than the host (was 0.3x) |
| `RayShell/armadillo-fused/firstHit-morton/double/hostdevice` | 189 ms | 189 ms | +0.2% | [-2.8%, +3.3%] | - | ~ | device 0.3x faster than the host |
| `RayShell/armadillo-fused/firstHit-random/double/hostdevice` | 237 ms | 239 ms | +0.9% | [-1.3%, +3.1%] | - | ~ | device 0.2x faster than the host |
| `Regions/particles/region/float/hostdevice` | 2.95 ms | 2.95 ms | -0.2% | [-0.7%, +0.3%] | - | ~ | device 2.6x faster than the host |
| `Regions/particles/regionDistances/float/hostdevice` | 3.61 ms | 3.60 ms | -0.3% | [-0.6%, +0.1%] | - | ~ | device 4.8x faster than the host (was 3.7x) |
| `Regions/particles/regionByRegion/float/hostdevice` | 99.3 ms | 99.9 ms | +0.6% | [-0.5%, +1.8%] | - | ~ | device 2.9x faster than the host; one-pass/each 0.04x |
| `Regions/particles/domainLabels/float/hostdevice` | 3.68 ms | 3.72 ms | +1.2% | [+0.6%, +1.8%] | - | ~ | device 3.6x faster than the host |
| `Regions/assembly/firstRegionChange/float/hostdevice` | 7.57 ms | 7.58 ms | +0.1% | [+0.1%, +0.2%] | - | ~ | device 3.3x faster than the host |
| `Regions/assembly/firstHit/float/hostdevice` | 6.01 ms | 6.01 ms | +0.0% | [-0.2%, +0.2%] | - | ~ | device 2.9x faster than the host; regions/hit 1.26x |
| `Regions/particles/region/double/hostdevice` | 3.79 ms | 3.82 ms | +0.9% | [+0.6%, +1.3%] | - | ~ | device 2.0x faster than the host |
| `Regions/particles/regionDistances/double/hostdevice` | 5.89 ms | 5.86 ms | -0.4% | [-0.7%, -0.1%] | - | ~ | device 2.2x faster than the host |
| `Regions/particles/regionByRegion/double/hostdevice` | 127 ms | 128 ms | +1.2% | [+1.1%, +1.2%] | - | ~ | device 2.3x faster than the host; one-pass/each 0.05x |
| `Regions/particles/domainLabels/double/hostdevice` | 6.00 ms | 5.99 ms | -0.1% | [-1.4%, +1.1%] | - | ~ | device 2.3x faster than the host |
| `Regions/assembly/firstRegionChange/double/hostdevice` | 15.9 ms | 15.9 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.6x faster than the host |
| `Regions/assembly/firstHit/double/hostdevice` | 13.1 ms | 13.1 ms | +0.3% | [-0.2%, +0.8%] | - | ~ | device 1.4x faster than the host; regions/hit 1.21x |
| `Render/csg/frame/float/hostdevice` | 2.57 ms | 2.57 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.8x faster than the host |
| `Render/csg/frame-orthographic/float/hostdevice` | 2.57 ms | 2.57 ms | -0.0% | [-0.7%, +0.7%] | - | ~ | device 2.8x faster than the host |
| `Render/mesh/frame/float/hostdevice` | 2.14 ms | 2.15 ms | +0.8% | [+0.2%, +1.4%] | - | ~ | device 7.8x faster than the host |
| `Render/csg/frame/double/hostdevice` | 5.70 ms | 5.71 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 1.4x faster than the host |
| `Render/csg/frame-orthographic/double/hostdevice` | 5.70 ms | 5.70 ms | +0.1% | [-0.2%, +0.4%] | - | ~ | device 1.4x faster than the host |
| `Render/mesh/frame/double/hostdevice` | 26.0 ms | 25.8 ms | -0.8% | [-2.0%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `RenderSection/assembly/frame-section/float/hostdevice` | 16.8 ms | 16.9 ms | +0.6% | [-0.1%, +1.2%] | - | ~ | device 2.1x faster than the host (was 2.6x) |
| `RenderSection/assembly/frame-section/double/hostdevice` | 35.5 ms | 35.4 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 1.3x faster than the host (was 1.1x) |
| `ShapeFamilies/icosahedron/signedDistance/float/hostdevice` | 394 µs | 394 µs | -0.1% | [-0.3%, +0.2%] | - | ~ | device 16.9x faster than the host (was 17.4x) |
| `ShapeFamilies/pyramid/signedDistance/float/hostdevice` | 207 µs | 207 µs | -0.1% | [-0.2%, +0.1%] | - | ~ | device 22.7x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/float/hostdevice` | 48.0 µs | 48.2 µs | +0.4% | [+0.2%, +0.6%] | - | ~ | device 25.0x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/float/hostdevice` | 271 µs | 270 µs | -0.3% | [-0.6%, -0.1%] | - | ~ | device 18.5x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/float/hostdevice` | 278 µs | 278 µs | -0.2% | [-0.7%, +0.3%] | - | ~ | device 17.7x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/float/hostdevice` | 48.1 µs | 49.0 µs | +1.9% | [+0.2%, +3.5%] | - | ~ | device 64.7x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/float/hostdevice` | 90.6 µs | 91.4 µs | +0.9% | [-0.1%, +1.9%] | - | ~ | device 40.1x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/float/hostdevice` | 47.5 µs | 47.8 µs | +0.5% | [+0.1%, +1.0%] | - | ~ | device 10.0x faster than the host (was 9.7x) |
| `ShapeFamilies/vesica/signedDistance/float/hostdevice` | 48.1 µs | 48.2 µs | +0.2% | [+0.1%, +0.2%] | - | ~ | device 17.0x faster than the host |
| `ShapeFamilies/helix/signedDistance/float/hostdevice` | 297 µs | 297 µs | -0.1% | [-0.2%, +0.0%] | - | ~ | device 31.8x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/float/hostdevice` | 48.1 µs | 47.9 µs | -0.4% | [-0.9%, +0.0%] | - | ~ | device 37.9x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/float/hostdevice` | 2.26 ms | 2.26 ms | +0.3% | [+0.0%, +0.5%] | - | ~ | device 3.7x faster than the host |
| `ShapeFamilies/icosahedron/signedDistance/double/hostdevice` | 8.51 ms | 8.51 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 0.8x faster than the host |
| `ShapeFamilies/pyramid/signedDistance/double/hostdevice` | 4.46 ms | 4.46 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/box-frame/signedDistance/double/hostdevice` | 907 µs | 910 µs | +0.3% | [-0.0%, +0.6%] | - | ~ | device 1.5x faster than the host |
| `ShapeFamilies/hyperboloid/signedDistance/double/hostdevice` | 25.0 ms | 25.0 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/hyperboloid-two-sheets/signedDistance/double/hostdevice` | 25.2 ms | 25.2 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 0.3x faster than the host |
| `ShapeFamilies/paraboloid/signedDistance/double/hostdevice` | 1.77 ms | 1.77 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 2.2x faster than the host |
| `ShapeFamilies/superellipsoid/signedDistance/double/hostdevice` | 5.00 ms | 5.00 ms | +0.0% | [+0.0%, +0.0%] | - | ~ | device 1.1x faster than the host |
| `ShapeFamilies/solid-angle/signedDistance/double/hostdevice` | 380 µs | 380 µs | +0.0% | [-0.0%, +0.0%] | - | ~ | device 1.7x faster than the host (was 1.6x) |
| `ShapeFamilies/vesica/signedDistance/double/hostdevice` | 885 µs | 885 µs | -0.0% | [-0.0%, +0.0%] | - | ~ | device 1.2x faster than the host (was 1.1x) |
| `ShapeFamilies/helix/signedDistance/double/hostdevice` | 14.6 ms | 14.6 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 0.9x faster than the host |
| `ShapeFamilies/gyroid/signedDistance/double/hostdevice` | 1.13 ms | 1.13 ms | -0.1% | [-0.1%, -0.0%] | - | ~ | device 3.5x faster than the host |
| `ShapeFamilies/ray-forms/firstHit/double/hostdevice` | 10.5 ms | 10.4 ms | -0.9% | [-1.0%, -0.8%] | - | ~ | device 0.8x faster than the host |
| `Shapes/ellipsoid/signedDistance/float/hostdevice` | 155 µs | 156 µs | +0.3% | [+0.2%, +0.3%] | - | ~ | device 33.4x faster than the host |
| `Shapes/capped-cone/signedDistance/float/hostdevice` | 47.5 µs | 47.5 µs | +0.0% | [-0.1%, +0.2%] | - | ~ | device 19.9x faster than the host (was 18.2x) |
| `Shapes/round-cone/signedDistance/float/hostdevice` | 47.9 µs | 47.9 µs | +0.1% | [-0.6%, +0.7%] | - | ~ | device 15.2x faster than the host |
| `Shapes/polygon-prism/signedDistance/float/hostdevice` | 48.2 µs | 48.1 µs | -0.3% | [-0.5%, +0.0%] | - | ~ | device 65.0x faster than the host |
| `Shapes/tube/signedDistance/float/hostdevice` | 47.9 µs | 47.6 µs | -0.5% | [-1.0%, -0.1%] | - | ~ | device 16.4x faster than the host (was 15.5x) |
| `Shapes/capped-torus/signedDistance/float/hostdevice` | 47.9 µs | 47.8 µs | -0.1% | [-0.3%, +0.0%] | - | ~ | device 17.1x faster than the host |
| `Shapes/cut-sphere/signedDistance/float/hostdevice` | 47.8 µs | 47.7 µs | -0.2% | [-0.4%, +0.0%] | - | ~ | device 9.7x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/float/hostdevice` | 47.6 µs | 47.7 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 7.8x faster than the host (was 7.1x) |
| `Shapes/wedge/signedDistance/float/hostdevice` | 47.5 µs | 47.4 µs | -0.2% | [-0.5%, -0.0%] | - | ~ | device 9.2x faster than the host |
| `Shapes/ray-forms/firstHit/float/hostdevice` | 560 µs | 560 µs | -0.0% | [-0.1%, +0.1%] | - | ~ | device 8.1x faster than the host |
| `Shapes/ellipsoid/signedDistance/double/hostdevice` | 7.23 ms | 7.23 ms | +0.0% | [-0.0%, +0.1%] | - | ~ | device 1.0x faster than the host |
| `Shapes/capped-cone/signedDistance/double/hostdevice` | 492 µs | 492 µs | -0.0% | [-0.0%, -0.0%] | - | ~ | device 2.0x faster than the host |
| `Shapes/round-cone/signedDistance/double/hostdevice` | 421 µs | 421 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.9x faster than the host |
| `Shapes/polygon-prism/signedDistance/double/hostdevice` | 1.69 ms | 1.69 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 2.4x faster than the host |
| `Shapes/tube/signedDistance/double/hostdevice` | 358 µs | 358 µs | -0.0% | [-0.1%, -0.0%] | - | ~ | device 2.3x faster than the host |
| `Shapes/capped-torus/signedDistance/double/hostdevice` | 669 µs | 669 µs | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.6x faster than the host |
| `Shapes/cut-sphere/signedDistance/double/hostdevice` | 414 µs | 413 µs | -0.1% | [-0.1%, -0.0%] | - | ~ | device 1.3x faster than the host |
| `Shapes/cut-hollow-sphere/signedDistance/double/hostdevice` | 339 µs | 339 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 1.3x faster than the host (was 1.4x) |
| `Shapes/wedge/signedDistance/double/hostdevice` | 154 µs | 154 µs | +0.1% | [+0.0%, +0.1%] | - | ~ | device 2.7x faster than the host (was 2.9x) |
| `Shapes/ray-forms/firstHit/double/hostdevice` | 8.01 ms | 8.02 ms | +0.1% | [-0.4%, +0.7%] | - | ~ | device 0.7x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/float/hostdevice` | 882 µs | 886 µs | +0.4% | [-0.0%, +0.9%] | +0.0% | ~ | device 10.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/float/hostdevice` | 2.65 ms | 2.65 ms | +0.1% | [-0.3%, +0.4%] | +0.0% | ~ | device 4.8x faster than the host |
| `SphereCloudBVH/polydisperse/build/float/hostdevice` | 13.5 ms | 13.5 ms | +0.1% | [-0.0%, +0.2%] | +0.0% | ~ | device 3.6x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/float/hostdevice` | 10.2 ms | 10.2 ms | +0.1% | [-0.2%, +0.5%] | +0.0% | ~ | device 3.5x faster than the host |
| `SphereCloudBVH/polydisperse/closest-morton/double/hostdevice` | 13.1 ms | 13.1 ms | -0.4% | [-1.2%, +0.4%] | +0.0% | ~ | device 0.8x faster than the host |
| `SphereCloudBVH/polydisperse/closest-random/double/hostdevice` | 14.3 ms | 14.4 ms | +0.5% | [+0.1%, +0.9%] | +0.0% | ~ | device 1.0x faster than the host |
| `SphereCloudBVH/polydisperse/build/double/hostdevice` | 13.9 ms | 13.9 ms | -0.1% | [-0.2%, +0.0%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudBVH/polydisperse/rebuild/double/hostdevice` | 11.0 ms | 11.0 ms | -0.0% | [-0.3%, +0.3%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-morton/float/hostdevice` | 3.00 ms | 3.02 ms | +0.4% | [+0.4%, +0.4%] | +0.0% | ~ | device 7.2x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/float/hostdevice` | 4.76 ms | 4.78 ms | +0.3% | [-0.1%, +0.7%] | +0.0% | ~ | device 5.1x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/float/hostdevice` | 16.8 ms | 16.8 ms | -0.2% | [-0.4%, -0.1%] | +0.0% | ~ | device 5.1x faster than the host; tape/fused 1.38x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/float/hostdevice` | 24.2 ms | 24.2 ms | +0.3% | [+0.0%, +0.5%] | +0.0% | ~ | device 3.8x faster than the host; tape/fused 1.27x |
| `SphereCloudRays/bed-in-box/firstHit-morton/float/hostdevice` | 23.1 ms | 23.1 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ | device 3.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/float/hostdevice` | 30.7 ms | 30.7 ms | -0.0% | [-0.1%, +0.0%] | +0.0% | ~ | device 3.3x faster than the host (was 3.0x) |
| `SphereCloudRays/polydisperse/firstHit-morton/double/hostdevice` | 44.0 ms | 44.2 ms | +0.3% | [-0.1%, +0.6%] | +0.0% | ~ | device 0.5x faster than the host |
| `SphereCloudRays/polydisperse/firstHit-random/double/hostdevice` | 45.7 ms | 45.5 ms | -0.5% | [-1.2%, +0.3%] | +0.0% | ~ | device 0.6x faster than the host |
| `SphereCloudRays/bed-in-box-fused/firstHit-morton/double/hostdevice` | 122 ms | 124 ms | +1.9% | [-0.5%, +4.3%] | +0.0% | ~ | device 0.7x faster than the host; tape/fused 1.05x |
| `SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice` | 126 ms | 127 ms | +0.3% | [-3.1%, +3.4%] | +0.0% | ~ | device 0.8x faster than the host; tape/fused 1.06x |
| `SphereCloudRays/bed-in-box/firstHit-morton/double/hostdevice` | 126 ms | 130 ms | +2.9% | [+2.5%, +3.2%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereCloudRays/bed-in-box/firstHit-random/double/hostdevice` | 135 ms | 134 ms | -0.1% | [-2.2%, +2.0%] | +0.0% | ~ | device 0.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/float/hostdevice` | 1.59 ms | 1.59 ms | -0.1% | [-0.5%, +0.3%] | +0.0% | ~ | device 10.7x faster than the host |
| `SphereContacts/polydisperse/force-morton/double/hostdevice` | 31.1 ms | 31.1 ms | -0.1% | [-0.3%, +0.0%] | +0.0% | ~ | device 0.6x faster than the host |
| `SurfaceParts/boxes/closestSurface/float/hostdevice` | 9.29 ms | 9.29 ms | +0.0% | [+0.0%, +0.1%] | - | ~ | device 12.8x faster than the host |
| `SurfaceParts/boxes/closestLeaf/float/hostdevice` | 5.91 ms | 5.90 ms | -0.1% | [-0.1%, +0.0%] | - | ~ | device 10.5x faster than the host (was 9.9x); surface/leaf 1.57x |
| `SurfaceParts/mesh-groups/closestSurface/float/hostdevice` | 96.5 ms | 97.0 ms | +0.5% | [-0.1%, +1.1%] | - | ~ | device 3.6x faster than the host (was 3.9x) |
| `SurfaceParts/mesh-groups/closestLeaf/float/hostdevice` | 62.8 ms | 62.8 ms | -0.0% | [-0.2%, +0.2%] | - | ~ | device 3.2x faster than the host; surface/leaf 1.55x |
| `SurfaceParts/mesh-groups/firstSurface/float/hostdevice` | 29.7 ms | 29.8 ms | +0.2% | [-0.0%, +0.4%] | - | ~ | device 5.2x faster than the host (was 6.2x) |
| `SurfaceParts/mesh-groups/firstHit/float/hostdevice` | 9.99 ms | 10.00 ms | +0.1% | [+0.0%, +0.2%] | - | ~ | device 7.3x faster than the host (was 7.8x); surface/hit 2.98x |
| `SurfaceParts/boxes/closestSurface/double/hostdevice` | 59.0 ms | 59.0 ms | +0.1% | [-0.0%, +0.1%] | - | ~ | device 2.0x faster than the host (was 1.8x) |
| `SurfaceParts/boxes/closestLeaf/double/hostdevice` | 38.9 ms | 38.9 ms | +0.1% | [-0.0%, +0.2%] | - | ~ | device 1.5x faster than the host; surface/leaf 1.52x |
| `SurfaceParts/mesh-groups/closestSurface/double/hostdevice` | 785 ms | 785 ms | -0.0% | [-1.0%, +1.0%] | - | ~ | device 0.4x faster than the host (was 0.5x) |
| `SurfaceParts/mesh-groups/closestLeaf/double/hostdevice` | 531 ms | 526 ms | -0.8% | [-1.2%, -0.3%] | - | ~ | device 0.4x faster than the host; surface/leaf 1.49x |
| `SurfaceParts/mesh-groups/firstSurface/double/hostdevice` | 314 ms | 316 ms | +0.8% | [-1.3%, +3.0%] | - | ~ | device 0.5x faster than the host |
| `SurfaceParts/mesh-groups/firstHit/double/hostdevice` | 127 ms | 129 ms | +1.8% | [+0.5%, +3.1%] | - | ~ | device 0.6x faster than the host; surface/hit 2.45x |
| `Tape/csg/signedDistance/float/hostdevice` | 228 µs | 229 µs | +0.4% | [+0.2%, +0.6%] | - | ~ | device 10.7x faster than the host |
| `Tape/csg-handwritten/signedDistance/float/hostdevice` | 48.0 µs | 48.0 µs | +0.1% | [-0.4%, +0.7%] | - | ~ | device 23.0x faster than the host (was 23.8x) |
| `Tape/smooth/signedDistance/float/hostdevice` | 384 µs | 384 µs | +0.2% | [-0.1%, +0.4%] | - | ~ | device 11.8x faster than the host |
| `Tape/union64/signedDistance/float/hostdevice` | 1.55 ms | 1.55 ms | -0.1% | [-0.5%, +0.3%] | - | ~ | device 9.1x faster than the host |
| `Tape/sphere/signedDistance/float/hostdevice` | 75.2 µs | 75.5 µs | +0.3% | [+0.0%, +0.5%] | - | ~ | device 6.9x faster than the host (was 7.4x) |
| `Tape/sphere-handwritten/signedDistance/float/hostdevice` | 47.5 µs | 47.5 µs | -0.0% | [-0.4%, +0.3%] | - | ~ | device 4.6x faster than the host (was 4.8x) |
| `Tape/sphere/signedDistance-x16/float/hostdevice` | 655 µs | 660 µs | +0.8% | [-0.0%, +1.6%] | - | ~ | device 10.3x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/float/hostdevice` | 133 µs | 133 µs | +0.0% | [-0.0%, +0.1%] | - | ~ | device 11.9x faster than the host (was 12.2x) |
| `Tape/chain16/signedDistance/float/hostdevice` | 509 µs | 509 µs | +0.0% | [-0.3%, +0.4%] | - | ~ | device 7.1x faster than the host |
| `Tape/chain16-handwritten/signedDistance/float/hostdevice` | 48.5 µs | 48.4 µs | -0.2% | [-0.7%, +0.2%] | - | ~ | device 26.1x faster than the host |
| `Tape/csg/signedDistance/double/hostdevice` | 858 µs | 860 µs | +0.1% | [+0.0%, +0.3%] | - | ~ | device 3.1x faster than the host |
| `Tape/csg-handwritten/signedDistance/double/hostdevice` | 811 µs | 810 µs | -0.1% | [-0.2%, -0.0%] | - | ~ | device 1.5x faster than the host |
| `Tape/smooth/signedDistance/double/hostdevice` | 1.74 ms | 1.74 ms | +0.1% | [+0.1%, +0.1%] | - | ~ | device 2.8x faster than the host (was 2.9x) |
| `Tape/union64/signedDistance/double/hostdevice` | 6.64 ms | 6.64 ms | -0.0% | [-0.2%, +0.1%] | - | ~ | device 2.0x faster than the host |
| `Tape/sphere/signedDistance/double/hostdevice` | 192 µs | 192 µs | -0.0% | [-0.2%, +0.2%] | - | ~ | device 2.7x faster than the host |
| `Tape/sphere-handwritten/signedDistance/double/hostdevice` | 163 µs | 163 µs | +0.0% | [-0.1%, +0.1%] | - | ~ | device 1.8x faster than the host (was 1.9x) |
| `Tape/sphere/signedDistance-x16/double/hostdevice` | 2.78 ms | 2.78 ms | -0.0% | [-0.1%, -0.0%] | - | ~ | device 2.4x faster than the host |
| `Tape/sphere-handwritten/signedDistance-x16/double/hostdevice` | 2.50 ms | 2.50 ms | +0.0% | [-0.0%, +0.0%] | - | ~ | device 0.8x faster than the host |
| `Tape/chain16/signedDistance/double/hostdevice` | 2.12 ms | 2.12 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.7x faster than the host |
| `Tape/chain16-handwritten/signedDistance/double/hostdevice` | 2.10 ms | 2.10 ms | -0.0% | [-0.0%, -0.0%] | - | ~ | device 1.0x faster than the host |
| `TapeBVHUnion/maps64-bvh/signedDistance/float/hostdevice` | 1.59 ms | 1.59 ms | -0.2% | [-0.4%, -0.1%] | - | ~ | device 8.2x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/float/hostdevice` | 3.81 ms | 3.81 ms | -0.0% | [-0.1%, +0.0%] | - | ~ | device 10.7x faster than the host (was 13.1x) |
| `TapeBVHUnion/maps64-bvh/signedDistance/double/hostdevice` | 6.52 ms | 6.51 ms | -0.1% | [-0.2%, +0.0%] | - | ~ | device 2.0x faster than the host |
| `TapeBVHUnion/maps64-as-written/signedDistance/double/hostdevice` | 17.8 ms | 17.8 ms | -0.0% | [-0.0%, +0.0%] | - | ~ | device 2.4x faster than the host |
| `Weld/particles/region/float/hostdevice` | 3.73 ms | 3.72 ms | -0.4% | [-1.1%, +0.3%] | - | ~ | device 2.2x faster than the host |
| `Weld/particles/regionDistances/float/hostdevice` | 4.45 ms | 4.39 ms | -1.3% | [-2.4%, -0.2%] | - | ~ | device 3.2x faster than the host |
| `Weld/blocks/region/float/hostdevice` | 209 µs | 208 µs | -0.4% | [-0.9%, -0.0%] | - | ~ | device 1.9x faster than the host |
| `Weld/blocks/closestSurface/float/hostdevice` | 812 µs | 815 µs | +0.3% | [-0.0%, +0.7%] | - | ~ | device 1.1x faster than the host |
| `Weld/blocks/regionChanges/float/hostdevice` | 2.32 ms | 2.32 ms | -0.1% | [-0.1%, -0.1%] | - | ~ | device 1.7x faster than the host |
| `Weld/particles/region/double/hostdevice` | 5.44 ms | 5.44 ms | +0.1% | [-0.1%, +0.4%] | - | ~ | device 1.5x faster than the host |
| `Weld/particles/regionDistances/double/hostdevice` | 6.98 ms | 6.96 ms | -0.3% | [-1.1%, +0.5%] | - | ~ | device 2.0x faster than the host |
| `Weld/blocks/region/double/hostdevice` | 267 µs | 267 µs | -0.0% | [-0.8%, +0.8%] | - | ~ | device 1.5x faster than the host (was 1.6x) |
| `Weld/blocks/closestSurface/double/hostdevice` | 1.19 ms | 1.19 ms | +0.2% | [-0.1%, +0.5%] | - | ~ | device 0.7x faster than the host |
| `Weld/blocks/regionChanges/double/hostdevice` | 3.48 ms | 3.48 ms | +0.1% | [-0.1%, +0.2%] | - | ~ | device 1.2x faster than the host |

### Build costs: Probe builds (Release)

Machine: 16 cores, 24 hardware threads, 63 GB. Compiled on hardware threads 0,2,4,6,8,10,12,14 (one per fast core), 8 at a time.

Reported, not judged: these flags do not enter the verdict. CPU time of each compile (user and system, every process the compiler ran) and its peak memory; minor at 10% more, MAJOR at 25% (and at least 2 s or 100 MB). Total CPU 6045.7 s → 6037.8 s (-0.1%), the largest peak 6248 MB → 6248 MB; 0 unit(s) flagged.

| unit | CPU base | CPU head | change | peak base | peak head | change | flag |
|---|---:|---:|---:|---:|---:|---:|---|
| `BVH` | 13.9 s | 13.9 s | -0.3% | 658 MB | 660 MB | +0.2% | ~ |
| `BVHRefit` | 7.5 s | 7.5 s | +0.2% | 566 MB | 567 MB | +0.1% | ~ |
| `BVHUnion` | 26.2 s | 26.2 s | +0.3% | 1081 MB | 1083 MB | +0.2% | ~ |
| `BVHUnionMixed` | 11.8 s | 11.7 s | -0.3% | 677 MB | 677 MB | +0.1% | ~ |
| `ClosestPrimitive` | 112.5 s | 113.0 s | +0.5% | 1527 MB | 1528 MB | +0.0% | ~ |
| `ClosestSurface` | 145.1 s | 146.4 s | +0.9% | 1415 MB | 1416 MB | +0.1% | ~ |
| `ConnectedComponents` | 22.8 s | 22.5 s | -1.0% | 1083 MB | 1085 MB | +0.2% | ~ |
| `Domain` | 57.0 s | 56.4 s | -1.1% | 1131 MB | 1133 MB | +0.1% | ~ |
| `DomainObject` | 54.5 s | 55.0 s | +1.0% | 1092 MB | 1093 MB | +0.1% | ~ |
| `EBGrid` | 20.9 s | 20.8 s | -0.5% | 806 MB | 807 MB | +0.1% | ~ |
| `Fused` | 55.1 s | 54.8 s | -0.5% | 1312 MB | 1313 MB | +0.0% | ~ |
| `LaunchTuning` | 525.0 s | 523.6 s | -0.2% | 3564 MB | 3564 MB | -0.0% | ~ |
| `Mesh` | 22.5 s | 22.8 s | +1.3% | 864 MB | 865 MB | +0.1% | ~ |
| `MeshCSG` | 415.4 s | 408.9 s | -1.6% | 5407 MB | 5406 MB | -0.0% | ~ |
| `MeshClosestPoint` | 20.2 s | 19.9 s | -1.7% | 816 MB | 816 MB | +0.1% | ~ |
| `MeshIngest` | 11.4 s | 11.1 s | -1.9% | 591 MB | 591 MB | +0.1% | ~ |
| `MeshReconcile` | 11.1 s | 11.3 s | +1.6% | 568 MB | 568 MB | +0.1% | ~ |
| `MeshTape` | 788.0 s | 789.3 s | +0.2% | 6248 MB | 6248 MB | -0.0% | ~ |
| `PointCloud` | 13.4 s | 13.4 s | +0.3% | 620 MB | 621 MB | +0.2% | ~ |
| `PointCloudBVHBuild` | 7.8 s | 7.8 s | -0.1% | 566 MB | 567 MB | +0.1% | ~ |
| `PointCloudHashGridBuild` | 6.9 s | 7.1 s | +2.9% | 566 MB | 567 MB | +0.1% | ~ |
| `Profiles` | 11.5 s | 11.6 s | +0.8% | 566 MB | 567 MB | +0.1% | ~ |
| `QueryOrder` | 16.8 s | 16.8 s | +0.1% | 747 MB | 748 MB | +0.1% | ~ |
| `Ray` | 189.2 s | 190.1 s | +0.5% | 3428 MB | 3428 MB | +0.0% | ~ |
| `RayCSG` | 218.4 s | 217.5 s | -0.4% | 3750 MB | 3750 MB | +0.0% | ~ |
| `RayCrossing` | 452.9 s | 451.7 s | -0.3% | 3732 MB | 3732 MB | -0.0% | ~ |
| `RayParticles` | 572.7 s | 570.3 s | -0.4% | 5344 MB | 5344 MB | +0.0% | ~ |
| `RayShell` | 349.8 s | 351.5 s | +0.5% | 5095 MB | 5094 MB | -0.0% | ~ |
| `Regions` | 365.7 s | 365.4 s | -0.1% | 3912 MB | 3912 MB | -0.0% | ~ |
| `Render` | 270.0 s | 269.7 s | -0.1% | 5382 MB | 5381 MB | -0.0% | ~ |
| `RenderSection` | 295.4 s | 296.3 s | +0.3% | 5962 MB | 5962 MB | -0.0% | ~ |
| `ShapeFamilies` | 24.3 s | 23.9 s | -1.7% | 628 MB | 629 MB | +0.1% | ~ |
| `Shapes` | 24.4 s | 24.5 s | +0.2% | 641 MB | 642 MB | +0.1% | ~ |
| `SphereCloudBVH` | 9.3 s | 9.4 s | +0.8% | 567 MB | 567 MB | +0.0% | ~ |
| `SphereCloudRays` | 179.4 s | 178.8 s | -0.3% | 3701 MB | 3701 MB | +0.0% | ~ |
| `SphereContacts` | 9.0 s | 8.7 s | -2.7% | 566 MB | 567 MB | +0.1% | ~ |
| `SurfaceParts` | 379.2 s | 379.1 s | -0.0% | 4015 MB | 4016 MB | +0.0% | ~ |
| `Tape` | 62.5 s | 62.8 s | +0.6% | 1126 MB | 1127 MB | +0.1% | ~ |
| `TapeBVHUnion` | 44.8 s | 45.0 s | +0.5% | 1066 MB | 1067 MB | +0.1% | ~ |
| `Weld` | 221.2 s | 220.9 s | -0.1% | 3967 MB | 3967 MB | -0.0% | ~ |
| **all, in both** | 6045.7 s | 6037.8 s | -0.1% | 6248 MB | 6248 MB | -0.0% | ~ |

Device kernels: 246 in both, 0 changed (0 flagged: registers changed, spills grew, or the stack grew by more than 10% and 256 bytes), 0 new, 0 gone. Spills are bytes stored/loaded per thread.


The base's build was reused from the cache (the same code, compilers and settings); its build costs are those recorded when it was built.

Flagged after 2 rounds, and judged on 10 (1 cases): SphereCloudRays/bed-in-box-fused/firstHit-random/double/hostdevice

<!-- END receipt cuda -->
