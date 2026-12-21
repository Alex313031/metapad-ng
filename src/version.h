#ifndef METAPAD_VERSION_H_
#define METAPAD_VERSION_H_

// Windows targeting defines and version constants. Included by metapad.c,
// before any Windows header, and by metapad.rc.

/* Including SDKDDKVer.h defines the highest available Windows platform.
   If you wish to build your application for a previous Windows platform, include WinSDKVer.h and
   set the _WIN32_WINNT macro to the platform you wish to support before including SDKDDKVer.h. */

#include "winsdkver.h"

// A build system that targets a particular Windows sets these itself.
#ifndef _WIN32_WINNT
 #define _WIN32_WINNT 0x0400 // Windows NT 4.0
#endif

#ifndef WINVER
 #define WINVER _WIN32_WINNT
#endif

#include "sdkddkver.h"

// Macro to convert to string
#if !defined(_STRINGIZER_)
 #define _STRINGIZER_
 #define _STRINGIZER(in) #in
 #define STRINGIZE(in)   _STRINGIZER(in)
#endif // !defined(_STRINGIZER_)

// Builds "major.minor.build" from the numbers below.
#ifndef _VERSION
 #define _VERSION(major, minor, build) STRINGIZE(major.minor.build)
#endif // _VERSION

// These three numbers are the only place the version needs changing. The
// last metapad from Alexander Davidson was 3.6.
#define MAJOR_VERSION 3
#define MINOR_VERSION 6
#define BUILD_VERSION 0

// A narrow string: metapad is an ANSI program, and the About box shows it.
#define VERSION_STRING _VERSION(MAJOR_VERSION, MINOR_VERSION, BUILD_VERSION)

// The two editions are one set of sources; USE_RICH_EDIT says which this is.
#ifdef USE_RICH_EDIT
 #define FILE_DESCRIPT "metapad text editor"       // File description
 #define INTERNAL_NAME "metapad"                   // Internal name
 #define ORIG_FILENAME "metapad.exe"               // Original file name
 #define PRODUCT_NAME  "metapad"                   // Product name
#else
 #define FILE_DESCRIPT "metapad LE text editor"    // File description
 #define INTERNAL_NAME "metapad_le"                // Internal name
 #define ORIG_FILENAME "metapad_le.exe"            // Original file name
 #define PRODUCT_NAME  "metapad LE"                // Product name
#endif // USE_RICH_EDIT

#ifndef VS_FF_RELEASE
 #define VS_FF_RELEASE 0x00000000L
#endif

// Vendor strings for the VERSIONINFO. \251 is the (c) symbol in code page
// 1252, which is the code page metapad.rc declares.
#define COMMENTS        "https://github.com/Alex313031/metapad-ng"         // Project GitHub URL
#define COMPANYNAME     "Alex313031"                                       // Developer name
#define TRADEMARKS      "GNU GPL v3"                                       // License
#define LEGAL_COPYRIGHT "\251 1999-2011 Alexander Davidson, 2026 Alex313031" // Copyright

#endif // METAPAD_VERSION_H_
