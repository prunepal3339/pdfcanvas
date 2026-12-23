# PDF Canvas API Documentation

This document provides a detailed overview of the `pdfcanvas` API, including its functions and their purposes.

## Lifecycle
### `pdfcanvas_t* pdfcanvas_create(const char* path);`
- **Purpose**: Creates a new PDF document and initializes the library.
- **Parameters**: 
  - `path`: The file path where the PDF will be saved.
- **Returns**: A pointer to the `pdfcanvas_t` context.

### `void pdfcanvas_destroy(pdfcanvas_t* ctx);`
- **Purpose**: Finalizes and writes the PDF document to disk, releasing all resources.
- **Parameters**: 
  - `ctx`: The `pdfcanvas_t` context to destroy.

## Document
### `void pdfcanvas_begin_page(pdfcanvas_t* ctx, float width, float height);`
- **Purpose**: Starts a new page in the PDF document.
- **Parameters**: 
  - `width`: The width of the page.
  - `height`: The height of the page.

### `void pdfcanvas_end_page(pdfcanvas_t* ctx);`
- **Purpose**: Ends the current page and writes its content to the PDF.

## State
### `void pdfcanvas_save(pdfcanvas_t* ctx);`
- **Purpose**: Saves the current graphics state.

### `void pdfcanvas_restore(pdfcanvas_t* ctx);`
- **Purpose**: Restores the last saved graphics state.

## Transforms
### `void pdfcanvas_translate(pdfcanvas_t* ctx, float tx, float ty);`
- **Purpose**: Applies a translation transformation.
- **Parameters**: 
  - `tx`: Translation in the x-direction.
  - `ty`: Translation in the y-direction.

### `void pdfcanvas_scale(pdfcanvas_t* ctx, float sx, float sy);`
- **Purpose**: Applies a scaling transformation.
- **Parameters**: 
  - `sx`: Scaling factor in the x-direction.
  - `sy`: Scaling factor in the y-direction.

### `void pdfcanvas_rotate(pdfcanvas_t* ctx, float radians);`
- **Purpose**: Applies a rotation transformation.
- **Parameters**: 
  - `radians`: The angle of rotation in radians.

## Path
### `void pdfcanvas_begin_path(pdfcanvas_t* ctx);`
- **Purpose**: Begins a new path.

### `void pdfcanvas_move_to(pdfcanvas_t* ctx, float x, float y);`
- **Purpose**: Moves the current point to the specified coordinates.
- **Parameters**: 
  - `x`: X-coordinate.
  - `y`: Y-coordinate.

### `void pdfcanvas_line_to(pdfcanvas_t* ctx, float x, float y);`
- **Purpose**: Draws a line from the current point to the specified coordinates.
- **Parameters**: 
  - `x`: X-coordinate.
  - `y`: Y-coordinate.

### `void pdfcanvas_curve_to(pdfcanvas_t* ctx, float x1, float y1, float x2, float y2, float x3, float y3);`
- **Purpose**: Draws a cubic Bézier curve.
- **Parameters**: 
  - `x1`, `y1`: First control point.
  - `x2`, `y2`: Second control point.
  - `x3`, `y3`: End point.

### `void pdfcanvas_close_path(pdfcanvas_t* ctx);`
- **Purpose**: Closes the current path.

### `void pdfcanvas_rect(pdfcanvas_t* ctx, float x, float y, float w, float h);`
- **Purpose**: Adds a rectangle to the current path.
- **Parameters**: 
  - `x`, `y`: Bottom-left corner of the rectangle.
  - `w`: Width of the rectangle.
  - `h`: Height of the rectangle.

## Paint
### `void pdfcanvas_set_stroke_rgb(pdfcanvas_t* ctx, float r, float g, float b);`
- **Purpose**: Sets the stroke color using RGB values.
- **Parameters**: 
  - `r`, `g`, `b`: Red, green, and blue components (0.0 to 1.0).

### `void pdfcanvas_set_fill_rgb(pdfcanvas_t* ctx, float r, float g, float b);`
- **Purpose**: Sets the fill color using RGB values.
- **Parameters**: 
  - `r`, `g`, `b`: Red, green, and blue components (0.0 to 1.0).

