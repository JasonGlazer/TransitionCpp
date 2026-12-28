cmake_minimum_required(VERSION 3.10)
project(TransitionCpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
  add_compile_options(/W3 /utf-8 /MP /wd4244) # 4244: single precision is used on purpose, for the same results as before
  add_definitions(-D_CRT_SECURE_NO_WARNINGS)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
  # -ffp-contract=off: without it, compilers for ARM round some numbers differently
  add_compile_options(-Wall -Wextra -ffp-contract=off)
  # one file that runs everywhere; Mac programs always use the C and C++ libraries of the system
  if(WIN32)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
  elseif(NOT APPLE)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")
  endif()
endif()

# ---- tools that run during the build ----
add_executable(schema_tool tools/schema_tool.cpp tools/IddFile.cpp src/core/Text.cpp src/core/Numbers.cpp)
target_include_directories(schema_tool PRIVATE src/core)
add_executable(embed tools/embed.cpp)

# data/schema.txt: the fields of every object in every version
set(SCHEMA_CPP ${CMAKE_CURRENT_BINARY_DIR}/schema_table.cpp)
add_custom_command(
  OUTPUT ${SCHEMA_CPP}
  COMMAND schema_tool compile ${CMAKE_CURRENT_SOURCE_DIR}/data/schema.txt ${SCHEMA_CPP}
  DEPENDS schema_tool data/schema.txt)

# data/variables: the renamed output variables of every transition; data/rules: the objects that changed
file(GLOB DATA_FILES CONFIGURE_DEPENDS data/variables/*.csv data/variables/*.txt data/rules/*.json)
set(EMBEDDED_CPP ${CMAKE_CURRENT_BINARY_DIR}/embedded_files.cpp)
add_custom_command(
  OUTPUT ${EMBEDDED_CPP}
  COMMAND embed ${EMBEDDED_CPP} ${DATA_FILES}
  DEPENDS embed ${DATA_FILES})

# ---- the program ----
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp src/core/*.cpp src/transitions/*.cpp)
add_executable(Transition ${SOURCES} ${SCHEMA_CPP} ${EMBEDDED_CPP})
target_include_directories(Transition PRIVATE src src/core)

# ---- checksums of many conversions, to compare two versions of the program ----
set(NO_MAIN ${SOURCES})
list(FILTER NO_MAIN EXCLUDE REGEX "src/main.cpp$")
add_executable(snapshot EXCLUDE_FROM_ALL tools/snapshot.cpp ${NO_MAIN} ${SCHEMA_CPP} ${EMBEDDED_CPP})
target_include_directories(snapshot PRIVATE src src/core)
