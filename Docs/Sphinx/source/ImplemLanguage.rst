.. _Chap:ImplemLanguage:

Reading a model in a program
============================

A program reads a ``.ebg`` model (see :ref:`Chap:Language`) with ``Source/EBGeometry_Language.hpp``, which
``EBGeometry.hpp`` does not include: a program that reads no models compiles none of it. Everything here runs
on the host, except the tables, which a device reads. ``ebgstudio`` reads models the same way; it is where a model is
written and checked before a program reads it (see :ref:`Chap:Studio`).

:ref:`Chap:ExampleLanguageCSG` reads a model and compiles its object into a tape. :ref:`Chap:ExampleLanguageDomains`
shows the whole path: it reads a model's setup file, builds its domain and fills a table of its materials, on the host
and on a GPU.

.. contents:: On this page
   :local:
   :depth: 1

Reading
-------

`Language::read() <doxygen/html/namespaceEBGeometry_1_1Language.html>`__ reads a ``.ebg`` file and the files
it includes, and ``Language::parse()`` reads text, into a
`Language::Model <doxygen/html/classEBGeometry_1_1Language_1_1Model.html>`__. Both take the pool that the
meshes the model reads are built into, which must outlive the object, and overrides for its params, written as
in a file:

.. code-block:: c++

   #include <Source/EBGeometry_Language.hpp>

   Pool pool(hostMemoryResource());

   const auto model = Language::read<double>("cable/setup.ebg", pool, {{"r_core", "0.6"}});   // throws Language::Error

   const Tape<double, TapeFeature::Weld> tape(pool, model.object(), model.tapeOptions());   // the program chooses the features

``model.tapeOptions()`` holds the interface tolerance the model sets (``overlay(weld = ...)``, see
:ref:`Chap:LanguageModels`), so that a tape that welds (``TapeFeature::Weld``, see :ref:`Chap:ImplemRegions`)
welds the model's regions as the model asks.

A model with errors throws a `Language::Error <doxygen/html/classEBGeometry_1_1Language_1_1Error.html>`__
holding every `Diagnostic <doxygen/html/structEBGeometry_1_1Language_1_1Diagnostic.html>`__, each with its
file, line and column; ``model.warnings()`` lists the warnings of a model that was read. The precision is the
program's: the model is built in ``T``.

What a model holds
------------------

* ``object()``: the object, an ``Expr<T>`` to compile into a tape, and ``index()``, its
  `ExprIndex <doxygen/html/classEBGeometry_1_1ExprIndex.html>`__: the regions, materials and labels by name
  (see :ref:`Chap:ImplemRegions`).
* ``domain(name)`` and ``domain(i)``: its domains (``ModelDomain``, below); ``domain(name)`` throws a
  ``Language::Error`` listing the domains when there is none of that name.
* ``materialProperties(material)``: a material's properties; ``couplings()``: the couplings
  (`Coupling <doxygen/html/structEBGeometry_1_1Language_1_1Coupling.html>`__: their kind, the two domains
  and parts they join, their properties).
* ``params()``: the params (`Param <doxygen/html/structEBGeometry_1_1Language_1_1Param.html>`__: name, value
  after the overrides, type, where it is written, its group and description from the comments around it), so that a
  program can show what it may change.
* ``files()``: every file the model read, and ``sources()``: their parsed text, for a program that watches
  them or edits them.
* ``view()``: the view block's properties, for a program that opens a window.
* ``shapes()`` and ``siteOfLeaf(leaf)``: the shapes the text builds and where
  (`ShapeSite <doxygen/html/structEBGeometry_1_1Language_1_1ShapeSite.html>`__: the call, its file and line,
  its parts and their labels), so that a program can name a surface by the line that made it.
* ``siteOfNode(node)``: the shape value that makes a node of the object
  (`NodeSite <doxygen/html/structEBGeometry_1_1Language_1_1NodeSite.html>`__: its names, where its call is
  written, how many places of the object use it), so that a program can write a level of the object as
  ``surfaces(name)``.
