#include "svgparser.h"
#include "svgpainter.h"
#include "svgwriter.h"

#define PLATFORMUTIL_IMPLEMENTATION
#include "ulib/platformutil.h"

#define STRINGUTIL_IMPLEMENTATION
#include "ulib/stringutil.h"

#define FILEUTIL_IMPLEMENTATION
#include "ulib/fileutil.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define FONTSTASH_IMPLEMENTATION
#include "fontstash.h"

#define NANOVG_SW_IMPLEMENTATION
#include "nanovg.h"
#include "nanovg_sw.h"

// usvgrender: render SVG file w/ software renderer (w/ and w/o XC rasterizer) and save SVG; see usage below

static Image paintDoc(SvgDocument* doc, int paintflags, const std::string& outpngfile)
{
  Image image(doc->width().value, doc->height().value);
  Painter painter(paintflags, &image);  //SRGB_AWARE  //| Painter::CACHE_IMAGES
  painter.beginFrame();
  painter.fillRect(painter.deviceRect, Color::WHITE);
  SvgPainter(&painter).drawNode(doc);  //, dirty);
  painter.endFrame();

  auto buff = image.encodePNG();
  FileStream pngout(outpngfile.c_str(), "wb");
  pngout.write(buff.data(), buff.size());
  pngout.close();
  return image;
}

static int usage()
{
  PLATFORM_LOG("Usage: usvgrender [--font [<name>=]<file.ttf>]... <file.svg>\n"
      "  Renders <file>.svg to <file>_xc_out.png (XC rasterizer) and <file>_out.png (scanline rasterizer), compares\n"
      "  latter to <file>_ref.png if present, and saves SVG to <file>_out.svg\n"
      "  --font  load font file, w/ name for font-family (default: file name w/o extension); first font loaded is\n"
      "          the default font; if no --font, Write's scribbleres/fonts/Roboto-Regular.ttf is used if found\n");
  return -100;
}

int main(int argc, char* argv[])
{
  const char* svgfile = NULL;
  std::vector<std::pair<std::string, std::string>> fonts;  // name, file
  for(int ii = 1; ii < argc; ++ii) {
    if(strcmp(argv[ii], "--font") == 0 && ii + 1 < argc) {
      std::string arg = argv[++ii];
      size_t eq = arg.find('=');
      if(eq != std::string::npos)
        fonts.emplace_back(arg.substr(0, eq), arg.substr(eq + 1));
      else
        fonts.emplace_back(FSPath(arg).baseName(), arg);
    }
    else if(argv[ii][0] == '-' || svgfile)
      return usage();
    else
      svgfile = argv[ii];
  }
  if(!svgfile || strlen(svgfile) < 5)
    return usage();
  std::string filebase(svgfile, strlen(svgfile)-4);
  std::string refpngfile = filebase + "_ref.png";
  std::string outpngfile = filebase + "_out.png";
  std::string outsvgfile = filebase + "_out.svg";

  int res = 0;
  Painter::initFontStash(FONS_SUMMED);  //FONS_SDF
  if(fonts.empty()) {
    // fallback: font from Write repo, relative to executable (build/<config>/) or to current dir (usvg/)
    const char* rel = "scribbleres/fonts/Roboto-Regular.ttf";
    for(FSPath f : {FSPath(FSPath(argv[0]).parentPath(), std::string("../../../") + rel), FSPath(std::string("../") + rel)}) {
      if(f.exists()) {
        fonts.emplace_back("sans", f.path);
        break;
      }
    }
  }
  int nfonts = 0;
  for(auto& font : fonts) {
    if(Painter::loadFont(font.first.c_str(), font.second.c_str()))
      ++nfonts;
    else
      PLATFORM_LOG("Unable to load font %s\n", font.second.c_str());
  }
  if(!nfonts)
    PLATFORM_LOG("Warning: no fonts loaded, so text will not be rendered (use --font <file.ttf>)\n");

  SvgDocument* doc = SvgParser().parseFile(svgfile);

  Painter boundsPaint(Painter::PAINT_NULL);
  SvgPainter boundsCalc(&boundsPaint);
  doc->boundsCalculator = &boundsCalc;

  paintDoc(doc, Painter::PAINT_SW, filebase + "_xc_out.png");
  Image image = paintDoc(doc, Painter::PAINT_SW | Painter::SW_NO_XC, outpngfile);

  std::string refpngbuff;
  readFile(&refpngbuff, refpngfile.c_str());
  Image refpng = Image::decodeBuffer((const unsigned char*)refpngbuff.data(), refpngbuff.size());

  if(refpngbuff.empty())
    PLATFORM_LOG("Reference image %s not found\n", refpngfile.c_str());
  else if(refpng != image)
    PLATFORM_LOG("Failed: rendered image does not match %s\n", refpngfile.c_str());
  else
    PLATFORM_LOG("Rendered image matches %s\n", refpngfile.c_str());

  SvgWriter::DEBUG_CSS_STYLE = true;
  XmlStreamWriter xmlwriter;
  SvgWriter(xmlwriter).serialize(doc);
  xmlwriter.saveFile(outsvgfile.c_str());

  delete doc;
  return res;
}
