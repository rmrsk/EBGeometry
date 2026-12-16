.. _Chap:StudioViewer:

The window
==========

``ebgstudio MODEL`` opens the model in a window built on EBGeometry's viewer (see :ref:`Chap:Viewer` for its keys,
which work in the frame), showing its regions colored by material. The camera, colors and backdrop are those of the
model's ``view`` block (see :ref:`Chap:Language`); without a look of its own, the floor goes with the theme, a dark
grid under a dark theme and a light one under a light theme. File > Print the view as a view block (C) writes the
current camera as a ``view`` block to paste into the model, so that it opens there.

The panes stand side by side around the frame:

* **The activity bar**, at the far left: a button for each mode of the left panel, in the order a model is made (Ctrl +
  1 to 8). Choosing the mode shown hides the panel; choosing any mode shows it. The window opens in Create. The mode
  also says what a click in the frame picks: a body in Create and Tree, a region in Regions, a piece of surface in Domain, a
  whole surface in Labels (a right click in the frame picks something else there, see below).

  * *Parameters*: each param of the model, dragged or typed: the model follows while it is dragged, and the value is
    written into the text when it is let go.
  * *Create*: the creator, which makes new shapes and applies operations to the selected node (see `Building a
    model`_).
  * *Tree*: the CSG tree, where a node is selected and edited: its arguments are in the details.
  * *Regions*, the bulk: the active domain, and each region shown, hidden or translucent, with its color (click the
    swatch for a color wheel, with fields for RGB, HSV, hex and CMYK; the color is written into the ``view`` block,
    and *Back to its material's color* takes it out again) and its material, chosen in its row from the model's
    materials or made new; under them, each material with its name and properties, changed, taken out or added, and
    *+ New material*. An object with no regions offers *Make regions* first. The CSG tree is under it all.
  * *Domain*: the active domain, chosen in the combo at the top (a stub, *domain1 (not written yet)*, while the model
    has none), with *+* beside it to make another, made in four numbered steps, each with its state (done, to do, or waiting for an earlier one): (1) *Where it
    computes*, each region with its subdomain, or *+ Compute here* to make one; (2) *Its boundaries*, each pair of
    regions with surfaces between them that the domain touches, in words (*metal's outer surface*, *contact: metal
    and insulation*), with its condition, or *+ New condition* or *Add to ...* to give it one; (3) *Its conditions*,
    the surface groups, each with its values, and, folded under them, adding surfaces by picking them in the frame;
    *Reset...* takes out the domain's conditions, or everything in it, after a warning (Ctrl+Z brings them back);
    (4) *Check*, what is left to do. A click on a row shows it in the details and in the frame: a subdomain's or a
    condition's surfaces highlighted, every other surface faded, and a boundary shown alone; a second click lets go
    of it. A step's *Show in frame* shows the whole step: the regions it computes in highlighted, or its boundaries or
    conditions each in its row's swatch color, the surfaces of the other regions faded. Another mode gives the frame
    back as it was.
  * *Labels*: the model's surface labels, each with its swatch, renamed in place, and the surfaces and faces it is on
    (each taken off with *x*, or selected with a click); *Show in frame* colors the frame by label. A surface is
    labeled from the details once clicked (see `Labeling surfaces`_).
  * *View*: the render settings (the view, what colors the regions, the look, shadows, ambient occlusion, the floor
    and how much a mirror floor reflects, the rays per pixel, the light, the camera typed or dragged and what a drag orbits about (the point each drag
    grabs, or a pivot at the model's center), the GPU), and
    under them, for a model with regions, the exploded view (on or off, and how far the regions move apart; *Put
    together* turns it off).
  * *Analyze*: looking into the model and measuring it. The section plane: the slice view, where the plane cuts, the
    side it removes and how, the lines of equal distance, the field the sheet shows, and folded under *Section
    style* its opacities, fills and colors (see `The section plane`_). Under *Measure*, the grid lines and rulers (folded under
    *Grid style*, their look), and the readout of the point probed (right click, *Probe here*): where it is, its region, the active
    domain's subdomain and functions there, and the nearest surface with its surface group.

  Many settings (the light's, the floor's reflection, the field of view and near clip, the section plane's look, the
  grid lines') have a small reset button after them while they differ from the default, which puts it back; *Reset
  the light* and *Reset the section style* do it for the whole group.

* **The CSG tree**, in the Tree mode and under the regions: the scene's bodies, each with the nodes it is made of, what
  each does and the names the text gives it. Clicking a node selects it, shows its line in the text and picks its surfaces
  in the frame, where they are highlighted as a click there highlights them (in the Create and Tree modes); Ctrl + click
  marks several, Shift + click marks the rows shown from the last one clicked (Ctrl + Shift adds them to the marks); a
  right click opens its menu (move, change or combine it, or delete it). Drag a node onto a combination or an overlay to move it
  into it, or onto another node to move it before that one. Under the tree, *Unused*: the values that are shapes the
  object does not use (not drawn), each with *Add to scene*.
* **The frame**, in the middle, with buttons for the front, side and top views, the camera's reset and the slice view,
  *Section* (lit while the section plane cuts), which drops down the section plane's controls over the frame,
  *Explode* (for a model with regions, lit while exploded), which drops down the exploded view's, and in its upper
  right corner the view shown (Shaded, Depth, X-ray, the cost views), a click away from the others, and beside it what
  the shaded view is colored by (on a row below when the frame is narrow). A right click in the frame opens its menu,
  in every mode: *Pick the part of the surface*, *Pick the surface* or *Pick the region* there (with Ctrl held, added
  to what is picked), which picks that way until another mode is chosen, and *Probe here*; in Create and Tree, it
  first picks the body there, and the menu is the body's. When the camera is inside the object, a badge under the
  buttons names the region it is in: plainly for one without bounds (the air around a part, a complement), in amber
  for a bounded one, with *Step outside*, which backs the camera away along its line of sight until the region is in
  view from outside. Surfaces seen from inside are drawn grayer and darker. A model with no bounds of its own (a
  complement, a plane) is framed, and has its floor, under its bounded regions.
* **The model's text and the messages**, under the frame, a tab each: Messages first (what was written, why not, a
  model's errors; select and copy any part of it, or Copy all, Clear), then each ``.ebg`` file the model reads.
* **The details**, on the right, show what is selected in the mode shown (View > Inspector and settings hides them):

  * *Create*: the form of the tile clicked (*Make*), and only it while it is open. With no form open, the selected
    node, which an operation's tile wraps, shown but not edited.
  * *Tree*: the selected node (what it does, its names, where it is written, the arguments of its call), a tile for
    each move and modifier, *Remove operation* and *Delete*, and, when the shape clicked is inside its body, its
    levels from the body down to it (a click on one selects it). This is the one place a shape's arguments are
    changed. A move's or a modifier's tile opens its form there, alone, until it is applied or closed.
  * *Regions*: the material clicked in the list (its name and properties), else the region whose name was clicked
    (its material, chosen or made, and the material's properties).
  * *Domain*: what is clicked in the steps. A subdomain: its regions, its values (its own, over those its regions'
    materials give it), and *Stop computing here*. A condition: its name (typed to rename it), shown, faded or hidden
    in the frame, the surfaces it holds (each taken out with *x*), its values (each changed, taken out, or added with
    *+ Add property*), *Copy* and *Delete*. A boundary: its two regions. Under it, what is picked, shown but not
    edited: the selected node (what it is and where it is written, not its arguments), its surface's label, and its
    region with its material, with *Edit in Regions*.
  * *Labels*: the surface clicked: its shape, its label and the label of the face clicked, each typed to set or
    change it (see `Labeling surfaces`_).
  * *Parameters*: the parameter double-clicked, or the new one, in a form: its name, value, group and description,
    and where it is read. (Elsewhere, *Create > Parameter* and *Make a parameter* open the same form as a dialog.)
  * *View* and *Analyze*: none; the frame takes the room.

The menus hold the rest: File (New or Ctrl + N, Open, Save, Save as, Close model; save the frame as an image, print
the view, Quit or Ctrl + Q; Q and Escape do not close the window), Edit (undo, redo), View (the panes, the theme and
the text size, the views), Create (a shape by family, a mesh from a file, a parameter, surface groups), Node (the selected node's menu, as a
right click on it gives, *Edit in the tree* and *Show in the text*), Model (making
regions, tidying the parameters, what a click picks, showing regions) and Help (a glossary of the words the studio
uses, the user guide's :ref:`Chap:Glossary` in short, and the keys). The studio's own dark and
light themes and Dear ImGui's three are under View > Theme. Every run opens with shadows and ambient occlusion, at
one ray per pixel (choices made in a run hold for the models opened in it); the theme, the text size, the panes' sizes
and the grid lines are kept between runs in
``$XDG_CONFIG_HOME/ebgstudio/studio.conf`` (``~/.config/ebgstudio/studio.conf`` without it). A question the window
asks (a name to give, say) opens a dialog.

The section plane
-----------------

The section plane (the frame's *Section* button, or the Analyze mode) cuts the model with a
plane: across x, y or z, or at any angle (its two angles, or its normal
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
in the text has the field's own undo). Closing the model, or quitting, asks first to save what is unsaved. A file
whose lines end in CRLF (as editors on Windows save them) is written with CRLF on every line, the lines the window adds
included; any other file is written with LF.

While the text typed does not read, a bar over the frame says why, the model shown is the last that read, and the
changes made from the panels wait: their places in the text are those of the text the model was read from. *Show the
text* opens it to fix; *Back to the last text that read* puts that text back, as one step Ctrl + Z takes back. A
change made from the panels is never written when it would leave the text unreadable.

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
takes back. File > New starts an empty model, a file with no ``object`` yet.

A model is built as a scene of **bodies**: each shape made is a body of its own, drawn at once, and bodies are combined
into one body by a union, a difference or an intersection, which is a body to combine again. The scene is the
object's top level: a union written in the ``object`` statement (``object union(ball, lid)``), or the regions of an
overlay; an object of one body is the scene of that body. It is not a node of its own: the tree lists its bodies.

* **The creator** (the Create mode) holds a palette of tiles, each a built-in with its icon, in families: primitives,
  polyhedra, quadrics, unbounded shapes, sweeps, meshes and fields, then the combinations, the moves and the
  modifiers. The search over it filters the tiles by name; hovering a tile shows its call and what it does.
* **A shape's tile** opens its form in the details panel (*Make*; under the palette when the details are hidden): its
  name and its arguments, filled in for the scene (placed at its middle, sized to it). *Add* makes it a new body; *Add & keep* makes it and keeps the form, with the next free
  name, to add another. The first shape of an empty model becomes its object. The mesh tile asks for a file first.
* **A primitive's tile dragged into the frame** adds the shape there at once, as a body: under the pointer, on the
  level plane through the point the camera looks at, sized to what the view shows there (an eighth of its height,
  rounded). It is selected, so the Tree mode's details show its arguments to fine-tune.
  **Create > Shape** lists the same shapes by family, and opens the same form as a dialog.
* **Combining bodies**: a click in the model selects the body clicked; Ctrl + click (in the model or the Tree mode) marks
  several. With two or more marked, a bar along the frame's foot offers *Union*, *Subtract* (the others taken from the
  first body marked) and *Intersect*, as the combination tiles do. The bodies become one, a value named after the
  operation (``union1 = union(ball, lid)``). A body that is already a union takes the others into its list instead, so
  a union grows rather than nesting; the same holds for an intersection, and for a difference marked first. The smooth
  combinations open a form for their radius. Shapes a combination reads that are defined further down the file move
  up with it, so the model still reads.
* **Move and modify**: with a node selected, a move or modifier tile (or the node's menu, a right click in the tree or
  on a body in the frame, the Node menu, or the tiles in the Tree mode's details) wraps it in the operation: ``translate(node, shift)``,
  ``offset(node, distance)``. A node of a named value is changed where the value is defined, so every use of it
  changes. In the Create and Tree modes a right click in the frame picks the body there and opens its menu, with what to pick
  there and *Probe here* for the viewer's probe; a right drag still zooms to the rectangle drawn.
* **Delete** (the Delete key, or the node's menu) takes the selected node out of what holds it, with everything under
  it, or, when the selected node is marked, every node marked, as one change that Ctrl + Z takes back. A combination
  whose operands all go goes too, and one left with a single operand becomes that operand; deleting the whole object
  leaves the model empty. When one of them cannot be taken out (the shape a difference subtracts from), nothing is,
  and Messages says why. In the Domain mode, the Delete key deletes the surface group being added to.
  **Remove operation (keep its shapes)** takes only the operation away: a move or a modifier gives way to its shape,
  and a combination's shapes take its place (a union of bodies comes apart into the bodies again).
* **Model > Make regions** makes the scene's bodies regions, an overlay with a region for each, named after it, for a
  model of several materials or a domain's subdomains.
* **The details** show the arguments of the call making the selected node (in the Tree mode), each in a field: type a new value and leave the field, and it is written into the text. A shape is edited
  there only: select it in the tree, in the text or in the frame. In the Create mode, an operation's form shows the operation's own
  arguments, never those of the node it wraps. Right-click a field to *Make a parameter* of its value: a param
  holding it, which the argument then reads.
* **Params**: *Create > Parameter* (or *+ New parameter* in the Parameters mode) adds one, in a group. The Parameters
  mode lists the params under their groups, each with its value, its description and where it is read. Double-click
  a name to edit the param in the details: its name (changed wherever it is read), its value, its group and
  its description. Drag a name onto another param to move it before that one, or onto a group's heading to move it to
  the group's end; *Tidy* (or **Model > Tidy parameters**) gathers the params into one block per group. A move that
  would put a param after a line reading it is refused, with the reason in Messages. A param nothing reads can be
  removed. A group is the comment heading the param's block of lines in the text, a description the comment ending
  its line (see :ref:`Chap:LanguageModels`).
* **Rename** a region by double-clicking its name in the Regions mode, or a material by typing a new name in its
  *name* field: everywhere the model's own files use it as that (the region's overlay, subdomains and selectors; the
  material's statement and regions), not in a file that includes the model. A name is one word of letters, digits and
  underscores: spaces typed in it become underscores (``outer nozzle`` is written ``outer_nozzle``).

Labeling surfaces
-----------------

A label names a surface, or one face of it, so that a condition can select it by name: the inlet and the outlet of a
duct whose walls are one surface in the Domain mode's step 2. A click in the frame, in the Labels mode, picks the
surface there, and the details show its shape and two fields: *Whole surface*, its label, and *Its xmax face* (the face
clicked, by the name the shape gives it: a box's ``xmin`` to ``zmax``, a cylinder's ``side``, ``cap1`` and ``cap2``).
Type a label and press Enter: it is written on the shape's call, ``box(...).label(xmax = "outlet")``, so that it
labels the shape wherever it is used, and a face's label is over the whole surface's there. A label typed over another
changes it in place, and *x* takes it off. A mesh's faces are labeled by its face parts instead (Ctrl + F, see
below). Renaming a label in the list renames it everywhere the model's files use it.

In the Domain mode, a condition's details add the surfaces of a label with *Add the surfaces labeled ...*:
``group inflow = label("inlet")``.

A change that makes the model wrong (a value that is not a number, a param that is not defined) is taken back, with the
reason in the messages. While the text typed in the source pane does not read, the model shown is the one it last read,
and the builder changes nothing until the error in the text is fixed.

Making surface groups
---------------------

A domain is what one computation runs on: its subdomains, the regions it computes in, and its surface groups, the
surfaces it gives conditions (an inlet, a wall, a held potential), each with the values of its condition. They can be
written in the setup file, or made in the Domain mode's four steps, in order:

1. **Where it computes.** A model with no domain shows a stub at the top, *domain1*, written with its first
   subdomain; *+* names a domain and writes it empty instead. Each region the computation runs in gets a subdomain:
   *+ Compute here* beside it writes one, named after it. A subdomain's values (its own, over its regions'
   materials') are in the details when it is clicked, and the frame highlights its regions.
2. **Its boundaries.** The surfaces of the regions it computes in, each pair of regions listed once: a region's outer
   surface (between it and the outside) or the contact between two regions, even where it is hidden inside the
   object. *+ New condition* gives a boundary a condition of its own (a surface group of every surface between the
   two regions, ``interface(a, b)``, named after them); *Add to ...* gives it an existing one. *Show in frame*
   colors the boundaries, each in its swatch's color; a click on one shows it alone, a contact inside the object
   included.
3. **Its conditions.** Click one: the details show its name (typed to rename it), the surfaces it holds, and its
   values, a key and a value each (``temperature`` and ``400``), written into its line:
   ``group metal_outer = interface(metal, outside) { temperature = 400 }``, and the frame highlights its
   surfaces. *Show in frame* colors the frame by condition. For a condition that is not one boundary, *Add surfaces by picking them in the frame* picks surfaces
   by clicking them (Ctrl + click picks more; a right click picks the whole surface or the region there; ``]`` and
   ``[`` step the last pick out to the levels above it and back) and adds them with *Add*, whose choice also adds the
   picked pieces' parts, their whole surfaces, their regions' surfaces, or every surface between their two regions.
   *Add the surfaces labeled ...* in its details adds every surface of a label (see `Labeling surfaces`_).
4. **Check.** Complete once every boundary has a condition; File > Save writes the model, and
   ``ebgstudio check --domain`` confirms it.

A model can have several domains, one per computation on it (electrostatics and flow, say), each with its own
subdomains, surface groups and values; the same region can be in several, under the same name or not. *+* beside the
domain's name makes another (written empty at the end of the file opened), and the combo there switches between
them: the four steps are always those of the domain shown.

For two overlapping spheres of different materials in an overlay, regions ``metal`` and ``insulation``: *+ Compute
here* beside each; *+ New condition* on each of the three boundaries (the metal's outer surface, the insulation's,
and their contact inside them); then the values of each condition in the details.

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

Model > Pick the next piece in no group turns the camera to the next piece of surface
that is in no surface group, and *Add every surface in no group* puts every such piece into the current group: a domain is complete when there are none
(``ebgstudio check --domain``). Model > Picking shows the viewer's picking: the pieces picked, the probe, and how a
click picks.

What it writes
--------------

Each change is written into the model's files at once, in the language, so that the files stay the model:

* A clicked surface is written by its label: ``label("inlet")``. A shape or part with no label is named first (the
  window asks), and the label is written after the shape's call in the file it is in: ``.label(cap1 = "inlet")``.
* A level above a shape is written by the value that makes it: ``surfaces(frame)``. A level no value makes on its own
  is named first (the window asks): its call moves to a value of that name, on a line before the statement that held
  it, and the name takes its place (``region core = union(frame, bolts)`` becomes ``region core = assembly``, after
  a new line ``assembly = union(frame, bolts)``, say). A value used in several places is not written for one of them, since it would select
  all of them. One member of a collection (an object of a BVH union a program builds) is not written, nor is
  one sphere of a sphere cloud (a part the language does not name): the language names neither.
* Only the edited domain's block is rewritten, in the canonical form (see :ref:`Chap:StudioCommands`), its subdomains
  and unchanged surface groups as written; a domain made in the window is added at the end of the file opened.
* Ctrl + Z and Ctrl + Y undo and redo what it wrote. Just before writing, it checks that no file changed on disk
  since it was read, and writes none if one did; a write that cannot write all its files writes none of them.
