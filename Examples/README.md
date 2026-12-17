# Examples

Programs that use EBGeometry on its own (header-only, C++17, no third-party dependencies), each with a page in
the [user guide's Examples section](https://ebgeometry.github.io/EBGeometry/Examples.html).

The examples teach; the unit tests in `Tests/` verify. An example shows the calls you would write,
in the order you would write them, and prints results you can read. It does not check its own
answers.

**Several examples read a mesh from the `common-3d-test-models` git submodule by default** (`MeshSDF`, `MeshClosestPoint`,
`MeshCSG`, `Repetition`, `RayTracing`, `Twist`, `Shell`, `SurfaceLabels`, `DeviceTuning`, `QueryOrder`): clone the repository with `--recurse-submodules`, or run
`git submodule update --init` in it.

The reading order:

**Start here**

1. `Shapes`: the built-in analytic shapes: constructing them, their signed distance, bounding box and distance quality.
2. `BasicCSG`: the classic CSG solid, with `Union`, `Intersection` and `Difference`, compiled into a `Tape`.
3. `LanguageCSG`: the same solid written in the .ebg language, read at run time (`Language::read()`) and viewed: edit the model, no compiling.
4. `MeshSDF`: reading a surface mesh into a signed distance function; `FlatMeshSDF`, `MeshSDF` and `TriMeshSDF`, and which to pick.

**Shapes and composition**

5. `Lathe`: a profile of straight edges, arcs and Bezier curves turned about an axis (`ProfileSDF::revolve()`) and extruded.
6. `SmoothCSG`: smooth unions, intersections and differences, and the two blend kinds.
7. `Transforms`: one object moved, turned, scaled, mirrored and stretched.
8. `Repetition`: many copies of a mesh (the happy Buddha) from one `FiniteRepetition`.
9. `ValueOperations`: `Offset`, `Annular`, `Blur` and `Mollify`.
10. `FusedCSG`: the classic solid as a fused composition (`Fused::`), against the tape.

**Meshes**

11. `MeshClosestPoint`: the point of a mesh closest to a query point (`closestPoint()`), and the gradient of the signed distance from it (`gradient()`), on the host and a GPU.
12. `MeshCSG`: a mesh joined to analytic shapes: the dragon on a table, blended by a smooth union.
13. `Shell`: a thin shell around a mesh (Lucy, rotated upright) with `Annular`, cut open.

**Parts, labels and materials**

14. `SurfaceLabels`: which part of an object a query found (`closestLeaf()`, `closestSurface()`, `firstSurface()`), and a table of your own indexed by its label.
15. `Materials`: several materials in one object (`Overlay()`, `MaterialLabel()`), the region a point is in and each region's own function.
16. `LanguageDomains`: a model with regions, materials and domains read from text (`Language::read()`), its domain built for the tape, its properties as a table a GPU reads, and a domain compiled on its own.

**Many objects and particles**

17. `NestedBVH`: a mesh placed many times: in a `Tape` alongside shapes, and in a `BVHUnion` of meshes.
18. `ManyObjects`: a `BVHUnion` over many spheres and boxes, and how much it saves over a plain loop; device timing of the query alone.
19. `PackedSpheres`: thousands of spheres at random places in a cylinder, joined by a smooth BVH union.
20. `PointClouds`: closest points and the k-nearest-neighbor graph of a point cloud with `PointCloudBVH`, and the same with `PointCloudHashGrid`.
21. `ParticleNeighbors`: particles that move, in arrays of the program's own, and their 8 nearest neighbors after every step: a `PointCloudHashGrid` built on the device once, with room to grow, and rebuilt in place.
22. `SphereClouds`: particles of differing sizes packed in a cylinder, in arrays of the program's own: the signed distance to their union and the closest particle, with `SphereCloudBVH`; the cylinder with the particles cut out of it, fused and in a tape, and a ray through both.
23. `ParticleContacts`: particles of differing sizes pushed apart in a cylinder until none overlap, with a `rebuild()` each round, and their contacts (`SphereCloudBVH::forEachContact()`): one particle's, a contact list in arrays of the program's own, and a near-contact force per particle on a GPU.
24. `Tornado`: a property carried on a `SphereCloudBVH` of millions of spheres: each sphere's wind speed in an array beside the cloud, in its pool, queried on the host and through `GPU::transform`, and the spheres colored by it through a ray form of the program's own.

**Rays and BVHs**

25. `BVHTraversal`: walking a BVH with a search of your own (`PackedBVH::traverse()`): the nearest object to a point, the first one a ray hits, whether a segment is blocked.
26. `RayTracing`: casting rays at a triangle mesh (`firstHit()`, `intersects()`): where a ray or a particle's step first crosses the surface, and the same walk of the BVH written by hand.

**Extending the library**

27. `OctreeBoundingVolume`: estimating a bounding box for a function with no closed-form one.
28. `CustomShape`: a shape type of your own in a `Tape`, in managed memory, called from a kernel written out by hand.
29. `Twist`: an operation of your own, a twist about the y axis, applied to a mesh.

**Tuning**

30. `HostTuning`: the BVH branching factor and SIMD width tuned to the host's SIMD flags, against the portable defaults.
31. `DeviceTuning`: `GPU::transform()`'s block size and register budget, timed on a sample of the queries, the fastest kept.
32. `QueryOrder`: particles queried against a mesh in the order they arrived, then in `GPU::mortonOrder()`'s order.
33. `BuildBVH`: comparing the BVH construction methods by build time.

Every example that builds a shape (`Shapes`, `BasicCSG`, `LanguageCSG`, `Lathe`, `SmoothCSG`, `Transforms`, `Repetition`,
`ValueOperations`, `FusedCSG`, `MeshSDF`, `MeshClosestPoint`, `MeshCSG`, `Shell`, `SurfaceLabels`, `Materials`, `LanguageDomains`, `NestedBVH`,
`ManyObjects`, `PackedSpheres`, `SphereClouds`, `ParticleContacts`, `Tornado`, `CustomShape`, `Twist`) ends by opening a window on it with `EBGeometry::Render::view()`, when built with the viewer
(`make VIEWER=SDL2`, or CMake with `-DEBGEOMETRY_VIEWER=SDL2`; it needs SDL2). Otherwise, with `--no-view`, or
without a display, `view()` prints why and returns, so the examples still run unattended (ctest passes
`--no-view`).

Every example that runs on a device has the same four parts, in this order: the query functor ("the
code that runs on either side"), the construction of the geometry, its use on the host through plain
calls, and the same query on a GPU.

Every example except `BuildBVH` and `HostTuning` also builds for a GPU: `make GPU=HIP` (or `CUDA`), or
CMake with `-DEBGEOMETRY_EXAMPLE_GPU=HIP` (or `CUDA`), compiles the same source for a device. Its window
then renders on the device, and an example with a last section of queries runs them in a kernel through
`EBGeometry::GPU::transform`. In a plain C++ build that section runs in a host loop; a GPU build without a
visible GPU skips it and renders on the host.

On Windows an example builds as `<Example>.exe` (run it as `.\<Example>.exe`): with Visual Studio's compiler through
CMake from its developer shell (`cmake -S . -B build -G Ninja && cmake --build build`), and with MinGW-w64 through
`make` or CMake in MSYS2's UCRT64 shell. The *Windows* section of *Building* in the user guide sets up either.

Examples that couple EBGeometry to a third-party application code live under
[`Integrations/`](../Integrations/README.md) at the repository root instead.

`data/` holds the small mesh (`dodecahedron.stl`) that `NestedBVH` and `HostTuning` read by default. The
larger mesh files used by the examples listed at the top come from the [common-3d-test-models](https://github.com/alecjacobson/common-3d-test-models)
git submodule (`common-3d-test-models/`) at the repository root. Clone the repository with `--recurse-submodules` (or run
`git submodule update --init --recursive`); see the user guide's
[Use it in code](https://ebgeometry.github.io/EBGeometry/Quickstart.html).