### `void pdfcanvas_set_line_width(pdfcanvas_t* ctx, float w);`
- **Purpose**: Sets the line width.
- **Parameters**: 
  - `w`: Line width.

### `void pdfcanvas_stroke(pdfcanvas_t* ctx);`
- **Purpose**: Strokes the current path.

### `void pdfcanvas_fill(pdfcanvas_t* ctx);`
- **Purpose**: Fills the current path.

### `void pdfcanvas_fill_stroke(pdfcanvas_t* ctx);`
- **Purpose**: Fills and strokes the current path.

## Styles
### `void pdfcanvas_set_line_cap(pdfcanvas_t* ctx, pdfcanvas_linecap_t cap);`
- **Purpose**: Sets the line cap style.
- **Parameters**: 
  - `cap`: Line cap style (butt, round, or square).

### `void pdfcanvas_set_line_join(pdfcanvas_t* ctx, pdfcanvas_linejoin_t join);`
- **Purpose**: Sets the line join style.
- **Parameters**: 
  - `join`: Line join style (miter, round, or bevel).

### `void pdfcanvas_set_miter_limit(pdfcanvas_t* ctx, float limit);`
- **Purpose**: Sets the miter limit for sharp corners.
- **Parameters**: 
  - `limit`: Miter limit value.

## Raw Commands
### `void pdfcanvas_emit_raw(pdfcanvas_t* ctx, const char* raw);`
- **Purpose**: Emits raw PDF commands directly to the content stream.
- **Parameters**: 
  - `raw`: Raw PDF command string.

## Font Selection
### `int pdfcanvas_set_font(pdfcanvas_t* ctx, const char* font_name);`
- **Purpose:** Registers and selects a PDF Base 14 font.
- **Parameters**:
  - `font_name`: Name of the Base 14 font to register or select.
- **Returns**:
  - 0: on success.
  - -1: on failure: Unsupported font or font registration limit reached.


## Text Object Management

### `void pdfcanvas_begin_text(pdfcanvas_t* ctx);`

- **Purpose**: Begins a PDF text object, enabling text-related PDF operators. Does nothing if a text object is already active.

### `void pdfcanvas_end_text(pdfcanvas_t* ctx);`

- **Purpose**: Ends the current PDF text object. Does nothing if no text object is active.

## Text State

### `void pdfcanvas_text_set_font_size(pdfcanvas_t* ctx, float size);`

- **Purpose**: Sets the font size for subsequent text rendering operations.
- **Parameters**:
  - `size`: Font size in PDF user-space units.

### `void pdfcanvas_text_set_position(pdfcanvas_t* ctx, float x, float y);`

- **Purpose**: Moves the current text position by the specified horizontal and vertical offsets relative to the current text line matrix.
- **Parameters**:
  - `x`: Horizontal displacement.
  - `y`: Vertical displacement.

### `void pdfcanvas_text_set_leading(pdfcanvas_t* ctx, float leading);`

- **Purpose**: Sets the vertical distance between successive text lines. This value is used by `pdfcanvas_text_new_line()`.
- **Parameters**:
  - `leading`: Text leading value in PDF user-space units.

### `void pdfcanvas_text_new_line(pdfcanvas_t* ctx);`

- **Purpose**: Moves the text position to the beginning of the next text line using the current leading value.

## Text Rendering

### `void pdfcanvas_show_text(pdfcanvas_t* ctx, const char* text);`

- **Purpose**: Renders a string at the current text position using the active font and font size. Special PDF string characters are escaped before being written to the content stream.
- **Parameters**:
  - `text`: Null-terminated string to render.

### `void pdfcanvas_draw_text(pdfcanvas_t* ctx, const char* text, float x, float y);`

- **Purpose**: Convenience function that begins a text object, positions the text, renders the provided string, and ends the text object.
- **Parameters**:
  - `text`: Null-terminated string to render.
  - `x`: Horizontal text displacement.
  - `y`: Vertical text displacement.
