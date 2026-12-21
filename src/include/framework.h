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

// Master include file for version defines, windows headers, and stdlib headers

#ifndef FRAMEWORK_H
#define FRAMEWORK_H

/* Including SDKDDKVer.h defines the highest available Windows platform.
   If you wish to build your application for a previous Windows platform, include WinSDKVer.h and
   set the _WIN32_WINNT macro to the platform you wish to support before including SDKDDKVer.h. */

// clang-format off
#include "winsdkver.h"
#ifndef _WIN32_WINNT
 #define _WIN32_WINNT 0x0400 // Windows NT 4.0 minimum
#endif

#ifndef WINVER
 #define WINVER 0x0400 // Same as _WIN32_WINNT above
#endif

#if _WIN32_WINNT < 0x0601 // If we are less than Windows 7, use old ATL for safety
 #ifndef _ATL_XP_TARGETING
  #define _ATL_XP_TARGETING // For using XP-compatible ATL/MFC functions
 #endif
 #ifndef _USING_V110_SDK71_
  #define _USING_V110_SDK71_
 #endif
#endif

#include "sdkddkver.h"

// UNICODE is the one switch for a Unicode build: the build systems define it,
// and it is the only one the sources and metapad.rc test. It selects the wide
// Win32 functions. _UNICODE does the same for the C runtime's <tchar.h>
// (_T, _ttol, _tWinMain), and the two must never disagree, so it is derived
// here and nowhere else.
#if defined(UNICODE) && !defined(_UNICODE)
 #define _UNICODE
#elif defined(_UNICODE) && !defined(UNICODE)
 #define UNICODE
#endif

// Define WIN32_LEAN_AND_MEAN to exclude APIs such as Cryptography, DDE, RPC, Shell, and Windows Sockets.
#define WIN32_LEAN_AND_MEAN

// Windows headers
#include <windows.h>
// Automatically deduce CHAR/WCHAR
#include <tchar.h>

#ifdef UNICODE
  // wchar_t type
 #include <wchar.h>
#endif

// Whether to use Riched20.dll controls
#ifdef USE_RICH_EDIT
 #include <richedit.h>
 #define STR_RICHDLL "RICHED20.DLL"
#endif

// Common controls/common dialogs
#include <commctrl.h>
#include <commdlg.h>

// I/O output for debug builds, to print to console.
#ifdef _DEBUG
 #include <stdio.h>
#endif

// C STDLIB libraries
#include <stdlib.h> // atoi, atol, _i64toa: the ANSI build calls them

// clang-format on

#endif // FRAMEWORK_H
