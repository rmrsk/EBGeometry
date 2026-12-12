.. _Chap:StudioViewer:

The window
==========

``ebgstudio MODEL`` opens the model in a window built on EBGeometry's viewer (see :ref:`Chap:Viewer` for its keys,
which work in the frame), showing its regions colored by material. The camera, colors and backdrop are those of the
model's ``view`` block (see :ref:`Chap:Language`); without a look of its own, the floor goes with the theme, a dark
grid under a dark theme and a light one under a light theme. File > Print the view as a view block (C) writes the
current camera as a ``view`` block to paste into the model, so that it opens there.

The panes stand side by side around the frame:

* **The outliner**, on the left, in three tabs. *CSG tree*: each node of the object, what it does, and the names the
  text gives it; clicking one selects it and shows its line in the text, and clicking the model selects the node of
  what was clicked. Ctrl + click marks several nodes, for Create > Combine. Drag a node onto a combination or an
  overlay to move it into it, or onto another node to move it before that one. Under the tree, *Parts*: the shapes
  the object does not use yet (not drawn). *Regions*: the active domain, and each region shown, hidden or translucent, with its material and
  color (click the swatch for a color wheel, with fields for RGB, HSV, hex and CMYK; the color is written into the
  ``view`` block). *Surface groups*: what a
  click picks, what is picked and the ways to add it to the current group, the groups with their selectors, and what
  the surfaces are colored by (see below).
* **The frame**, in the middle, with buttons for the front, side and top views, the camera's reset and the slice view.
* **The model's text and the messages**, under the frame, a tab each: Messages first (what was written, why not, a
  model's errors; select and copy any part of it, or Copy all, Clear), then each ``.ebg`` file the model reads.
* **The inspector**, on the right: the selected node (what it does, its names, where it is written) and what is picked.
  Under it, *Parameters* (each param of the model, dragged or typed: the model follows while it is dragged, and the
  value is written into the text when it is let go), *Render* (the view, what colors the regions, the look, shadows, ambient occlusion, the floor
  and how much a mirror floor reflects, the rays per pixel, the light, the camera typed or dragged, the GPU) and
  *Section plane*.

The menus hold the rest: File (New or Ctrl + N, Open, Save, Save as, Close model; save the frame as an image, print the view, Quit
or Ctrl + Q; Q and Escape do not close the window), Edit (undo, redo), View (the panes, the theme and the text size, the views), Create (surface
groups), Model (what a click picks, showing regions) and Help (the keys). The studio's own dark and light themes and
Dear ImGui's three are under View > Theme. The window opens with shadows and ambient occlusion, at one ray per
pixel; the theme, the text size, the panes' sizes and the render choices are kept between runs in
``$XDG_CONFIG_HOME/ebgstudio/studio.conf`` (``~/.config/ebgstudio/studio.conf`` without it). A question the window
asks (a name to give, say) opens a dialog.

The section plane
-----------------

The *Section plane* tab cuts the model with a plane: across x, y or z, or at any angle (its two angles, or its normal
and a point typed in), through the point last picked, along the picked surface's normal, or facing the camera. The
cut's face, the sheet the plane is drawn on and the lines of equal distance to the surface each take a color; the
slice view (Z) looks at the plane straight on.

*Grid lines and rulers* draws grid lines on the plane, within the scene's box, hidden where the scene is in front of
them as the lines of equal distance are: their color and opacity, their width, and their spacing, typed or (*Auto*)
following the zoom, every fifth line darker and every tenth darker still. Rulers along the frame's top and left edges
number them wherever the plane is, and the point under the cursor is read out in the scene's coordinates, in the
units the model's ``view`` block names (``units = "mm"``). It is how to check that a model sits where it should.

Editing the files
-----------------

