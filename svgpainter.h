#pragma once
#include "svgnode.h"
#include "painter.h"

class SvgPainter
{
public:
  struct ExtraState
  {
    float fillOpacity = 1.0;
    float strokeOpacity = 1.0;
    const SvgFont* svgFont = NULL;
    Painter::TextAlign textAnchor = Painter::AlignLeft;
    Path2D::FillRule fillRule = Path2D::WindingFill;
    const SvgNode* fillServer = NULL;
    const SvgNode* strokeServer = NULL;
    const SvgAttr* dashServer = NULL;
    const SvgAttr* fontFamily = NULL;
    Color currentColor = Color::NONE;
  };

  Painter* p;
  std::vector<ExtraState> extraStates;
  ExtraState& extraState() { return extraStates.back(); }
  // stacks for glyph coordinates
  std::vector<real> textX;
  std::vector<real> textY;
  Path2D textPath;
  real textPathOffset = 0;
  Transform2D initialTransform;
  Transform2D initialTransformInv;
  Rect dirtyRect;
  int insideUse = 0;
  std::vector<const SvgUse*> useStack;  // <use> nodes being drawn or bounded, to detect recursive references

  SvgPainter(Painter* _p) : p(_p) {}
  void drawNode(const SvgNode* node, const Rect& dirty = Rect());
  std::vector<GlyphPosition> glyphPositions(const SvgText* node);
  // font metrics for text node (see Painter::textMetrics) - line height is the spacing of lines of <text>;
  //  sampleWidth is width of a sample string, to detect changes (e.g. font family or weight) not affecting
  //  vertical metrics (0 for SVG fonts)
  void textMetrics(const SvgText* node, real* ascent, real* descent, real* lineh, real* sampleWidth = NULL);
  Rect nodeBounds(const SvgNode* node);

  static std::string breakText(const SvgText* node, real maxWidth);
  static void elideText(SvgText* textnode, real maxWidth);
  static Rect calcDirtyRect(const SvgNode* node);
  static void clearDirty(const SvgNode* node);
  // render document to w x h image (scaled to fit, transparent background) w/ SW renderer; RGBA, not premultiplied
  static Image toImage(const SvgDocument* doc, int w, int h, int painterFlags = Painter::NO_TEXT);

private:
  void initPainter();
  void applyParentStyle(const SvgNode* node, bool forBounds = false);
  void applyStyle(const SvgNode* node, bool forBounds = false);
  Brush gradientBrush(const SvgGradient* gradnode, const SvgNode* dest);
  void resolveFont(SvgDocument* doc);  //, const char* families);

  void draw(const SvgNode* node);
  void _draw(const SvgDocument* node);
  //void _draw(const SvgG* node);
  void _draw(const SvgPath* node);
  void _draw(const SvgImage* node);
  void _draw(const SvgUse* node);
  void _draw(const SvgText* node);
  void _draw(const SvgCustomNode* node);
  void drawChildren(const SvgContainerNode* node);
  void drawPattern(const SvgPattern* pattern, const Path2D* path);

  Point drawTextTspans(const SvgTspan* node, Point pos,
      real* lineh, Rect* boundsOut = NULL, std::vector<GlyphPosition>* glyphPos = NULL);
  Point drawTextText(const SvgTspan* node, Point pos,
      real* lineh, Rect* boundsOut, std::vector<GlyphPosition>* glyphPos);

  Rect bounds(const SvgNode* node, bool parentstyle = false);
  Rect _bounds(const SvgDocument* node);
  //Rect _bounds(const SvgContainerNode* node);
  Rect _bounds(const SvgPath* node);
  Rect _bounds(const SvgImage* node);
  Rect _bounds(const SvgUse* node);
  Rect _bounds(const SvgText* node);
  Rect _bounds(const SvgCustomNode* node);
  Rect childrenBounds(const SvgContainerNode* node);
};
