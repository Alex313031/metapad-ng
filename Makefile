# Copyright 2026 Alex313031
#
# NMAKE Makefile for building metapad with MSVC.
#
# A thin wrapper around msbuild and metapad-master.sln. Run it with nmake from
# a Visual Studio x86 "Developer Command Prompt":
#
#     nmake                  Release build of metapad (Unicode, RichEdit)
#     nmake all              all four editions
#     nmake le               LE edition (plain edit control), Unicode
#     nmake ansi             ANSI build of the RichEdit edition
#     nmake le_ansi          ANSI build of the LE edition
#     nmake DEBUG=1          the same targets, as Debug builds
#     nmake clean
#
# GNU make ignores this file in favor of GNUmakefile (the MinGW build).
#
# 32 bit only: the project has no other platform than Win32. The MinGW and
# gn-legacy builds do 64 bit.
#
# The project links without the default libraries, against msvcrt.lib and (in
# the Unicode configurations) unicows.lib, with src\w32crt.c as the entry
# point. Neither library comes with a current Visual Studio in a form that
# links that way, so this needs the setup described in
# assets\old\VisualStudio2010_setup.txt, or the project's link settings changing.

SOLUTION = metapad-master.sln
MSBUILD  = msbuild /nologo /m /v:minimal
PLATFORM = Win32

# The configurations are named <Debug|Release>[_LE][_ANSI].
!IFDEF DEBUG
BASE = Debug
!ELSE
BASE = Release
!ENDIF

metapad:
	$(MSBUILD) $(SOLUTION) /p:Configuration=$(BASE) /p:Platform=$(PLATFORM)

le:
	$(MSBUILD) $(SOLUTION) /p:Configuration=$(BASE)_LE /p:Platform=$(PLATFORM)

ansi:
	$(MSBUILD) $(SOLUTION) /p:Configuration=$(BASE)_ANSI /p:Platform=$(PLATFORM)

le_ansi:
	$(MSBUILD) $(SOLUTION) /p:Configuration=$(BASE)_LE_ANSI /p:Platform=$(PLATFORM)

all: metapad le ansi le_ansi

clean:
	$(MSBUILD) $(SOLUTION) /t:Clean /p:Configuration=$(BASE) /p:Platform=$(PLATFORM)
	$(MSBUILD) $(SOLUTION) /t:Clean /p:Configuration=$(BASE)_LE /p:Platform=$(PLATFORM)
	$(MSBUILD) $(SOLUTION) /t:Clean /p:Configuration=$(BASE)_ANSI /p:Platform=$(PLATFORM)
	$(MSBUILD) $(SOLUTION) /t:Clean /p:Configuration=$(BASE)_LE_ANSI /p:Platform=$(PLATFORM)
