# usvg test; uses shared Makefile fragments from ulib/make

# if source contains ../ paths, this should be the <current> directory; if ../../, <parent>/<current>; etc.
# - this ensures object files remain under build directory
TOPDIR = usvg
MARCH = -march=native
EXCEPTIONS = 0
WARN_FLAGS = -Wshadow -Wno-unused-function

include ../ulib/make/shared.mk

TARGET = usvgtest
#TARGET = svgconcat
SOURCES = \
  svgnode.cpp \
  svgstyleparser.cpp \
  svgparser.cpp \
  svgpainter.cpp \
  svgwriter.cpp \
  cssparser.cpp \
  test/usvgtest.cpp
#  test/svgconcat.cpp

SOURCES += \
  ../pugixml/src/pugixml.cpp \
  ../ulib/geom.cpp \
  ../ulib/image.cpp \
  ../ulib/path2d.cpp \
  ../ulib/painter.cpp \
  ../nanovgXC/src/nanovg.c \

#SOURCES += \
#  ../miniz/miniz.c \
#  ../miniz/miniz_tdef.c \
#  ../miniz/miniz_tinfl.c

INC = . .. ../nanovgXC/src
INCSYS = ../pugixml/src ../stb
DEFS = PUGIXML_NO_XPATH PUGIXML_NO_EXCEPTIONS NO_PAINTER_GL NO_PAINTER_SWU NO_MINIZ

LIBS =

# fonts embedded as C arrays (see ulib/make/embed.mk)
EMBED = test/Roboto-Regular.ttf
include ../ulib/make/embed.mk

include ../ulib/make/unix.mk
