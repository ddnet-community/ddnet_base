cmake_minimum_required(VERSION 3.12...3.27.4)

set(CMAKE_CXX_STANDARD 20)

project(ddnet_base)

include(CheckCXXCompilerFlag)

function(add_cxx_compiler_flag_if_supported VARIABLE FLAG)
  if(ARGC GREATER 2)
    set(CHECKED_FLAG "${ARGV2}")
  else()
    set(CHECKED_FLAG "${FLAG}")
  endif()
  string(REGEX REPLACE "[^A-Za-z0-9]" "_" CONFIG_VARIABLE "FLAG_SUPPORTED${CHECKED_FLAG}")
  check_cxx_compiler_flag("${CHECKED_FLAG}" ${CONFIG_VARIABLE})
  if(${CONFIG_VARIABLE})
    if(${VARIABLE})
      set("${VARIABLE}" "${${VARIABLE}};${FLAG}" PARENT_SCOPE)
    else()
      set("${VARIABLE}" "${FLAG}" PARENT_SCOPE)
    endif()
  endif()
endfunction()

set(BASE_SRC
  src/ddnet_base/base/aio.cpp
  src/ddnet_base/base/bezier.cpp
  src/ddnet_base/base/bytes.cpp
  src/ddnet_base/base/color.cpp
  src/ddnet_base/base/color.rs
  src/ddnet_base/base/crashdump.cpp
  src/ddnet_base/base/dbg.cpp
  src/ddnet_base/base/dbg.rs
  src/ddnet_base/base/fs.cpp
  src/ddnet_base/base/hash.cpp
  src/ddnet_base/base/hash_bundled.cpp
  src/ddnet_base/base/hash_libtomcrypt.cpp
  src/ddnet_base/base/hash_openssl.cpp
  src/ddnet_base/base/io.cpp
  src/ddnet_base/base/lib.rs
  src/ddnet_base/base/log.cpp
  src/ddnet_base/base/mem.cpp
  src/ddnet_base/base/net.cpp
  src/ddnet_base/base/os.cpp
  src/ddnet_base/base/process.cpp
  src/ddnet_base/base/rust.rs
  src/ddnet_base/base/secure.cpp
  src/ddnet_base/base/sphore.cpp
  src/ddnet_base/base/str.cpp
  src/ddnet_base/base/thread.cpp
  src/ddnet_base/base/time.cpp
  src/ddnet_base/base/unicode/confusables.cpp
  src/ddnet_base/base/unicode/confusables_data.cpp
  src/ddnet_base/base/unicode/tolower.cpp
  src/ddnet_base/base/unicode/tolower_data.cpp
  src/ddnet_base/base/windows.cpp
  src/ddnet_base/engine/external/md5/md5.cpp
)

add_library(ddnet_base ${BASE_SRC})
target_include_directories(ddnet_base PRIVATE src/ddnet_base)
target_include_directories(ddnet_base
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:ddnet_base>
)

set(LIB_PUBLIC_HEADERS_BASE
  src/ddnet_base/base/aio.h
  src/ddnet_base/base/bezier.h
  src/ddnet_base/base/bytes.h
  src/ddnet_base/base/color.h
  src/ddnet_base/base/crashdump.h
  src/ddnet_base/base/dbg.h
  src/ddnet_base/base/detect.h
  src/ddnet_base/base/dynamic.h
  src/ddnet_base/base/fs.h
  src/ddnet_base/base/hash.h
  src/ddnet_base/base/hash_ctxt.h
  src/ddnet_base/base/io.h
  src/ddnet_base/base/lock.h
  src/ddnet_base/base/log.h
  src/ddnet_base/base/log_color.h
  src/ddnet_base/base/logger.h
  src/ddnet_base/base/math.h
  src/ddnet_base/base/mem.h
  src/ddnet_base/base/net.h
  src/ddnet_base/base/os.h
  src/ddnet_base/base/process.h
  src/ddnet_base/base/rust.h
  src/ddnet_base/base/secure.h
  src/ddnet_base/base/sphore.h
  src/ddnet_base/base/str.h
  src/ddnet_base/base/thread.h
  src/ddnet_base/base/time.h
  src/ddnet_base/base/types.h
  src/ddnet_base/base/unicode/confusables.h
  src/ddnet_base/base/unicode/tolower_data.h
  src/ddnet_base/base/vmath.h
  src/ddnet_base/base/windows.h
)

set(LIB_PUBLIC_HEADERS_ENGINE_EXTERNAL
	src/ddnet_base/engine/external/md5/md5.h
)

set(PLATFORM_LIBS)
if(APPLE)
	find_library(CORE_FOUNDATION_LIBRARY CoreFoundation REQUIRED)
	list(APPEND PLATFORM_LIBS ${CORE_FOUNDATION_LIBRARY}) # macOS CFLocaleCopyCurrent()