* ``names()``: the names a viewer shows (``RegionNames``: the regions, materials and labels, each surface by
  the shape call it comes from, the domains and their groups, and the view's colors).

Domains and their properties
----------------------------

A domain of the model, `ModelDomain <doxygen/html/classEBGeometry_1_1Language_1_1ModelDomain.html>`__, holds
its ``DomainSetup`` with the names and properties of its subdomains and surface groups. The program builds the
domain for its tape from the setup (see :ref:`Chap:ImplemRegions`), with the same numbers: subdomain *i* is
domain label *i*, surface group *g* is group *g*.

.. code-block:: c++

   const auto&  cfd = model.domain("cfd");
   const Domain fluid(pool, tape, cfd.setup());

A solver of one domain can compile the domain's own object instead of the whole model's: ``domainObject(name)``
gives a `DomainObject <doxygen/html/classEBGeometry_1_1Language_1_1DomainObject.html>`__, the domain's regions and
the regions whose bounding boxes meet theirs (``regionNeighborhood()``, whose rule and caveats are on
:ref:`Chap:ImplemRegions`), with the domain's setup and the model's names translated to it. Its subdomains and
surface groups keep their numbers, so the domain's tables (below) still apply; its regions and surfaces are
numbered anew, mapped to the model's through ``neighborhood()``.

.. code-block:: c++

   const auto   own = model.domainObject("conduction");
   const Tape<T, TapeFeature::Weld> cable(pool, own.object(), own.tapeOptions());
   const Domain heat(pool, cable, own.setup());

`Properties <doxygen/html/classEBGeometry_1_1Language_1_1Properties.html>`__ are what a material, subdomain,
surface group or coupling carries: ``number()``, ``vector<T>()``, ``string()`` and ``flag()`` (true or false)
by key, each with an optional fallback, and ``code(key, {"no_slip", "slip"})``, a string as its index among
names, for a kernel to switch on. A missing key, or a value of another type, throws an ``Error`` at the line in
the file. A subdomain's properties are its own over its regions' material's.

Tables on a device
------------------

The program declares its own row type and fills it on the host, from the properties; the rows go into a pool as
a `Language::Table <doxygen/html/classEBGeometry_1_1Language_1_1Table.html>`__, a pool handle like the tape
(the pool must outlive it, and ``rebasedView()`` moves it to a mirror). A kernel indexes it by the numbers
EBGeometry computes there:

* ``model.regions<S>(pool, fill)``: a row per region, by ``tape.region(p)`` (a region with no material,
  ``outside`` included, gets empty properties: give fallbacks);
* ``cfd.volumes<S>(pool, fill)``: a row per subdomain, by ``domain.subdomainAt(p)`` (``Domain<T>::Excluded`` has no
  row);
* ``cfd.surfaces<S>(pool, fill)``: a row per surface group, by ``domain.surfaceGroupOf(surface)``.

.. code-block:: c++

   struct Gas { double rho, mu; };

   const auto gas = cfd.volumes<Gas>(pool, [](const Language::Properties& p) {
     return Gas{p.number("density"), p.number("viscosity")};
   });

   pool.freeze();
   const Pool device = Pool::mirror(pool, GPU::memoryResource());
   const auto d = fluid.rebasedView(device);
   const auto g = gas.rebasedView(device);
   // in a kernel: const uint32_t l = d.subdomainAt(x); if (l != Domain<double>::Excluded) { g[l].rho ... }

Geometry and properties live in the one pool: one mirror, one lifetime. A program's other data is its own.

Checks and text
---------------

* ``Language::completeness(model, tape, "cfd")`` checks a domain (see :ref:`Chap:LanguageDomains`): a
  `Completeness <doxygen/html/structEBGeometry_1_1Language_1_1Completeness.html>`__, whether it is complete
  (``m_complete``) and what is missing, as diagnostics at the lines to change (``m_findings``).
  ``Language::completeness(model, tape, "cfd", resolution)`` also searches the domain's subdomains for
  their connected components at that resolution, and warns of a subdomain in several and of an enclosed
  cavity (see :ref:`Chap:ImplemRegions`).
* ``inventory(model)`` lists every name the model offers, as text: its regions and materials, its labels,
  each shape's parts and their labels, and its domains.
* ``partNames("box")`` gives a built-in shape's part names.
* ``print(model)`` writes the model in canonical form; ``print(model, true)`` resolves the includes into one
  text.

The namespace ``Language::Syntax`` holds the language's text as a tool sees it: ``tokenize()``, ``parse()``
into a syntax tree (``Syntax::File``) with every position, and ``isReserved()``. It is what a program that
edits ``.ebg`` files, rather than reading models, builds on.

Editing a model's text
----------------------

``Source/EBGeometry_LanguageEdit.hpp`` (not included by ``EBGeometry_Language.hpp``) computes edits of a model's
text, for a program that builds models rather than only reading them, as ebgstudio's Create menu does. Each
function takes the model as read and returns
`TextEdit <doxygen/html/structEBGeometry_1_1Language_1_1TextEdit.html>`__\ s: bytes of a file to replace. Nothing is
written to disk: the program applies the edits, in the order given, to the text it holds, and reads the model again,
which reports an edit that makes the model wrong as any error.

* ``setParam(model, name, value)``: a param's value.
* ``setArgument(model, node, argument, value)``: an argument of the call making a node of the object (numbered as
  ``index()`` numbers them), by its name, added as ``name = value`` when it was left out. When the call does not
  take it (a translation asked for a radius), the shape it moves is looked in. ``argumentsOf(model, node)`` gives the
  call's built-in and its arguments as written, for a form to show.
* ``addShape(model, call, name, node)``: a new value, ``name = call``, and the name added into a node: an operand of
  a combination, or a region of an overlay named after it. ``Language::NoNode`` adds it to the object's top level.
* ``wrap(model, node, operation, arguments)``: a node wrapped in an operation, ``translate(node, (1, 0, 0))`` or
  ``difference(node, holes)``.
* ``remove(model, node)``: a node taken out of its combination or its overlay, with everything under it;
  ``remove(model, nodes)`` takes several out as one change, counting the operands taken from one combination
  together, and returns an ``EditResult``: the edits, or none and the reason when one of them cannot be taken out;
  ``unwrap(model, node)`` takes only its operation away and keeps what it holds in its place (a move's shape, a
  combination's operands). The operands then take the operation of what holds them, so the shape can change:
  ``intersection(a, union(b, c))`` becomes ``intersection(a, b, c)``.
* ``rename(model, NameKind::Region, from, to)``: a region, a material, a surface group, a param or a surface label
  renamed wherever the model's own files use it as that.
* ``makeRegions(model)``: the object's top level made regions, an overlay with a region for each operand of its union.
* ``addParam(model, name, value, group)``: a param, put into its group (see :ref:`Chap:LanguageModels`);
  ``usesOf(model, name)`` lists where a value or a param is read, and ``removeParam(model, name)`` removes a param
  nothing reads.
* ``editParam(model, name, newName, value, group, description)``: a param's name, value, group and description in
  one edit of its line, the name changed wherever it is read; ``moveParam(model, name, group, before)`` moves its line
  within a group or into another; ``tidyParams(model)`` gathers the params into one block per group.
* ``addValue(model, call, name)``: a part, a value the object does not use (yet); ``unusedValues(model)`` lists them.
* ``combine(model, nodes, parts, operation, name, arguments)``: nodes of the object and parts combined, the combination
  where the first node was; the other nodes are taken out of where they were. A node that is already a combination of
  the operation (a union, for a union) takes the others instead, so combining a union with another shape adds it to
  the union rather than making a union of a union.
* ``moveNode(model, node, into, index)``: a node moved to another place among its combination's operands (or its
  overlay's regions), or into another combination or overlay.
* ``addMaterial(model, name, properties)``: a material with its properties; ``setMaterial(model, region, material)``
  gives a region a material (or takes it away); ``setProperty(model, PropertyOf::Material, domain, name, key, value)``
  sets, adds or takes out a property of a material, a subdomain, a surface group or a coupling.

When a moved or combined shape reads a value defined further down the file than where it goes, the value's line moves
up with it, so the model still reads.

The edits that can be refused (the last four, and the param edits) return an
`EditResult <doxygen/html/structEBGeometry_1_1Language_1_1EditResult.html>`__: the edits, or the reason in words (a
param moved above a line that reads it, a node moved into itself, a param read where it is not yet defined), for a
program to show.

A model may be empty, a file with no ``object`` as a modeler starts one: ``hasObject()`` tells, and ``object()``,
``index()`` and ``names()`` throw a ``Language::Error`` for it. Its first ``addShape()`` makes the shape its object,
and taking the object out with ``remove(model, 0)`` leaves it empty again.

A node of a named value is edited where the value is defined, so every use of it changes. The edits see the files the
model reads, not the files that include it (a setup naming the model's regions).

.. code-block:: c++

   #include <Source/EBGeometry_LanguageEdit.hpp>

   const auto& spec = *Language::builtin("sphere");
   const auto  call = Language::callText(spec, {{"", "(0, 0, 2)"}, {"", "0.5"}});

   for (const Language::TextEdit& edit : Language::addShape(model, call, "ball", Language::NoNode)) {
     text.replace(edit.m_begin, edit.m_end - edit.m_begin, edit.m_text);   // the model's file: edit.m_file
   }

``Language::builtins()`` lists every built-in shape and operation with its arguments
(`BuiltinSpec <doxygen/html/structEBGeometry_1_1Language_1_1BuiltinSpec.html>`__: the name, what it makes, and each
argument's name, kind and whether it may be left out), in the order the language reference lists them;
``Language::builtin(name)`` finds one. It is the table the reader checks every call against, so a form built from it
asks for what the reader accepts.

Reading a model reports errors instead of ending the program. The checks the library makes of the values it is
given (a negative radius, say) abort a program built in C++, where a value is the program's own; the reader
turns them into errors at their call by building inside a
`ThrowOnRequire <doxygen/html/classEBGeometry_1_1ThrowOnRequire.html>`__ scope, where a failed check throws
``RequireError``. A program that builds objects from input of its own can do the same. The scope holds on the
thread that opens it only, and a check in a ``noexcept`` function still ends the program.

From C++ to .ebg
----------------

The language writes what the C++ API builds:

.. list-table::
   :header-rows: 1
   :widths: 45 55

   * - C++
     - .ebg
   * - ``SphereSDF<T>(center, radius)``, ``BoxSDF<T>(lo, hi)``, ...
     - ``sphere(center, radius)``, ``box(lo, hi)``, ...
   * - ``Parser::readIntoTriMeshSDF<T>(file, pool)``
     - ``mesh(file)``
   * - ``Union(a, b)``, ``Difference(a, b)``, ``Translate(a, v)``, ...
     - ``union(a, b)``, ``difference(a, b)``, ``translate(a, v)`` or ``a.translate(v)``, ...
   * - ``Union(objects, Accelerate::BVH)``
     - ``bvh_union(...)``
   * - ``SurfaceLabel(a, "name")``, labels per part
     - ``a.label("name")``, ``a.label(xmin = "inlet")``
   * - ``Overlay(RegionName(MaterialLabel(a, "m"), "r"), ...)``
     - ``overlay { region r = a material m ... }``
   * - ``DomainSetup::addSubdomain()``, ``addSurfaceGroup()`` and ``add(group, selector)``
     - ``domain d { subdomain ... group ... }``
   * - ``SurfaceSelector::label()``, ``surfaces()``, ``interface()``, ``region()``, ``materials()``, ``rest()``
     - ``label()``, ``surfaces(name)``, ``interface()``, ``region()``, ``materials()``, ``remaining()``
   * - per-material and per-subdomain data in the program's own arrays
     - ``material`` and subdomain properties, read into a ``Language::Table``

What the language does not express is the program's: a tape's features and user primitives (the reader builds
the built-in shapes, and the program chooses the tape type it compiles the object into), and shapes of your
own. One shape the language reads is a user primitive: the cloud ``spheres("file")`` makes is a ``SphereCloudBVH<T>``,
so a program that reads such models lists it in its tape's types:

.. code-block:: c++

   const auto model = Language::read<T>("model.ebg", pool);

   const Tape<T, TapeFeature::Weld, SphereCloudBVH<T>> tape(pool, model.object(), model.tapeOptions());

A tape that does not list it aborts on a model with a cloud, with a message that names the missing type.
