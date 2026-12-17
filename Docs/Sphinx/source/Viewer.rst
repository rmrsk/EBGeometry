.. _Chap:Viewer:

The viewer
==========

``Render::view()`` opens a window on a shape (see :ref:`Chap:ImplemRender` for the calls). Every example
that builds a shape ends by opening one, and ``ebgstudio`` opens one on a model. This page describes the
window: moving around, picking and looking inside, and, for an object of regions, the panel that shows its
regions and domains and edits their surface groups. The window is one front end of ``Render::Viewer``, which a
program can put in a window of its own, with the same keys (see :ref:`Chap:ImplemRender`).

.. contents:: On this page
   :local:
   :depth: 1

Moving around
-------------

The window opens with a camera fitted to the shape's box. Drag to orbit the camera, Ctrl + drag to pan, and
the wheel to zoom; 1, 2 and 3 look from the front, the side and the top, and R puts the camera, the light and
what is picked back as the window opened.

A drag orbits about the camera's target, unless a pivot is set: . sets it to the point of the surface under the
cursor (over the background, back to the target), without moving the view, and the drag then turns the camera about
it, marked by a small white square. A program can also have every drag orbit about the point of the surface it grabs
(``setOrbitAboutGrab()``), which then becomes the pivot, and set the pivot itself with ``setPivot()`` and
``resetPivot()``; the studio's camera panel offers both. Anything that places the camera (R, 1, 2, 3, a double-click, a zoom to a
rectangle, the slice view) sets the pivot back to the target.

While the camera moves, the window shows a quick preview: one ray per pixel and no shadows, at a resolution
it adapts so that the preview stays fluid. Once the camera rests, it refines in the background, first at full
resolution without shadows, then with the full settings. Moving the camera, or clicking, stops the
refinement at once, so the window always answers. The window can be resized, and renders at its size in
pixels.

An overlay at the top left shows the frame (its size and time, the hits) and what is picked, then a row of
menus of keys (F1 to F6, or Tab to step through them), each listing its keys with what they set now. H shows
or hides the menu, and D adds details: the numbers of regions, surfaces and parts, coordinates, and the
frame's ray statistics. The axes are drawn at the bottom left, and in a cost view a colorbar at the bottom
right. The keys are also printed, in the same groups, when the window opens.

Picking and looking inside
--------------------------

A click (the left button, without dragging) picks the object under the cursor: a tape's leaf (so that a
drilled solid's outer surface and its hole are picked apart), a member of a BVH union, or a mesh as a whole,
whose face is named too; any other shape, a fused composition among them, is picked as a whole. What is
picked is tinted gold and outlined, and its id, point and normal are printed; a click on the background
clears it. Shift and a click on two surfaces measures the distance between them, and a right click probes the
point under the cursor: its position, and the shape's value there.

To look inside:

* **See through.** T makes the picked surface see-through, so that what is behind or inside it can be picked;
  Shift + T makes every surface opaque again. Shift and the wheel step through the surfaces under the cursor,
  deeper when rolled up and back when rolled down, seeing through those in front of the one stepped to. Y peels the
  whole frame a layer at a time: every ray shows its next surface, and Shift + Y goes back.
* **Near clip.** Home pushes the camera's near clip away from the eye, so that whatever is nearer than it is not seen
  (nor picked), End brings it back, and Ctrl + Home takes it away; the camera and what it looks at stay put, so the
  camera orbits around the same point as before. Each step is a twentieth of the camera's distance to its target (with
  Shift, a hundredth), and Alt and the wheel step it too. It works with the section plane, the peeling, the
  see-through surfaces and the exploded view; the slice view shows the plane without it, and gives it back on leaving.
* **Section plane.** X cuts the shape with a plane across x, then y, then z; Ctrl + X removes the cut, N
  keeps the other side, ghosts each side and shows both sides solid in turn, Shift + X sees through the cut
  (or through the side N draws, or makes it opaque), and Page Up, Page Down and Ctrl + wheel move it (Ctrl + Shift +
  wheel in fine steps): Page Up and the wheel rolled up away from the eye, into the scene, whichever side is kept (a plane seen edge-on moves along
  its normal). The steps follow the zoom: a fraction of the view's height, or of the shape's size when the view is
  larger, so that zoomed in on a detail of a large shape the plane moves within what is seen. I draws lines of equal
  distance on the plane, spaced to the view. Shift + N shows a clean cutaway:
  only the opaque cut face, filled by what it cuts.
