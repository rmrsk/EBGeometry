# EBGeometry: performance-portable implicit geometries and geometric queries in C++17

[![CI](https://github.com/rmrsk/EBGeometry/actions/workflows/CI.yml/badge.svg)](https://github.com/rmrsk/EBGeometry/actions/workflows/CI.yml)
[![Documentation](https://github.com/rmrsk/EBGeometry/actions/workflows/docs.yml/badge.svg)](https://rmrsk.github.io/EBGeometry/)
[![Release](https://img.shields.io/github/v/release/rmrsk/EBGeometry)](https://github.com/rmrsk/EBGeometry/releases/latest)
[![License: BSD-3-Clause](https://img.shields.io/badge/License-BSD_3--Clause-blue.svg)](LICENSE)
[![Language](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Header-only](https://img.shields.io/badge/header--only-yes-brightgreen.svg)](EBGeometry.hpp)
[![SIMD](https://img.shields.io/badge/SIMD-SSE4.1%20%7C%20AVX%20%7C%20AVX--512%20%7C%20NEON-blue.svg)](https://rmrsk.github.io/EBGeometry/ConfigurationOptions.html#simd-acceleration)
[![CUDA](https://img.shields.io/badge/GPU-CUDA-76B900.svg?logo=nvidia&logoColor=white)](https://rmrsk.github.io/EBGeometry/RunningOnGPU.html)
[![HIP](https://img.shields.io/badge/GPU-HIP-ED1C24.svg?logo=amd&logoColor=white)](https://rmrsk.github.io/EBGeometry/RunningOnGPU.html)

EBGeometry turns meshes, analytic shapes, point clouds and compositions of them into geometry you can ask questions
(how far away is it, which surface is closest, where does a ray hit it, what lies nearest), and answers them fast on
CPUs and GPUs, from the same code, with no dependencies.

<p align="center">
   <img src="Docs/Sphinx/source/_static/studio_cooling_block.jpg" width="800" alt="ebgstudio's window on a model of a steel block cooled by water"/>
   <br/>
   <sub><code>ebgstudio</code>, EBGeometry's modeler: it writes and checks the <code>.ebg</code> files that a program reads
   through the library, and shows the model as the library sees it.</sub>
</p>

## Two ways in

* **[Try it in the studio](https://rmrsk.github.io/EBGeometry/TryTheStudio.html):**
  [download ebgstudio](https://github.com/rmrsk/EBGeometry/releases/latest) for Linux (x86-64) or Windows (x64), unpack
  it and open one of the models it comes with. Nothing to compile.
* **[Use it in code](https://rmrsk.github.io/EBGeometry/Quickstart.html):** include `EBGeometry.hpp` and compile with
  C++17; nothing to build or link. The first example:

  ```bash
  git clone --recurse-submodules https://github.com/rmrsk/EBGeometry.git
  cd EBGeometry/Examples/Shapes && make && ./Shapes.ex
  ```

## What the library does

* **Any geometry.** Triangle meshes read from STL, PLY, OBJ or VTK, analytic shapes and your own, point clouds and
  clouds of spheres, and any composition of them: unions, intersections, differences, smooth blends, offsets,
  repetitions and transforms, and BVH-accelerated unions of thousands of objects.
* **Any query.** Signed distance (negative inside, positive outside), normals and bounding boxes, the surface and the
  primitive that decide the value at a point, ray and segment hits, and the nearest neighbors in a cloud.
* **Any hardware.** The same query runs on the host, with SIMD from SSE to AVX-512 and NEON, and on NVIDIA and AMD GPUs
  (CUDA and HIP), in `float` or `double`.
* **Materials and models.** Objects of several regions, each of a material, the domains a solver computes in with
  their boundary conditions, all of it written as text in the `.ebg` language and read at run time.
* **No dependencies.** One header and a C++17 compiler; nothing to build or link. A renderer, with an optional window,
  shows any shape.

<p align="center">
   <img src="Docs/Sphinx/source/_static/f18_assembly.gif" width="800" alt="A fighter jet assembled from its parts, then cut open to show its distance field, shown in X-ray, and as the ray tracer's cost per pixel"/>
   <br/>
   <sub>A 61-part, 310,000-triangle assembly in one BVH-accelerated union. Model adapted from the
   Boeing EA-18G Growler by Leo Zeng, from
   <a href="https://grabcad.com/library/boeing-ea-18g-growler-1">GrabCAD</a>.</sub>
</p>

## Where to go next

* [The user guide](https://rmrsk.github.io/EBGeometry/), also as a [PDF](https://rmrsk.github.io/EBGeometry/ebgeometry.pdf):
  getting started, the library, models in `.ebg` files, and the studio.
* [The overview](https://rmrsk.github.io/EBGeometry/Overview.html): which queries each kind of geometry answers, and
  how EBGeometry compares with other libraries.
* [The examples](https://rmrsk.github.io/EBGeometry/Examples.html): short programs that build on each other, each with
  a page ([`Examples/`](Examples/README.md)).
* [The API reference](https://rmrsk.github.io/EBGeometry/doxygen/html/index.html): every class and function.

## Help, contributing and citing

Questions go to [GitHub discussions](https://github.com/rmrsk/EBGeometry/discussions), bugs and feature requests to
[GitHub issues](https://github.com/rmrsk/EBGeometry/issues). Contributions are welcome: see
[Contributing and testing](https://rmrsk.github.io/EBGeometry/Contributing.html).

EBGeometry is human-designed, with AI-assisted implementation: the maintainer designs and decides, and
[Claude Code](https://claude.com/claude-code) implements, tests, documents and measures, steered by
[`CLAUDE.md`](CLAUDE.md). Every change passes the same gates: unit tests against independent references, continuous
integration, a performance comparison against its base, an AI review, and a human review.

If you use EBGeometry in published work, please cite it: GitHub's *Cite this repository* button (from
[`CITATION.cff`](CITATION.cff)) gives the reference in BibTeX and APA.

EBGeometry is BSD-3-Clause licensed; see [LICENSE](LICENSE).
