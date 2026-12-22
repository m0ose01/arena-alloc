cmake_minimum_required(VERSION 3.22)
project(
	Arena VERSION 0.0.1
	DESCRIPTION "An arena allocator."
	LANGUAGES C CXX
	)

set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 99)

add_subdirectory(extern EXCLUDE_FROM_ALL)

if(${ASAN})
	if(${CMAKE_C_COMPILER_ID} MATCHES "Clang" OR ${CMAKE_C_COMPILER_ID} MATCHES "GNU")
		add_compile_options("-g" "-fsanitize=address" "-fno-omit-frame-pointer")
		add_link_options("-fsanitize=address" "-fno-omit-frame-pointer")
	elseif(${CMAKE_C_COMPILER_ID} MATCHES "MSVC")
		add_compile_options("/Zi" "/fsanitize=address")
	endif()
endif()

add_library(arena_strict_warnings INTERFACE)
if(${CMAKE_C_COMPILER_ID} MATCHES "Clang" OR ${CMAKE_C_COMPILER_ID} MATCHES "GNU")
	target_compile_options(arena_strict_warnings INTERFACE
		"-Wall" "-Werror" "-Wpedantic"
	)
elseif(${CMAKE_C_COMPILER_ID} MATCHES "MSVC")
	target_compile_options(arena_strict_warnings INTERFACE
		"/Wall" "/WX"
	)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

include(CTest)
if (BUILD_TESTING)
	add_subdirectory(tests)
endif()

add_library(arena STATIC src/arena.c src/arena_string.c src/arena_hashtable.c)
target_include_directories(arena PUBLIC "include")
target_link_libraries(arena PRIVATE Tracy::TracyClient arena_strict_warnings)

add_executable(arena_test EXCLUDE_FROM_ALL src/main.c)
target_link_libraries(arena_test PRIVATE arena arena_strict_warnings)

get_property(target_names DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY BUILDSYSTEM_TARGETS)

