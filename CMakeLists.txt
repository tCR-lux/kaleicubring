cmake_minimum_required(VERSION 3.16)
project(tracker_spiral C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib CONFIG QUIET)
if (NOT raylib_FOUND)
  include(FetchContent)
  FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5)
  FetchContent_MakeAvailable(raylib)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBXMP REQUIRED libxmp)

add_executable(tracker_spiral)
target_sources(tracker_spiral PRIVATE
  src/main.c src/app.c src/music.c src/timeline.c
  src/visuals.c src/box_scene.c src/fragments.c src/params.c
)
target_include_directories(tracker_spiral PRIVATE include ${LIBXMP_INCLUDE_DIRS})
target_link_directories   (tracker_spiral PRIVATE ${LIBXMP_LIBRARY_DIRS})
target_compile_options    (tracker_spiral PRIVATE ${LIBXMP_CFLAGS_OTHER})
target_link_libraries     (tracker_spiral PRIVATE raylib ${LIBXMP_LIBRARIES} m)

if (UNIX AND NOT APPLE)
  target_link_libraries(tracker_spiral PRIVATE pthread dl rt X11)
endif()

add_custom_command(TARGET tracker_spiral POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:tracker_spiral>/shaders
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/config  $<TARGET_FILE_DIR:tracker_spiral>/config
  COMMENT "Copying shaders and config"
)
