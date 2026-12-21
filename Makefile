# Copyright 2026 Alex313031
#
# Microsoft nmake build of metapad with the Visual C++ command line tools.
# Run it from a Visual Studio x86 "Developer Command Prompt".
# GNU Make does not read this file; it uses "GNUmakefile" instead.
#
#   nmake                   Release build of both editions
#   nmake metapad           Only metapad.exe (the RichEdit edition)
#   nmake metapad_le        Only metapad_le.exe (the LE edition, plain edit control)
#   nmake DEBUG=1           Debug build
#   nmake clean             Remove this configuration's output directory
#
# Output goes to out\nmake\x86\<Debug|Release>\
#
# 32 bit only. The sources use GWL_WNDPROC and DWL_MSGRESULT and keep pointers
# in 32 bit integers, so the 64 bit compiler rejects them.

!IFNDEF ARCH
!IFDEF VSCMD_ARG_TGT_ARCH
ARCH = $(VSCMD_ARG_TGT_ARCH)
!ELSE
ARCH = x86
!ENDIF
!ENDIF

!IF "$(ARCH)" != "x86"
!ERROR metapad only builds for 32 bit x86; use the x86 developer prompt, not $(ARCH).
!ENDIF

!IFDEF DEBUG
CONFIG = Debug
!ELSE
CONFIG = Release
!ENDIF

SRCDIR = src
OUTDIR = out\nmake\x86\$(CONFIG)

# The two editions are the same sources built with a different define, so each
# gets its own object directory.
FULL_OBJDIR = $(OUTDIR)\obj\metapad
LE_OBJDIR   = $(OUTDIR)\obj\metapad_le
FULL_TARGET = $(OUTDIR)\metapad.exe
LE_TARGET   = $(OUTDIR)\metapad_le.exe

FULL_OBJECTS = \
    $(FULL_OBJDIR)\metapad.obj \
    $(FULL_OBJDIR)\cencode.obj \
    $(FULL_OBJDIR)\cdecode.obj \
    $(FULL_OBJDIR)\metapad.res

LE_OBJECTS = \
    $(LE_OBJDIR)\metapad.obj \
    $(LE_OBJDIR)\cencode.obj \
    $(LE_OBJDIR)\cdecode.obj \
    $(LE_OBJDIR)\metapad.res

SOURCES = $(SRCDIR)\metapad.c $(SRCDIR)\cencode.c $(SRCDIR)\cdecode.c
HEADERS = $(SRCDIR)\resource.h $(SRCDIR)\version.h $(SRCDIR)\cencode.h \
          $(SRCDIR)\cdecode.h

RC_DEPS = $(SRCDIR)\metapad.rc $(SRCDIR)\resource.h $(SRCDIR)\version.h \
          $(SRCDIR)\metapad.manifest $(SRCDIR)\*.ico \
          $(SRCDIR)\*.bmp $(SRCDIR)\*.cur

# The sources are ANSI, so no /DUNICODE, and metapad.c is written in code page
# 1252: say so, or a system with another code page misreads it.
# The C runtime is linked statically (/MT, /MTd below), so the exe does not
# need the Visual C++ redistributable.
CFLAGS  = /nologo /W3 /I$(SRCDIR) /DWIN32 /D_WINDOWS /D_MBCS /D_CRT_SECURE_NO_WARNINGS \
          /source-charset:windows-1252 /execution-charset:windows-1252
RCFLAGS = /nologo /i $(SRCDIR)

# Subsystem version: Windows XP, the lowest this linker accepts. The MinGW and
# gn-legacy builds are the ones that go down to Windows 2000 and NT 4.0.
#
# metapad.rc only embeds metapad.manifest for MinGW and Clang, because this
# linker writes a manifest of its own and a second one is an error. So the
# linker is given the file to merge into the one it embeds.
LDFLAGS = /NOLOGO /SUBSYSTEM:WINDOWS,5.01 \
          /MANIFEST:EMBED /MANIFESTINPUT:$(SRCDIR)\metapad.manifest
LIBS    = kernel32.lib user32.lib gdi32.lib comdlg32.lib advapi32.lib \
          shell32.lib comctl32.lib

!IFDEF DEBUG
CFLAGS  = $(CFLAGS) /Od /Zi /MTd /D_DEBUG
RCFLAGS = $(RCFLAGS) /d _DEBUG
LDFLAGS = $(LDFLAGS) /DEBUG
!ELSE
CFLAGS  = $(CFLAGS) /O2 /Gy /MT /DNDEBUG
LDFLAGS = $(LDFLAGS) /OPT:REF /OPT:ICF
!ENDIF

all: metapad metapad_le

metapad: $(FULL_TARGET)

metapad_le: $(LE_TARGET)

$(FULL_TARGET): $(FULL_OBJDIR) $(FULL_OBJECTS)
	link $(LDFLAGS) /PDB:$(OUTDIR)\metapad.pdb /OUT:$@ $(FULL_OBJECTS) $(LIBS)

$(LE_TARGET): $(LE_OBJDIR) $(LE_OBJECTS)
	link $(LDFLAGS) /PDB:$(OUTDIR)\metapad_le.pdb /OUT:$@ $(LE_OBJECTS) $(LIBS)

# One rule per edition: all the sources in one compiler run. An inference rule
# cannot do this, because both editions build the same .c files.
$(FULL_OBJDIR)\metapad.obj $(FULL_OBJDIR)\cencode.obj $(FULL_OBJDIR)\cdecode.obj: $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) /DUSE_RICH_EDIT /c /Fo$(FULL_OBJDIR)\ /Fd$(FULL_OBJDIR)\vc.pdb $(SOURCES)

$(LE_OBJDIR)\metapad.obj $(LE_OBJDIR)\cencode.obj $(LE_OBJDIR)\cdecode.obj: $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) /DNO_RICH_EDIT /c /Fo$(LE_OBJDIR)\ /Fd$(LE_OBJDIR)\vc.pdb $(SOURCES)

$(FULL_OBJDIR)\metapad.res: $(RC_DEPS)
	rc $(RCFLAGS) /d USE_RICH_EDIT /fo $@ $(SRCDIR)\metapad.rc

$(LE_OBJDIR)\metapad.res: $(RC_DEPS)
	rc $(RCFLAGS) /d NO_RICH_EDIT /fo $@ $(SRCDIR)\metapad.rc

$(FULL_OBJDIR):
	if not exist "$(FULL_OBJDIR)" mkdir "$(FULL_OBJDIR)"

$(LE_OBJDIR):
	if not exist "$(LE_OBJDIR)" mkdir "$(LE_OBJDIR)"

clean:
	if exist "$(OUTDIR)" rmdir /s /q "$(OUTDIR)"
