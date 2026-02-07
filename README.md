## PDF Canvas
> A minimal PDF drawing engine written in C, giving you explicit control over dependencies.

`pdfcanvas` is a low-level PDF generation library that treats PDF as what it really is: a self-describing object database + stack based graphics virtual machine.

`pdfcanvas` is built for developers who want:
* Direct access to PDF's graphics and content stream model.
* Predictable Output.
* A small, dependency-free core.

## Prerequisites

- Zig (master or >= 0.16.0-dev)

Zig is used as the primary C compiler toolchain, build system, and test runner.

Building this project with other toolchains (e.g. gcc/clang) is possible; however, since the test suite is written in Zig, running the tests requires Zig.


### Building the Library

To build the library, use the following commands:

```bash
zig build
```

This will generate the static library `libpdfcanvas.a` in the `zig-out/lib/` directory by default or `libpdfcanvas.so` if `-Dshared=true` flag is set to generate a shared library.

### Testing the library
Currently the library only supports snapshot testing via Zig:
```bash
zig build test-snapshot
```
**NOTE**: Use `--summary` flag to control information displayed on test run. For example `--summary all`.


## Usage Guide

### Minimal Example
To create a simple PDF file with a red line:

```c
#include "pdfcanvas.h"

int main(void) {
    pdfcanvas_t* pdf = pdfcanvas_create("out.pdf");
    pdfcanvas_begin_page(pdf, 600, 400);

    pdfcanvas_set_stroke_rgb(pdf, 1, 0, 0);
    pdfcanvas_set_line_width(pdf, 3);

    pdfcanvas_move_to(pdf, 50, 50);
    pdfcanvas_line_to(pdf, 300, 300);
    pdfcanvas_stroke(pdf);

    pdfcanvas_end_page(pdf);
    pdfcanvas_destroy(pdf);
    return 0;
}
```
