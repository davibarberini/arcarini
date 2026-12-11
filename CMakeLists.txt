cmake_minimum_required(VERSION 3.16)
project(arcarini VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE)
  foreach(prefix /opt/homebrew /usr/local)
    if(EXISTS "${prefix}/lib/pkgconfig")
      list(APPEND CMAKE_PREFIX_PATH "${prefix}")
      set(ENV{PKG_CONFIG_PATH} "${prefix}/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
    endif()
    if(EXISTS "${prefix}/opt/readline/lib/pkgconfig")
      set(ENV{PKG_CONFIG_PATH} "${prefix}/opt/readline/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
    endif()
  endforeach()
endif()

find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)
pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)
set(ARCARINI_MIXER_EXTRA "")
if(NOT SDL2_MIXER_LINK_LIBRARIES)
  find_library(ARCARINI_SDL2_MIXER NAMES SDL2_mixer
    PATHS /opt/homebrew/lib /usr/local/lib /usr/lib/${CMAKE_LIBRARY_ARCHITECTURE} /usr/lib)
  if(NOT ARCARINI_SDL2_MIXER)
    message(FATAL_ERROR "SDL2_mixer sem bibliotecas de link. No Homebrew, o readline é keg-only e o fluidsynth exige o .pc dele.")
  endif()
  set(ARCARINI_MIXER_EXTRA "${ARCARINI_SDL2_MIXER}")
endif()

add_library(arcarini_core
  src/core/Log.cpp
  src/core/Json.cpp
  src/core/Config.cpp
  src/library/Manifest.cpp
  src/system/Parsers.cpp
  src/system/MockServices.cpp
  src/system/LinuxServices.cpp
  src/launcher/Process.cpp
  src/launcher/LaunchPlan.cpp
  src/launcher/LaunchController.cpp
  src/launcher/HttpServer.cpp
  src/launcher/QuitChord.cpp
  src/launcher/EvdevMonitor.cpp
  src/ui/UiState.cpp
  src/ui/Font.cpp
  virtual-gamepad/VirtualGamepad.cpp
)
target_include_directories(arcarini_core PUBLIC ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/virtual-gamepad)
target_link_libraries(arcarini_core PUBLIC Threads::Threads)
target_compile_options(arcarini_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(arcarini
  src/main.cpp
  src/app/Application.cpp
  src/input/Input.cpp
  src/audio/Sfx.cpp
  src/ui/Renderer.cpp
)
target_link_libraries(arcarini PRIVATE
  arcarini_core
  PkgConfig::SDL2
  PkgConfig::SDL2_IMAGE
  PkgConfig::SDL2_TTF
  PkgConfig::SDL2_MIXER
)
if(ARCARINI_MIXER_EXTRA)
  target_link_libraries(arcarini PRIVATE ${ARCARINI_MIXER_EXTRA})
endif()
target_compile_options(arcarini PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(arcarini PRIVATE SDL_MAIN_HANDLED)

add_executable(signal examples/signal/main.cpp src/ui/Font.cpp)
target_include_directories(signal PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(signal PRIVATE PkgConfig::SDL2)
target_compile_options(signal PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(signal PRIVATE SDL_MAIN_HANDLED)
set_target_properties(signal PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/games/signal
)

include(GNUInstallDirs)
install(TARGETS arcarini RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS signal RUNTIME DESTINATION ${CMAKE_INSTALL_DATADIR}/arcarini/games/signal)
install(FILES config.json gamecontrollerdb.txt DESTINATION ${CMAKE_INSTALL_DATADIR}/arcarini)
install(DIRECTORY games/ DESTINATION ${CMAKE_INSTALL_DATADIR}/arcarini/games
        PATTERN "signal/signal" EXCLUDE)

option(ARCARINI_TESTS "Compila os testes" ON)
if(ARCARINI_TESTS)
enable_testing()
include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.7.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

add_executable(arcarini_tests
  tests/test_main.cpp
)
target_link_libraries(arcarini_tests PRIVATE arcarini_core Catch2::Catch2WithMain)
target_compile_options(arcarini_tests PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(arcarini_tests PRIVATE ARCARINI_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(arcarini_tests)
endif()