elseif(WIN32)
	list(APPEND PLATFORM_LIBS ws2_32.lib) # Windows sockets
	list(APPEND PLATFORM_LIBS version) # Windows GetFileVersionInfoSizeW()
	list(APPEND PLATFORM_LIBS shlwapi.lib) # Windows PathIsRelativeW()

	# See https://learn.microsoft.com/en-us/windows/win32/winprog/using-the-windows-headers
	target_compile_definitions(ddnet_base PRIVATE NOMINMAX) # windows.h shouldn't define min/max macros
	target_compile_definitions(ddnet_base PRIVATE WIN32_LEAN_AND_MEAN) # windows.h shouldn't define the name IStorage
	# 0x0501 (Windows XP) is required for mingw to get getaddrinfo to work
	# 0x0600 (Windows Vista) is required to use RegGetValueW and RegDeleteTreeW
	target_compile_definitions(ddnet_base PRIVATE NTDDI_VERSION=0x06000000) # Minimum OS version (new macro, since Vista)
	target_compile_definitions(ddnet_base PRIVATE _WIN32_WINNT=0x0600) # Minimum OS version (old macro, both must be defined)
	target_compile_definitions(ddnet_base PRIVATE UNICODE) # Windows headers
	target_compile_definitions(ddnet_base PRIVATE _UNICODE) # C-runtime

	if(MSVC)
		target_compile_options(ddnet_base PRIVATE /Zc:__cplusplus) # Fixes the __cplusplus macro
		target_compile_options(ddnet_base PRIVATE /MP) # Use multiple cores
		target_compile_options(ddnet_base PRIVATE /EHsc) # Only catch C++ exceptions with catch.
		target_compile_options(ddnet_base PRIVATE /GS) # Protect the stack pointer.
		target_compile_options(ddnet_base PRIVATE /wd4996) # Use of non-_s functions.
		target_compile_options(ddnet_base PRIVATE /utf-8) # Use UTF-8 for source files.

		# https://github.com/chillerbot/chillerbot_reply/issues/2
		# copied from https://github.com/ddnet/ddnet/blob/1589e478be834b0b6a6da9a8a8c02f27dc8c82da/CMakeLists.txt#L804
		# has to be kept in sync with ddnet
		set(DBG $<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>)
		set_property(TARGET ddnet_base PROPERTY MSVC_RUNTIME_LIBRARY MultiThreaded$<${DBG}:Debug>) # Use static CRT
	endif()
endif()

# We assume that char is signed in various places in the code. In particular,
# the Str.StrToInts test will fail when char is not signed and names containing
# special characters will be displayed incorrectly on servers.
add_cxx_compiler_flag_if_supported(OUR_FLAGS -fsigned-char)

if(OUR_FLAGS)
	target_compile_options(ddnet_base PRIVATE ${OUR_FLAGS})
endif()

# TODO: for proper client logging and debugging support on android
#       this name should match the client
#       but not sure if this actually matters for users of this library
if(CMAKE_SYSTEM_NAME STREQUAL "Android")
	if(ANDROID_PACKAGE_NAME)
		target_compile_definitions(ddnet_base PRIVATE ANDROID_PACKAGE_NAME="${ANDROID_PACKAGE_NAME}")
	else()
		target_compile_definitions(ddnet_base PRIVATE ANDROID_PACKAGE_NAME="org.ddnet.client")
		message(WARNING "ANDROID_PACKAGE_NAME must define the package name when compiling for Android (e.g. org.example.app)")
	endif()
	if(ANDROID_PACKAGE_NAME_JNI)
		target_compile_definitions(ddnet_base PRIVATE ANDROID_PACKAGE_NAME_JNI=${ANDROID_PACKAGE_NAME_JNI})
	else()
		target_compile_definitions(ddnet_base PRIVATE ANDROID_PACKAGE_NAME_JNI=org_ddnet_client)
		message(WARNING "ANDROID_PACKAGE_NAME_JNI must define the package name when compiling for Android (using underscores instead of dots, e.g. org_example_app)")
	endif()
endif()

target_link_libraries(ddnet_base ${PLATFORM_LIBS})

# install
include(GNUInstallDirs)
install(TARGETS ddnet_base
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION lib)
install(FILES ${LIB_PUBLIC_HEADERS_BASE} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ddnet_base/base)
install(FILES ${LIB_PUBLIC_HEADERS_ENGINE_EXTERNAL} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ddnet_base/engine/external)

### uninstall
configure_file(cmake/cmake_uninstall.cmake.in cmake_uninstall.cmake IMMEDIATE @ONLY)

add_custom_target(uninstall
    COMMAND ${CMAKE_COMMAND} -P "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake")