The window holds the model's file in memory: what the window writes into it (a param's value, a color, a surface
group) and what is typed in its tab (tick *Edit* to type in it; the model is read again once typing pauses) change the
text there, and File > Save (Ctrl + S) writes it. Its name in the title is marked while it has unsaved changes, and a
copy of them is kept in a hidden file beside it (``.model.ebg.backup``), offered back when the model is opened again
after the window was closed without saving. Ctrl + Z and Ctrl + Y undo and redo each change the window writes (typing
in the text has the field's own undo). Closing the model, or quitting, asks first to save what is unsaved.
``ebgstudio`` with no model opens the window empty: File > New (Ctrl + N) starts a model, File > Open (Ctrl + O)
opens one.

Several models can be open at once. File > New and File > Open put the model in a tab of its own, after the menus,
and leave the one shown open in its tab (a new model left empty gives its tab up instead; a file open already is
shown in its tab). A click on a tab shows its model: each tab keeps its text with its unsaved changes, its undo
steps and its camera, and only the model shown is read and rendered, so a tab's model is read again when it is
shown. File > Close model closes the tab shown, and quitting asks about the unsaved changes in the other tabs.

The window also reads the model again whenever one of its files changes on disk (an included file, or a mesh it
reads), keeping the camera and what is shown (the settings, the section plane, the exploded view, the active domain,
and the hidden regions whose names the new version still has); what is picked, probed or measured is cleared. Edit
the model in any editor and save, and the window follows. When the model's own file changes on disk while the window
holds unsaved changes, it asks which to keep. A model with errors keeps the last one that read, and reports the
first error in the messages; ``ebgstudio check`` lists them all.

Building a model
----------------

The window writes the model's text as it is built, in memory until it is saved, each change one step that Ctrl + Z
takes back. File > New starts an empty model, a file with no ``object`` yet:

* **Create > Shape** lists every built-in shape. A dialog asks for its name and its arguments, filled in for the
  scene (placed at its middle, sized to it), and Create adds it as a new value of that name. The first shape of an
  empty model becomes its object. A later one goes into the combination or overlay selected in the CSG tree (a new
  operand of a union or a difference, or a new region of an overlay); with anything else selected, or nothing, it is
  a part, listed under the tree and not drawn until it is combined. **Create > Mesh from a file** does the same with
  ``mesh(file)``.
* **Create > Combine** puts shapes together: pick the operation, and tick the shapes in its list, the nodes marked
  in the tree (or the one selected) and the parts ticked under it already ticked, beside the object's top level and
  the other parts. The combination goes where the first node ticked is (the object itself, ticked, becomes the
  combination); the other nodes leave where they are. With only parts ticked, it is a new part. A name makes the
  combination a value of that name.
* **Model > Make regions** makes the object's top level regions, an overlay with a region for each shape of its
  union, named after it, for a model of several materials or a domain's subdomains.
* **Create > Move, Change, Combine** (or the inspector's *Operation* button) wrap the selected node in an operation:
  ``translate(node, shift)``, ``offset(node, distance)``, ``difference(node, others)``. A node of a named value is
  changed where the value is defined, so every use of it changes. **Delete** takes the node out of what holds it;
  deleting the whole object leaves the model empty.
* **The inspector** shows the arguments of the call making the selected node, each in a field: type a new value and
  leave the field, and it is written into the text. Right-click a field to *Make a parameter* of its value: a param
  holding it, which the argument then reads.
* **Params**: *Create > Parameter* (or *+ New parameter* in the Parameters tab) adds one, in a group. The Parameters
  tab lists the params under their groups, each with its value, its description and where it is read. Double-click a
  name to edit the param in the Parameter dialog: its name (changed wherever it is read), its value, its group and its
  description. Drag a name onto another param to move it before that one, or onto a group's heading to move it to the
  group's end; *Tidy* (or **Model > Tidy parameters**) gathers the params into one block per group. A move that would
  put a param after a line reading it is refused, with the reason in Messages. A param nothing reads can be removed. A
  group is the comment heading the param's block of lines in the text, a description the comment ending its line (see
  :ref:`Chap:LanguageModels`).
* **Double-click** a region's or a material's name in the Regions tab to rename it: everywhere the model's own files
  use it as that (the region's overlay, subdomains and selectors; the material's statement and regions), not in a file
  that includes the model.

A change that makes the model wrong (a value that is not a number, a param that is not defined) is taken back, with the
reason in the messages. While the text typed in the source pane does not read, the model shown is the one it last read,
and the builder changes nothing until the error in the text is fixed.

Making surface groups
---------------------

A domain's surface groups say what a program computes on each piece of surface (an inlet, a wall, a held potential).
They can be written in the setup file, or made in the window by pointing at surfaces:

1. Choose the active domain in the Regions tab: its surfaces are tinted, and the Surface groups tab lists its surface
   groups.
2. Click a surface group in the Surface groups tab to make it current, or *+ New surface group* to start one (its name
   asked in a dialog).
3. Click a surface: the part clicked is picked (a cylinder's cap, a box's face; on a mesh, the face group clicked, or
   the whole mesh when it has none); Ctrl + click picks more. The tab's *Pick* choice picks whole regions instead.
   ``]`` steps the last pick out to the levels above it (the whole surface, the shape, each composition holding it up
   to the whole object), ``[`` back in; the status line names the level by the value that makes it.
4. Add what is picked to the current surface group: Enter, or the tab's buttons, which also add all the picked
   pieces' parts, their whole surfaces, their regions' surfaces, or every surface between their two regions (and
   Create > Into the current surface group does the same). Backspace removes them; a group's selectors are listed
   under it, each with a button to take it out.

Splitting a mesh into parts
---------------------------

A mesh read from one file with no groups (a CAD export as one STL) is one surface: a boundary condition on its inlet
needs the inlet to be a part of its own. Ctrl + F picks a mesh's faces:

1. Ctrl + F turns on the fill: a click picks the face clicked and every face reached from it across edges where the
   surface bends less than a crease angle (30 degrees to begin with; ``]`` and ``[`` widen and narrow it by 5). A
   CAD face, flat or smoothly curved and bounded by sharp edges, is one click. Ctrl + click adds a fill to the faces
   picked, Alt + click takes one out.
2. Ctrl + F again turns on the brush, for patches a fill cannot separate: a drag paints the faces under it, Alt and a
   drag erases (``]`` and ``[`` make the brush larger or smaller). Ctrl + F a third time ends picking faces.
3. Enter names the faces picked as a part: they are written into the mesh's parts file (made next to the mesh, and
   named in its call with ``parts =``, when it has none), taken out of any other part there, and the model reloads
   with the part labeled by its name. Ctrl + Z undoes it.

