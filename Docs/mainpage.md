## EBGeometry {#mainpage}

EBGeometry turns meshes, analytic shapes, point clouds and compositions of them into geometry you can ask
questions (how far away is it, which surface is closest, where does a ray hit it, what lies nearest), and
answers them fast on CPUs and GPUs, from the same code, with no dependencies.

* **Any geometry.** Triangle meshes read from STL, PLY, OBJ or VTK, analytic shapes and your own, point
  clouds and clouds of spheres, and any composition of them: unions, intersections, differences, smooth
  blends, offsets, repetitions and transforms, and BVH-accelerated unions of thousands of objects.
* **Any query.** Signed distance (negative inside, positive outside), normals and bounding boxes, the
  surface and the primitive that decide the value at a point, ray and segment hits, and the nearest
  neighbors in a cloud.
* **Any hardware.** The same query runs on the host, with SIMD from SSE to AVX-512 and NEON, and on NVIDIA
  and AMD GPUs (CUDA and HIP), in `float` or `double`.
* **Materials and models.** Objects of several regions, each of a material, the domains a solver computes
  in with their boundary conditions, all of it written as text in the `.ebg` language and read at run time.
* **No dependencies.** One header and a C++17 compiler; nothing to build or link. A renderer, with an
  optional window, shows any shape.

This page is the entry point for the **Doxygen API reference**, generated directly from the
`Source/` headers. For a narrative, example-driven introduction (installation, build-system
integration, the underlying geometric concepts), see the
[user documentation](https://ebgeometry.github.io/EBGeometry/) instead.

### Where to start reading

* EBGeometry::Expr and EBGeometry::Tape — the expression builder that composes shapes (the analytic
  shapes such as EBGeometry::SphereSDF, the mesh distance fields such as EBGeometry::TriMeshSDF, or
  your own) with transforms and CSG operations, and the compiled, trivially copyable form that
  evaluates the result without virtual dispatch.
* EBGeometry::DCEL::MeshT — the half-edge (doubly-connected edge list) surface mesh
  representation, together with EBGeometry::DCEL::VertexT, EBGeometry::DCEL::EdgeT, and
  EBGeometry::DCEL::FaceT.
* EBGeometry::BVH::TreeBVH and EBGeometry::BVH::PackedBVH — the pointer-based build-time BVH and
  its flattened, SIMD-traversable counterpart.
* EBGeometry::MeshSDF, EBGeometry::TriMeshSDF, and EBGeometry::FlatMeshSDF — the concrete
  signed-distance-function classes that wrap a mesh in a BVH (or not, for `FlatMeshSDF`).
* EBGeometry::Parser — free functions for reading STL/PLY/OBJ/VTK files directly into a DCEL
  mesh, a BVH-backed SDF, or a triangle-only SIMD BVH.
* EBGeometry::Pool — the memory every pool handle lives in (meshes and mesh SDFs, BVHs, BVH unions, tapes,
  point and sphere clouds, domains, the tables of a model); it must outlive the objects built in it, and is
  what is mirrored to a GPU.

### Namespace map

| Namespace | Contents |
|---|---|
| `EBGeometry` | Vectors (`Vec2T`, `Vec3T`), analytic shapes, the expression builder (`Expr`) and the compiled `Tape`, the pool (`Pool`) and memory resources, the SDF/BVH wrapper classes (`MeshSDF`, `TriMeshSDF`, `FlatMeshSDF`), the BVH unions (`BVHUnion`, `BVHSmoothUnion`), the queries on any function of a point (`approximateBoundingVolumeOctree`, `normal`), and the ray queries on any shape (`RayT`, `HitT`, `firstHit`, `intersects`, `RayForm`) |
| `EBGeometry::DCEL` | The half-edge surface mesh: `VertexT`, `EdgeT`, `FaceT`, `MeshT`, and mesh iterators |
| `EBGeometry::BVH` | `TreeBVH`, `PackedBVH`, partitioners, traversal callback types (`LeafEvaluator`, `PrunePredicate`, `ChildOrderer`, `NodeKeyFactory`) |
| `EBGeometry::BoundingVolumes` | `AABBT` (axis-aligned box) |
| `EBGeometry::Fused` | CSG operations whose structure is fixed at compile time (`Fused::Union`, ...), giving one shape type without a tape |
| `EBGeometry::TapeFeature` | Opt-in tape features, listed as `Tape` template arguments (`TapeFeature::ExactOffsets`) |
| `EBGeometry::GPU` | Running a functor on the device or the host (`GPU::parallelFor`, `GPU::transform`) |
| `EBGeometry::Render` | The renderer (`Render::Renderer`) and the interactive viewer window (`Render::view`) |
| `EBGeometry::PointCloud` | Point-cloud query results (`PointCloud::Hit`, `KBest`) and brute-force references, shared by `PointCloudBVH` and `PointCloudHashGrid` |
| `EBGeometry::Math` | Host- and device-callable `min`, `max`, `clamp` and numeric limits (`Limits`) |
| `EBGeometry::SIMD` | Thin wrappers over SSE4.1/AVX/AVX-512 and NEON registers (`Pack`) used by the SIMD kernels |
| `EBGeometry::Random` | Random sampling utilities for the examples; not included by `EBGeometry.hpp` (include `Source/EBGeometry_Random.hpp`) |
| `EBGeometry::SFC` | Space-filling curves (`Morton`, `Nested`, `Hilbert`), point-to-grid binning (`computeBins`), and curve ordering of points (`order`), used for bottom-up BVH construction and spatial sorting |
| `EBGeometry::Soup` | Polygon-soup compression and soup-to-DCEL conversion |
| `EBGeometry::TriangleRay` | The triangle ray-crossing kernel, for one triangle or a SIMD pack of them |
| `EBGeometry::TriangleSoA` | Structure-of-arrays triangle groups used as SIMD-friendly `PackedBVH` leaves |
| `EBGeometry::PointSoA` | True structure-of-arrays point-position groups (`PointSoAT`), for nearest-neighbor-style `PackedBVH` leaves over point clouds |
| `EBGeometry::Parser` | File readers: meshes (STL, PLY, OBJ, VTK) into polygon soups (`PolygonSoup`, with the files' vertex and face data), DCEL meshes, mesh SDFs, or triangle BVHs; files of spheres into lists or a `SphereCloudBVH` |
| `EBGeometry::SphereCloud` | Spheres (`Sphere`), sphere-cloud query results (`Hit`), and the sources a `SphereCloudBVH` is built from |
| `EBGeometry::Language` | Reading models written in the `.ebg` language (`read`, `Model`), their domains, couplings and properties, and the property tables a device reads (`Table`); include `Source/EBGeometry_Language.hpp` |

### Elsewhere

* Source repository: <https://github.com/EBGeometry/EBGeometry>
* User documentation (HTML): <https://ebgeometry.github.io/EBGeometry/>
* User documentation (PDF): <https://ebgeometry.github.io/EBGeometry/ebgeometry.pdf>