* **Slice view.** Z shows only the section plane, flat on screen and seen square from the removed side, like a CT
  scan: opaque everywhere in the shape's box, a view of regions filled by material, with the contours, so that nothing
  behind it shows. The wheel or Up and Down move the plane through the object (Shift + Up, Down in fine steps, all
  following the zoom, + and - included), and a
  drag (or a middle drag) pans.
* **Exploded view.** For a view of regions, Ctrl + E moves the regions apart from the middle, as in an assembly
  drawing, each by the distance of its box's center from the middle times a factor (0.5 at first), so that nested and
  touching parts are seen apart. Ctrl + Shift + wheel (with no section plane, which takes it for its fine steps), or
  Ctrl + + and Ctrl + -, set the factor, which the status line
  shows and the panel can type. The regions are still picked and grouped as they are where they belong. Its frames
  are marched, so slower than the regions' own.
* **Other views.** M cycles the views: shaded, x-ray, and the costs of finding hits and of finding crossings
  (see :ref:`Chap:Rendering`).

.. _Sec:ViewerKeys:

The keys
--------

.. list-table::
   :header-rows: 1
   :widths: 25 75

   * - Key
     - Action
   * - Drag; middle drag, Ctrl + drag; wheel
     - Orbit the camera; pan it (a drag with the wheel pressed, or with Ctrl held on a touchpad); zoom. The wheel zooms towards the point under the cursor: the eye and the target
       move towards it together, so that it stays under the cursor and the camera then orbits and pans around
       what is looked at. Over the background, the wheel zooms towards the target.
   * - 1, 2, 3; O; R
     - Look from the front, the side, the top (pressed again: from the back, the other side, the bottom); switch
       between perspective and orthographic; reset the camera, the light and the picked surfaces.
   * - +, -; double-click; .
     - A narrower or wider field of view; center the camera on the point under the cursor; orbit about the point
       under the cursor from now on, the view kept (over the background: about the target again).
   * - Home, End; Shift + Home, End; Alt + wheel; Ctrl + Home, End
     - The near clip: push it away from the eye, or bring it back, by a twentieth of the camera's distance to its
       target a step; the same by a hundredth; by a fiftieth a wheel step (rolled up pushes it away, as the wheel
       zooms in); take it away. The camera menu shows it while it is on. R puts back the near clip the window opened
       with.
   * - Right drag; Ctrl + right drag; right click
     - Zoom to the rectangle drawn; move the light; probe the point under the cursor (on a surface, or on the section plane in front of it):
       its position and the shape's value there, and for a view of regions the region it is in, the active
       domain's subdomain and functions there, and the nearest surface with its surface group. A right click on
       the background clears it.
   * - Up, Down; Left, Right
     - A stronger or weaker light; less or more ambient light (the light from the sky, which lights the sides the
       light does not reach).
   * - Ctrl + Left, Right
     - Less or more fill light (a second, weaker light from the camera's other side, which lights the sides the
       light leaves dark).
   * - Shift + Up, Down; Shift + Left, Right
     - Stronger or weaker highlights; broader or tighter ones.
   * - M; Shift + M
     - Cycle the view: shaded, x-ray, cost of ``firstHit()``, cost of ``firstCrossing()``, depth; backwards.
   * - P
     - Cycle the coloring: by normal, uniform, by primitive.
   * - S, A, F
     - Shadows, ambient occlusion, the floor on or off.
   * - B; Shift + B
     - The next look of the backdrop and the floor; the previous one. In order: the sky, a dark background, a gradient
       without a floor, only the shadow on a gradient, a light grid, a white studio backdrop, a mirror floor, a dark
       grid, a blueprint, a light mirror floor. A floor turned off with F stays off.
   * - Ctrl + Up, Down
     - More or fewer rays per pixel, from 1 x 1 to 8 x 8.
   * - G
     - Render on the GPU or the CPU (when the window has a device view).
   * - X; Ctrl + X; Shift + X; N
     - Cut with a section plane across x, then y, then z, through the box's center (a plane the settings turn
       on comes first); remove the cut; see through the cut face and the plane to the surfaces behind them, or
       make them opaque again; keep the other side, then each side with the other ghosted (drawn translucent
       in front of it), then both sides solid (the plane shows outside the shape only), five in turn. While N
       draws the other side, Shift + X makes it opaque where it is ghosted and ghosted where it is solid, until the
       next N.
   * - Shift + N
     - A clean cutaway, as a CAD section shows it: the section plane on (across x, if there was none), the other
       side left out, and on the plane only the opaque cut face, filled by what it cuts (for a view of regions,
       the material of each region, and nothing outside the visible regions), with its contour: no sheet, no lines
       of equal distance. Shift + N again goes
       back to the settings before it.
   * - Ctrl + wheel, Page Up, Page Down; Ctrl + Shift + wheel
     - Move the section plane away from the eye (rolled up, Page Up) or back towards it, in coarse steps; in fine
       ones.
   * - U
     - The axis planes through the origin, drawn over the image: all three, the one facing the camera most, or
       none.
   * - Z
     - The slice view: only the section plane, flat on screen, seen square from the removed side, without the floor
       and shadows, and opaque everywhere in the shape's box (a view of regions filled by material there), so that
       nothing behind it shows. The wheel or Up and Down move the plane, away when rolled up or with Up (Shift + Up, Down in
       fine steps), a drag pans,
       + and - zoom, and X and N turn the view with the plane. Z again or Ctrl + X leave it with the camera as it was; O leaves it with that camera in
       perspective; R with the camera the window opened with.
   * - I
     - Lines of equal distance on the section plane: off, as the settings set them, then every 1/20, 1/50 or
       1/100 of the view's height where the plane is looked at (rounded to 1, 2 or 5 times a power of ten), which
       follow the zoom and the field of view: zoomed in, they are drawn closer. Where they would crowd together on screen (far along a
       plane seen at a slant), every second line is left out, as often as needed.
   * - Click; Shift + click; Ctrl + click
     - Pick the object under the cursor; mark a point to measure from or to. For a view of regions, a click
       picks what the panel's pick mode picks, and Ctrl + click adds to what is picked, or takes out again.
   * - Shift + wheel
     - Step through the surfaces under the cursor, deeper when rolled up and back when rolled down, seeing through
       those in front.
   * - ]; [
     - For a view of regions: step the last pick out to the level above it, or back in (also the two keys right
       of P, for a keyboard that puts the brackets behind another key). Picking faces: a wider or narrower crease
       angle, or brush.
   * - Ctrl + F
     - In ebgstudio: pick a mesh's faces for its parts, with a fill to a crease angle, then with a brush, then not
       (see :ref:`Chap:StudioViewer`).
   * - Y; Shift + Y
     - Peel the whole frame: every ray shows its next surface (entering or leaving, a cut face too), with what lies
       in front of it left out; Shift + Y goes back a layer. R peels nothing again.
   * - T; Shift + T
     - See through the picked surface, or make it opaque again; make every surface opaque.
   * - C; W
     - Print the camera and settings as C++, to paste into a program (for a view of regions, also the active
       domain's setup); save the frame as a PPM image in the working directory.
   * - K; L
     - For a view of regions: color by the next kind of key (material, region, surface group, surface label,
       surface, part, interface); show only the surfaces of the picked surface's key, or everything again.
   * - V; Shift + V; Ctrl + V
     - For a view of regions: show one region at a time, in turn, then all; hide the picked region; show every
       region.
   * - Ctrl + E; Ctrl + Shift + wheel; Ctrl + +, Ctrl + -
     - For a view of regions: the exploded view on or off (at the last factor, 0.5 at first), each region moved away
       from the middle by its box's distance from it times the factor; the factor larger or smaller, by 0.05 a wheel
       step, by 0.1 a key (with Shift, 0.01). The panel's Explode button and its - and + do the same, and Type types
       the factor; R turns it off.
   * - E; Shift + E
     - For a view of regions with domains, what the section plane shows, in turn, after the visible regions' it
       shows at first: the whole active domain (each point its own subdomain's function, so that the zero line is
       every boundary and interface); each subdomain's function alone, what a cut-cell code cuts for it; then the
       visible regions' again. Where the
       domain shown does not compute, the plane is filled gray; Shift + E draws its lines there too, in another
       color.
   * - Enter; Shift + Enter; Ctrl + Enter; Backspace; J; Delete
     - For a view of regions, the panel's buttons: add what is picked to the current surface group; add the
       picked pieces' whole surfaces; add the interfaces between their two regions; remove them from the
       current surface group; make the next surface group current (or start one past the last); delete the
       current surface group.
   * - Tab, Shift + Tab; F1 to F6
     - Show the next or the previous menu of keys; show one: camera, rendering, section, picking, regions,
       window. Every key works whichever menu is shown.
   * - H; D; Esc, Q
     - Show or hide the menu; show or hide details; close the window.

Regions and domains: the panel
------------------------------

A view of regions (a ``RegionView``, see :ref:`Chap:ImplemRegions`) gets a panel at the top left, used with
the mouse; the menus move to the top right. The panel names things in words ("Surface 1, between core
(copper) and jacket (PTFE)"), and its ``[Show details]`` button, like D, adds their numbers. A click on the
panel away from its buttons picks the surface behind it. From the top:

**Domains.** Each registered domain is listed on a line. A click on one makes it the active domain, tints
and outlines the surfaces of its regions, and lists its subdomains under it; a click on a subdomain highlights
its boundary. ``[Hide]`` and ``[Only]`` hide a subdomain's or the domain's regions, or show only them, and
``[Show all regions]`` shows every region again. With the domain shown alone, the cost views (M) time the domain's own object
instead of the whole one's, when the program gave the window each domain's own shape (``ebgstudio`` does): rays
stop at the first surface of the domain's regions and pass through the regions kept around them, so the cost
shown is what a solver of that domain pays.

**Color by, and Pick.** A "Color by" row sets what the surfaces are colored by: material, region, surface
group, surface label, surface, part, interface, the normal, or one color. A swatch beside each region and
surface group shows its color; colors given to names replace the palette's (colored by region, a region with no
color of its own takes its material's color, given or from the palette, so that it looks as it does colored by
material), and colored by surface group, a surface in none is gray. A "Pick" row sets what a click picks: the part of the surface clicked (a cylinder's
cap, a box's face), or the region there, with all its surfaces.

**What is picked.** Each picked part is listed with its surface, the regions on its two sides and its
surface group, with an ``[x]`` to take it out, and is highlighted and outlined along its own edges. The
outline is drawn once the camera rests, with the refined frames: while it moves, the picked parts are only tinted, so
that the window keeps up. ``[Pick nothing]`` clears the list.

**Levels.** ``]`` steps the last pick out, one level at a time: from the part clicked to the whole surface,
to the member of a collection (an object of a BVH union) and the collection, to the shape, and through each
composition holding it up to the whole object; ``[`` steps back in. Compositions covering the same surfaces
(a translated union) are one level. The highlight follows, and the status line and the panel say the level:
where it is among the levels, what it is (a union, a transform), its label, the name of the value that makes
it in a model ``ebgstudio`` opened, and how many surfaces it holds. Ctrl and a click on a surface inside a
picked level takes the level out; elsewhere it adds a pick, which ``]`` and ``[`` then step. The buttons add a
level as they add a part, as every surface of it. Buttons add what is picked to the current surface group, each saying how
many of the object's pieces it takes in: what is picked, the whole pieces with all their parts, all of their
surfaces, all surfaces of their regions, or everything between their two regions; another removes them.

**Regions.** Each region has a box a click cycles through shown ``[x]``, translucent ``[~]`` and off
``[ ]``, and a click on its name highlights every surface it touches. Above them, a list of what else hides
or fades surfaces (keys seen through, a key shown alone, surface groups translucent or hidden, the camera
inside a region) with ``[Make all opaque]``, which undoes all of it but the regions' boxes and the camera.

**Surface groups.** The active domain's surface groups are listed with their selectors. A click on one makes
it current and highlights its surfaces. Its buttons cycle its surfaces through ``[Translucent]``, ``[Hide]``
(not drawn, casting no shadow) and ``[Show]``; ``[Rename]`` lets its name be typed (Enter keeps it, Esc
cancels); ``[Copy]`` makes a new surface group with the same selectors; ``[Delete]`` removes it, and a
selector's ``[x]`` removes the selector. A surface is in the first surface group that holds it, so a
selector whose pieces an earlier one holds says so. ``[+ New surface group]`` starts one, its name typed
first, and ``[Add remaining surfaces]`` puts every surface no other selector holds in the current one.

**Unassigned pieces.** Last, the panel counts the object's pieces of surface: those found, those possible
but not found, and those in no surface group, or only partly in one. ``[Next unassigned]`` picks the next of
these and turns the camera to it, and ``[List]`` lists every piece, a click picking a found one. A domain is
complete when none is left unassigned.

:ref:`Chap:ExampleMaterials` opens this panel on a cable with two domains.
