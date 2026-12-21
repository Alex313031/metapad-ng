# Copyright 2026 Alex313031
#
# GNU Make build of metapad with MinGW-w64 (GCC or Clang).
# GNU Make picks this file over "Makefile", which is for Microsoft nmake.
#
#   make                        Release build of both editions
#   make metapad                Only metapad.exe (the RichEdit edition)
#   make metapad_le             Only metapad_le.exe (the LE edition, plain edit control)
#   make DEBUG=1                Debug build
#   make CROSS=                 Use the plain gcc/windres on PATH
#   make clean                  Remove this configuration's output directory
#
# Output goes to out/mingw/x86/<Debug|Release>/
#
# 32 bit only. The sources use GWL_WNDPROC and DWL_MSGRESULT and keep pointers
# in 32 bit integers, so a 64 bit compiler rejects them.

# Toolchain prefix. Defaults to 32 bit MinGW-w64, which works both for cross
# builds from Linux and for native MinGW-w64 installs on Windows.
CROSS   ?= i686-w64-mingw32-
CC      := $(CROSS)gcc
WINDRES := $(CROSS)windres

ifdef DEBUG
  CONFIG := Debug
else
  CONFIG := Release
endif

MACHINE := $(shell $(CC) -dumpmachine)
ifeq ($(filter i386-% i486-% i586-% i686-%,$(MACHINE)),)
  $(error metapad only builds for 32 bit x86, and $(CC) targets '$(MACHINE)')
endif

SRCDIR := src
OUTDIR := out/mingw/x86/$(CONFIG)

# The two editions are the same sources built with a different define, so each
# gets its own object directory.
FULL_OBJDIR := $(OUTDIR)/obj/metapad
LE_OBJDIR   := $(OUTDIR)/obj/metapad_le
FULL_TARGET := $(OUTDIR)/metapad.exe
LE_TARGET   := $(OUTDIR)/metapad_le.exe

SOURCES := metapad.c cencode.c cdecode.c
FULL_OBJECTS := $(SOURCES:%.c=$(FULL_OBJDIR)/%.o) $(FULL_OBJDIR)/metapad.res.o
LE_OBJECTS   := $(SOURCES:%.c=$(LE_OBJDIR)/%.o) $(LE_OBJDIR)/metapad.res.o

# Everything the resource script pulls in. windres reads the manifest, icons,
# bitmaps and cursor itself, so they have to be listed by hand.
RC_DEPS := $(addprefix $(SRCDIR)/,metapad.rc resource.h version.h \
           metapad.manifest metapad.ico eye3.ico toolbar.bmp drop_arrow.bmp \
           linkhand.cur)

# The sources are ANSI, so no -DUNICODE / -municode. No -D_MBCS either:
# MinGW-w64's tchar.h has no multibyte mapping, and with it defined the
# _tcs* names are left without a function behind them.
CPPFLAGS := -I$(SRCDIR)
# The warnings turned off are the ones the upstream sources trip by the dozen.
CFLAGS   := -Wall -Wno-missing-braces -Wno-unknown-pragmas -Wno-parentheses \
            -Wno-unused-variable -Wno-unused-but-set-variable \
            -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast \
            -Wno-misleading-indentation
# Subsystem (and OS) version stamped into the exe: 4.0, so that it loads on
# Windows NT 4.0 and Windows 2000 as well as everything later.
LDFLAGS  := -mwindows -static \
            -Wl,--major-os-version=4,--minor-os-version=0 \
            -Wl,--major-subsystem-version=4,--minor-subsystem-version=0
RCFLAGS  := -I$(SRCDIR)
LIBS     := -lcomctl32 -lcomdlg32 -lgdi32 -lshell32 -ladvapi32

ifdef DEBUG
  CPPFLAGS += -D_DEBUG
  CFLAGS   += -Og -g2
  RCFLAGS  += -D_DEBUG
else
  CPPFLAGS += -DNDEBUG
  CFLAGS   += -O2 -g0
  LDFLAGS  += -s
endif

# GNU Make on Windows runs recipes through cmd.exe unless it finds sh.exe on
# PATH; cmd.exe is the one that leaves the quotes in the echo below.
ifeq ($(shell echo "check_quotes"),"check_quotes")
  mkdir_p = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
  rm_rf   = if exist "$(subst /,\,$(1))" rmdir /s /q "$(subst /,\,$(1))"
else
  mkdir_p = mkdir -p "$(1)"
  rm_rf   = rm -rf "$(1)"
endif

.PHONY: all metapad metapad_le clean

all: metapad metapad_le

metapad: $(FULL_TARGET)

metapad_le: $(LE_TARGET)

$(FULL_TARGET): $(FULL_OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(FULL_OBJECTS) $(LIBS)

$(LE_TARGET): $(LE_OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(LE_OBJECTS) $(LIBS)

$(FULL_OBJDIR)/%.o: $(SRCDIR)/%.c | $(FULL_OBJDIR)
	$(CC) $(CPPFLAGS) -DUSE_RICH_EDIT $(CFLAGS) -MMD -MP -c $< -o $@

$(LE_OBJDIR)/%.o: $(SRCDIR)/%.c | $(LE_OBJDIR)
	$(CC) $(CPPFLAGS) -DNO_RICH_EDIT $(CFLAGS) -MMD -MP -c $< -o $@

$(FULL_OBJDIR)/metapad.res.o: $(RC_DEPS) | $(FULL_OBJDIR)
	$(WINDRES) $(RCFLAGS) -DUSE_RICH_EDIT $(SRCDIR)/metapad.rc -O coff -o $@

$(LE_OBJDIR)/metapad.res.o: $(RC_DEPS) | $(LE_OBJDIR)
	$(WINDRES) $(RCFLAGS) -DNO_RICH_EDIT $(SRCDIR)/metapad.rc -O coff -o $@

$(FULL_OBJDIR) $(LE_OBJDIR):
	$(call mkdir_p,$@)

clean:
	$(call rm_rf,$(OUTDIR))

# Header dependencies written by -MMD
-include $(FULL_OBJECTS:.o=.d) $(LE_OBJECTS:.o=.d)