The part is then a surface like any other: click it to add it to a surface group. The parts file records the mesh it
was picked on; a new version of the mesh with other faces makes reading the model an error that names the parts
file, and the faces are picked again.

Model > Pick the next piece in no group turns the camera to the next piece of surface that is in no surface group, and
*Add the remaining surfaces* puts every such piece into the current group: a domain is complete when there are none
(``ebgstudio check --domain``).

What it writes
--------------

Each change is written into the model's files at once, in the language, so that the files stay the model:

* A clicked surface is written by its label: ``label("inlet")``. A shape or part with no label is named first (the
  window asks), and the label is written after the shape's call in the file it is in: ``.label(cap1 = "inlet")``.
* A level above a shape is written by the value that makes it: ``surfaces(frame)``. A level no value makes on its own
  is named first (the window asks): its call moves to a value of that name, on a line before the statement that held
  it, and the name takes its place (``region core = union(frame, bolts)`` becomes ``region core = assembly``, after
  a new line ``assembly = union(frame, bolts)``, say). A value used in several places is not written for one of them, since it would select
  all of them. One member of a collection (a sphere of a sphere cloud a program builds) is not written: the
  language names no single member.
* Only the edited domain's block is rewritten, in the canonical form (see :ref:`Chap:StudioCommands`), its subdomains
  and unchanged surface groups as written; a domain made in the window is added at the end of the file opened.
* Ctrl + Z and Ctrl + Y undo and redo what it wrote. Just before writing, it checks that no file changed on disk
  since it was read, and writes none if one did; a write that cannot write all its files writes none of them.
