# Camera rendering

Call `renderer.beginCamera2D(camera, viewportSize)` before drawing world objects,
then `renderer.endCamera2D()` before drawing screen-space UI.

All point, line, polygon, triangle, rectangle, circle, ellipse, and texture draw
and fill methods apply the active camera's position and zoom. Composite shapes
are transformed only once. Without an active camera, coordinates are unchanged.

Pass world-space positions and sizes directly; do not manually apply camera
transforms before drawing. Texture source rectangles remain in texture pixels.
The transform affects geometry, not the existing point or outline thickness.
`clear()` and `present()` are unaffected by the camera.

The camera must remain alive until `endCamera2D()`. Use the same viewport size
for rendering and `Camera2D::applyBounds()`.
