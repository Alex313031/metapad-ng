/****************************************************************************/
/*                                                                          */
/*   metapad 3.7.2+                                                         */
/*                                                                          */
/*   Copyright (C) 2026-2026 Alex313031                                     */
/*   Copyright (C) 2021-2024 SoBiT Corp                                     */
/*   Copyright (C) 2013 Mario Rugiero                                       */
/*   Copyright (C) 1999-2011 Alexander Davidson                             */
/*                                                                          */
/*   This program is free software: you can redistribute it and/or modify   */
/*   it under the terms of the GNU General Public License as published by   */
/*   the Free Software Foundation, either version 3 of the License, or      */
/*   (at your option) any later version.                                    */
/*                                                                          */
/*   This program is distributed in the hope that it will be useful,        */
/*   but WITHOUT ANY WARRANTY; without even the implied warranty of         */
/*   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the          */
/*   GNU General Public License for more details.                           */
/*                                                                          */
/*   You should have received a copy of the GNU General Public License      */
/*   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */
/*                                                                          */
/****************************************************************************/

// For setting program version constants, i.e. bumping version/copyright.

#ifndef VERSION_H_
#define VERSION_H_

// Macro to convert to string
#if !defined(_STRINGIZER_)
 #define _STRINGIZER_
 #define _STRINGIZER(in) #in
 #define STRINGIZE(in)   _STRINGIZER(in)
  // Wide-string variant: L ## "x" -> L"x". Two levels so the argument expands
 // before the L## paste widens the resulting narrow literal.
 #define _WIDEN(in) L##in
 #define WIDEN(in)  _WIDEN(in)
#endif // !defined(_STRINGIZER_)

// Builds "major.minor.build" from a binary's own numbers; each version.h
// defines its VERSION_STRING with this. Always a narrow string, in the Unicode
// build too: it is pasted into the table in strings.c, which is narrow in
// every build, and a wide literal cannot be joined to a narrow one.
#ifndef _VERSION
 // Run stringizer above
 #define _VERSION(major, minor, build) STRINGIZE(major.minor.build)
#endif // _VERSION

// Adhere to semver -> semver.org
#define MAJOR_VERSION 3
#define MINOR_VERSION 7
#define BUILD_VERSION 2

#define VERSION_STRING _VERSION(MAJOR_VERSION, MINOR_VERSION, BUILD_VERSION) // e.g. "3.7.2"

#ifdef USE_RICH_EDIT
 #define VI_KIND		""
#else
 #define VI_KIND		" Lite"
#endif

#ifdef UNICODE
 #define VI_BUILD	""
#else
 #define VI_BUILD " ANSI"
#endif

#define VI_PRODUCTNAME "Metapad"
#define VI_NAME		     "metapad"
// The name each build system gives the exe of this edition: metapad.exe,
// metapad_le.exe, metapad_ansi.exe, metapad_le_ansi.exe.
#ifdef USE_RICH_EDIT
 #define VI_FILE_KIND ""
#else
 #define VI_FILE_KIND "_le"
#endif
#ifdef UNICODE
 #define VI_FILE_BUILD ""
#else
 #define VI_FILE_BUILD "_ansi"
#endif
#define VI_INTERNALNAME VI_NAME VI_FILE_KIND VI_FILE_BUILD
#define VI_FILENAME    VI_INTERNALNAME ".exe"
#define VI_FULLNAME	   VI_PRODUCTNAME VI_KIND VI_BUILD
#define VI_VER		     VERSION_STRING
#define VI_VERSYNC	   "3.7"
#define VI_VERVI	     MAJOR_VERSION, MINOR_VERSION, BUILD_VERSION, 0
#define VI_COPY		     "\251 2026 Alex313031, 2021-2024 SoBiT Corp, 2013 Mario Rugiero, 1999-2011 Alexander Davidson"
#define VI_TRADEMARK   "GPL-3"
#define VI_BUILDER	   "Alex313031"

#endif // VERSION_H_
