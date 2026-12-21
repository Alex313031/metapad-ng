«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»

                              Metapad 3.7.2

                    The Ultimate Notepad Replacement

                               Dec 2026

«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»«§»

              (C) Copyright Alex313031,         2026-2026
              (C) Copyright SoBiT Corp,         2021-2024
              (C) Copyright Mario Rugiero,      2013
              (C) Copyright Alexander Davidson, 1999-2011


## Contents
--------
- What?
- Why?
- How?
- Distribution
- Installation
- Building
- Changelog
- Contact
- Disclaimer
- License


## What?
If you are like me, one of the most useful programs for everyday use is
Microsoft Notepad. I realized that Notepad was quite powerful and did
almost everything I wanted in a simple text editor. Yet I found the UI
to be unlike most 32-bit Windows applications and actually quite poor...

Metapad is a small, fast (and completely free) text editor for all
Windows versions 95 and up with similar features to Microsoft Notepad
but with many extra features and enhancements. It was designed to
completely replace Notepad since it includes all of Notepad's features
and much, much more.


## Why?
I created this program as a personal project. I was simply annoyed with
the poor usability of Notepad and it was clear that Microsoft wasn't
ever going to improve it (although their latest versions now have some
minor improvements). I was pleased with the outcome of Metapad (I
actually renamed notepad.exe to notepadx.exe and use Metapad instead of
Notepad) so I decided to release it as freeware.


## How?
Metapad was created (as was Notepad) in pure ANSI C with the Win32 API.
It contained around 1200 lines of code as of version 1 and now has about
9000 lines as of v3.7. As of 2021, it is actually smaller and faster
than Notepad is. Unlike some other so-called Notepad replacements,
Metapad actually loads in an instant. (Those other programs tend to
approach 1 or 2MB instead of being under 200KB and are written using C++
with MFC or even, gasp!, Visual Basic.)


## Distribution
Metapad is distributed in two flavors: regular and LE (Light Edition)
The regular version uses a RichEdit control whereas LE uses the older
but slightly speedier Edit control. LE may be slightly faster for some
operations but it does not have the following features:
 - Multiple undo/redo
 - Show hyperlinks option
 - Drag & drop text editing
 - Insert/overwrite mode switching

The full release archive contains the following:
metapad/    - Contains the regular metapad executable
metapadLE/  - Contains the LE (Light Edition) metapad executable
ANSI/       - All of the above, but without full Unicode support
                 (these builds are currently recommended for Win9x/Me)
UPX/        - All of the above, but with even smaller filesizes
unicows.dll - Required for running Unicode metapad builds on Win9x/Me
README.txt  - You are reading it
LICENSE.txt - GNU GPL v3


## Installation
Metapad was designed to completely replace Notepad. To see how you can
install Metapad to replace Notepad see the metaFAQ page on the Metapad
web site (see contact information at the end of this document).

Metapad can also be used as a portable application. In this case,
no installation is required - the executable is ready for action!

## Changelog
See [CHANGELOG.md](CHANGELOG.md).

## Building
To build metapad from source, you need Microsoft Visual Studio 2010.
(It may be possible to build with future versions but this is untested.)
Build steps:
 - Install Visual Studio 2010 and its included library and header files
 - Download the latest source code from `github.com/sobitcorp/metapad`
 - Open the solution file `metapad-master.sln`
 - Choose a build configuration and run `Build Solution`
 - The resulting executable file is ready to use on Windows 2000 and up!

For compatibility with Windows 95 and up, the executable file above must
be further hex-edited as there is currently no automation for this.
(This can be done in metapad with `Edit > Replace` ;)
 - Change the PE subsystem version 5.0 -> 4.0:
      `\X001000000002000004000000000000000500000000000000\`  to
      `\X001000000002000004000000000000000400000000000000\`
 - Change a DLL reference:
      `MSVCR100.dll`                                         to
      `MSVCRT.DLL\0\0`

Note that the source also includes the following directories:
 - `assets/old/` - Contains obsolete instructions of historical interest only.
 - `unix/` - Contains makefiles for building with mingw by a previous
      maintainer. These are untested. Feel free to contribute :)

## Help
When submitting bugs or asking questions please make sure to check
this online FAQ beforehand:

        http://liquidninja.com/metapad/faq.html

Submit bugs for this fork to:

        https://github.com/Alex313031/metapad-ng/issues


### Disclaimer
Metapad is freeware and is freely distributable in its unmodified zip
file. Use it at your own risk. The authors and contributors cannot
be held responsible for any problems encountered while using this
software.

### License
This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
