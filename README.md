# usvg #

usvg? μsvg? micro-svg?

C++ SVG library: reading, writing, modifying, and rendering.  Does not support entire SVG specification but should handle most documents correctly.

### Features ###

* basic CSS support, including dynamic styling
* SVG font support
* [extension mechanism](svgnode.h#L100) enabling custom behavior - used by [ugui](https://github.com/styluslabs/ugui) to implement a SVG-based GUI
* dirty rectangle/damage tracking
* preserves document structure, including unrecognized attributes and elements

Also includes the 2D graphics layer used by usvg and [ugui](https://github.com/styluslabs/ugui) (moved from ulib, history preserved):
* [geom.h](geom.h) - Point, Rect, Transform2D, etc.
* [path2d.h](path2d.h) - Path2D
* [color.h](color.h) - Color, Gradient
* [painter.h](painter.h) - Painter: wrapper for nanovgXC (GL and software backends; disable w/ `NO_PAINTER_GL`, `NO_PAINTER_SW`, and nanovg_sw_utils w/ `NO_PAINTER_SWU`)
* [image.h](image.h) - Image: PNG/JPEG decode (stb_image) and encode (stb_image_write, w/ miniz deflate for PNG unless `NO_MINIZ`)

### Example ###

On Linux, clone [Write](https://github.com/styluslabs/Write), then `cd usvg && make` to generate `build/Release/usvgrender`.  Run `usvgrender <somefile>.svg` to render with the software renderer to <somefile>_xc_out.png (default rasterizer) and <somefile>_out.png (scanline rasterizer), and save SVG to <somefile>_out.svg.  This will also compare the rendered image to <somefile>_ref.png if present.  Fonts are loaded with `--font [<name>=]<file.ttf>` (first one is the default font); if none are given, Write's `scribbleres/fonts/Roboto-Regular.ttf` is used if found, otherwise text is not rendered.

Tests (parsing, CSS, bounds, saving, and rendering against reference images) are in Write's [scribbletest](https://github.com/pbsurf/scribbletest) (`svgtest.cpp` and `usvg/`), run by `WriteTest` (`cd syncscribble && make DEBUG=1 test`, or `WriteTest --usvg` for just these tests).

The makefile currently only supports Linux, but adding other platforms is straightforward - see Makefile in  [nanovgXC](https://github.com/styluslabs/nanovgXC)

## Dependencies ##

* https://github.com/styluslabs/ulib - utilities (platformutil.h, stringutil.h, fileutil.h, threadutil.h)
* https://github.com/styluslabs/nanovgXC - rendering
* [pugixml](https://github.com/zeux/pugixml) - XML reading and writing
* [stb](https://github.com/nothings/stb) libraries - stb_image, stb_image_write for image I/O
* [miniz](https://github.com/richgel999/miniz) - optional, for better PNG compression
