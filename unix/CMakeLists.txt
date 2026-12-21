# CMake build of metapad, for MinGW cross compilers on a Unix host.
#
# From the top of the repository:
#
#   cmake -S unix -B out/cmake \
#       -DCMAKE_TOOLCHAIN_FILE=unix/CROSS_UNIX_WIN32_i686.toolchain \
#       -DRICH_EDIT=ON -DUNICODE=ON
#   cmake --build out/cmake
#
# The GNUmakefile at the top of the repository is the maintained MinGW build;
# this is kept for those who use CMake.

cmake_minimum_required ( VERSION 3.10 )

project ( metapad C RC )

option ( RICH_EDIT "Use the RichEdit control (off: the LE edition, on the plain edit control)" ON )
option ( UNICODE "Unicode build (off: ANSI)" ON )
option ( DEBUG "Debug build" OFF )

if ( NOT WIN32 )
	message ( FATAL_ERROR "Unsupported Platform" )
endif ()

set ( SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../src" )

# w32crt.c is left out: it is the entry point for the MSVC builds that link
# without the C runtime.
set ( SOURCE
	${SRC_DIR}/encoding.c
	${SRC_DIR}/external_viewers.c
	${SRC_DIR}/file_load.c
	${SRC_DIR}/file_save.c
	${SRC_DIR}/file_utils.c
	${SRC_DIR}/metapad.c
	${SRC_DIR}/settings_load.c
	${SRC_DIR}/settings_save.c
	${SRC_DIR}/strings.c
	${SRC_DIR}/utils.c
)

set ( RESOURCE ${SRC_DIR}/metapad.rc )

add_executable ( metapad WIN32 ${SOURCE} ${RESOURCE} )

# "src" as well as "src/include": metapad.rc names its resources and headers
# from the directory it is in.
target_include_directories ( metapad PRIVATE ${SRC_DIR} ${SRC_DIR}/include )

if ( DEBUG )
	target_compile_definitions ( metapad PRIVATE DEBUG _DEBUG )
	message ( STATUS "DEBUG defined." )
else ()
	target_compile_definitions ( metapad PRIVATE NDEBUG )
endif ()

if ( RICH_EDIT )
	target_compile_definitions ( metapad PRIVATE USE_RICH_EDIT )
	message ( STATUS "Using Rich Edit Control." )
else ()
	target_compile_definitions ( metapad PRIVATE NO_RICH_EDIT )
	message ( STATUS "Using Edit Control." )
endif ()

if ( UNICODE )
	# UNICODE is the only switch; include/framework.h derives _UNICODE from it.
	target_compile_definitions ( metapad PRIVATE UNICODE )
	message ( STATUS "Unicode build." )
else ()
	message ( STATUS "ANSI build." )
endif ()

if ( NOT MSVC )
	# -fcommon: include/globals.h defines the globals in a header, with no
	# "extern". The -Wno-* flags are for the type mismatches the sources are
	# full of, which GCC 14 and later treat as errors.
	target_compile_options ( metapad PRIVATE
		-fcommon -Wno-incompatible-pointer-types -Wno-int-conversion )
	if ( UNICODE AND MINGW )
		# Makes the runtime call wWinMain.
		target_link_options ( metapad PRIVATE -municode )
	endif ()
endif ()

target_link_libraries ( metapad comctl32 comdlg32 gdi32 shell32 advapi32 ole32 )
