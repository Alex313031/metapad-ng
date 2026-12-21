# Copyright 2026 Alex313031
#
# GNU Make build of metapad with MinGW-w64 (GCC or Clang).
# GNU Make picks this file over "Makefile", which is for Microsoft nmake.
#
#   make                        Release build of metapad.exe (Unicode, RichEdit)
#   make all                    All four editions
#   make metapad_le             LE edition (plain edit control), Unicode
#   make metapad_ansi           ANSI build of the RichEdit edition
#   make metapad_le_ansi        ANSI build of the LE edition
#   make DEBUG=1                Debug build
#   make CROSS=x86_64-w64-mingw32-    64 bit build
#   make CROSS=                 Use the plain gcc/windres on PATH
#   make clean                  Remove this configuration's output directory
#
# Output goes to out/mingw/<x86|x64|...>/<Debug|Release>/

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

# Name the output directory after the compiler's target architecture.
MACHINE := $(shell $(CC) -dumpmachine)
ifneq ($(filter x86_64-%,$(MACHINE)),)
  ARCH := x64
else ifneq ($(filter i386-% i486-% i586-% i686-%,$(MACHINE)),)
  ARCH := x86
else
  ARCH := $(firstword $(subst -, ,$(MACHINE)))
endif

# Subsystem (and OS) version stamped into the exe: 4.0, so that the 32 bit exe
# loads on Windows NT 4.0 and Windows 2000 as well as everything later. 64 bit
# Windows starts at 5.02 (XP x64 / Server 2003).
ifeq ($(ARCH),x86)
  SUBSYS_MAJOR := 4
  SUBSYS_MINOR := 0
else
  SUBSYS_MAJOR := 5
  SUBSYS_MINOR := 2
endif

SRCDIR := src
INCDIR := $(SRCDIR)/include
RESDIR := $(SRCDIR)/res
OUTDIR := out/mingw/$(ARCH)/$(CONFIG)

# w32crt.c is left out: it is the entry point for the MSVC builds that link
# without the C runtime.
SOURCES := encoding.c external_viewers.c file_load.c file_save.c file_utils.c \
           metapad.c settings_load.c settings_save.c strings.c utils.c

# Everything the resource script pulls in. windres reads the manifest, icons,
# bitmaps and cursor itself, so they have to be listed by hand.
RC_DEPS := $(SRCDIR)/metapad.rc $(wildcard $(INCDIR)/*.h) $(wildcard $(RESDIR)/*)

CPPFLAGS := -I$(INCDIR)
# -fcommon: include/globals.h defines the globals in a header, with no
# "extern", so every object has its own copy for the linker to merge. GCC has
# refused that by default since version 10.
# The -Wno-* flags are for the type mismatches the upstream sources are full
# of, which Visual C++ accepts and GCC 14 and later treat as errors.
CFLAGS   := -fcommon -Wall -Wno-incompatible-pointer-types -Wno-int-conversion \
            -Wno-missing-braces -Wno-unknown-pragmas -Wno-parentheses \
            -Wno-unused-variable -Wno-unused-but-set-variable \
            -Wno-pointer-sign -Wno-misleading-indentation
LDFLAGS  := -mwindows -static \
            -Wl,--major-os-version=$(SUBSYS_MAJOR),--minor-os-version=$(SUBSYS_MINOR) \
            -Wl,--major-subsystem-version=$(SUBSYS_MAJOR),--minor-subsystem-version=$(SUBSYS_MINOR)
# BUILD_ICON_SMALL picks res/metapad.small.ico, as the Visual Studio project does.
RCFLAGS  := -I$(SRCDIR) -I$(INCDIR) -DBUILD_ICON_SMALL
LIBS     := -lcomctl32 -lcomdlg32 -lgdi32 -lshell32 -ladvapi32 -lole32

ifdef DEBUG
  CPPFLAGS += -D_DEBUG
  CFLAGS   += -Og -g2
  RCFLAGS  += -D_DEBUG -DDEBUG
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

# The four editions are one set of sources built with different defines, so
# each gets its own object directory.
#   $(1) = name of the exe and of the make target
#   $(2) = defines, for the compiler and for windres
#   $(3) = extra link flags
# UNICODE is the only switch for a Unicode build; include/framework.h derives
# _UNICODE from it. -municode makes the runtime call wWinMain.
define EDITION
$(1)_OBJDIR  := $$(OUTDIR)/obj/$(1)
$(1)_OBJECTS := $$(SOURCES:%.c=$$($(1)_OBJDIR)/%.o) $$($(1)_OBJDIR)/metapad.res.o

.PHONY: $(1)
$(1): $$(OUTDIR)/$(1).exe

$$(OUTDIR)/$(1).exe: $$($(1)_OBJECTS)
	$$(CC) $$(LDFLAGS) $(3) -o $$@ $$($(1)_OBJECTS) $$(LIBS)

$$($(1)_OBJDIR)/%.o: $$(SRCDIR)/%.c | $$($(1)_OBJDIR)
	$$(CC) $$(CPPFLAGS) $(2) $$(CFLAGS) -MMD -MP -c $$< -o $$@

$$($(1)_OBJDIR)/metapad.res.o: $$(RC_DEPS) | $$($(1)_OBJDIR)
	$$(WINDRES) $$(RCFLAGS) $(2) $$(SRCDIR)/metapad.rc -O coff -o $$@

$$($(1)_OBJDIR):
	$$(call mkdir_p,$$@)

-include $$($(1)_OBJECTS:.o=.d)
endef

.DEFAULT_GOAL := metapad

$(eval $(call EDITION,metapad,-DUSE_RICH_EDIT -DUNICODE,-municode))
$(eval $(call EDITION,metapad_le,-DNO_RICH_EDIT -DUNICODE,-municode))
$(eval $(call EDITION,metapad_ansi,-DUSE_RICH_EDIT,))
$(eval $(call EDITION,metapad_le_ansi,-DNO_RICH_EDIT,))

.PHONY: all clean

all: metapad metapad_le metapad_ansi metapad_le_ansi

clean:
	$(call rm_rf,$(OUTDIR))
