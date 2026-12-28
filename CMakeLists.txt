Attempting to perform the InitializeDefaultDrives operation on the 'FileSystem' provider failed.
cmake_minimum_required(VERSION 3.20)
project(DonkeyKongArcadeNesPcPort C CXX)

set(NESRECOMP_ENGINE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/tools/source-checkout/nesrecomp-master"
    CACHE PATH "NESRecomp source checkout with initialized submodules")
set(NESRECOMP_HOST_COMPILER "${CMAKE_CURRENT_SOURCE_DIR}/build/compiler/Release/NESRecomp.exe"
    CACHE FILEPATH "Host-side NESRecomp compiler")
set(DK_NORMAL_ROM "${CMAKE_CURRENT_SOURCE_DIR}/build/input/Donkey-Kong-World-Rev1.nes"
    CACHE FILEPATH "Donkey Kong World Rev 1 ROM")
set(DK_ORIGINAL_EDITION_ROM "${CMAKE_CURRENT_SOURCE_DIR}/../roms/dkoe.nes"
    CACHE FILEPATH "Unpatched Donkey Kong Original Edition ROM")
option(DK_HEADLESS "Build the runner without a display/audio device for bring-up" ON)

if(ANDROID)
    set(DK_HEADLESS OFF CACHE BOOL "Build the runner without a display/audio device for bring-up" FORCE)
    if(NOT SDL2_SOURCE_DIR OR NOT EXISTS "${SDL2_SOURCE_DIR}/CMakeLists.txt")
        message(FATAL_ERROR "Android builds require SDL2_SOURCE_DIR pointing to the extracted SDL2 source tree")
    endif()
    # Gradle's Android CMake integration passes Windows paths with backslashes.
    # SDL uses this value inside try_compile projects, where those backslashes
    # become invalid CMake escapes (for example, \U in C:\Users).
    file(TO_CMAKE_PATH "${SDL2_SOURCE_DIR}" SDL2_SOURCE_DIR)
    set(SDL_SHARED ON CACHE BOOL "Build SDL as a shared library" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "Build SDL as a static library" FORCE)
    set(SDL_TEST OFF CACHE BOOL "Build SDL tests" FORCE)
    # Android's NDK zlib headers do not expose uncompress2, which the current
    # persistence core uses to verify full input consumption. Use its pinned
    # bundled zlib for consistent desktop and Android snapshot behavior.
    set(RECOMP_PERSISTENCE_ZLIB BUNDLED CACHE STRING "zlib provider" FORCE)
    add_subdirectory("${SDL2_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/sdl2")
endif()

if(NOT EXISTS "${NESRECOMP_ENGINE_ROOT}/runner/cyc/project.cmake")
    message(FATAL_ERROR "NESRecomp source is missing at ${NESRECOMP_ENGINE_ROOT}")
endif()
foreach(provider mod persistence input diagnostics audio)
    if(NOT EXISTS "${NESRECOMP_ENGINE_ROOT}/external/shared-cores/recomp-${provider}-core/CMakeLists.txt")
        message(FATAL_ERROR "NESRecomp submodule recomp-${provider}-core is missing. Initialize the source checkout with git submodule update --init --recursive.")
    endif()
endforeach()
if(NOT EXISTS "${NESRECOMP_ENGINE_ROOT}/external/shared-cores/recomp-presentation-core/include/retro_presentation/png.h")
    message(FATAL_ERROR "NESRecomp submodule recomp-presentation-core is missing. Initialize the source checkout with git submodule update --init --recursive.")
endif()

set(NESRECOMP_RECOMP_UI "${CMAKE_CURRENT_SOURCE_DIR}/tools/recomp-ui")
set(RECOMP_ACHIEVEMENTS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/tools/recomp-achievements"
    CACHE PATH "RecompAchievements SDK checkout")
if(NOT EXISTS "${RECOMP_ACHIEVEMENTS_ROOT}/sdk/CMakeLists.txt")
    message(FATAL_ERROR "RecompAchievements SDK is missing at ${RECOMP_ACHIEVEMENTS_ROOT}. Clone https://github.com/elripalda/RecompAchievements there.")
endif()
set(RL_ACH_RETROACHIEVEMENTS ON CACHE BOOL "Enable RetroAchievements (casual) integration" FORCE)
add_subdirectory("${RECOMP_ACHIEVEMENTS_ROOT}/sdk" "${CMAKE_CURRENT_BINARY_DIR}/recomp-achievements")
if(NOT NESRECOMP_SHADER_PRESET_DIR)
    set(NESRECOMP_SHADER_PRESET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders"
        CACHE PATH "Bundled GLSL presets staged under assets/shaders" FORCE)
endif()
include("${NESRECOMP_ENGINE_ROOT}/runner/cyc/project.cmake")

# The launcher accepts both local images. Each image gets its own generated
# native dispatch table; the shared host selects it using the loaded ROM hash.
nesrecomp_add_cycle_image(
    NAME original_edition
    ROM "${DK_ORIGINAL_EDITION_ROM}"
    GAME_CONFIG "${CMAKE_CURRENT_SOURCE_DIR}/config/original-edition.toml"
)

set(host_options GAME_ID donkey-kong-hybrid)
set(host_extras "${CMAKE_CURRENT_SOURCE_DIR}/src/dk_host_extras.c")
if(ANDROID)
    list(APPEND host_extras
        "${CMAKE_CURRENT_SOURCE_DIR}/src/dk_android_picker.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/tools/recomp-ui/src/common/launcher_files.c"
    )
endif()
if(DK_HEADLESS)
    list(APPEND host_options HEADLESS)
else()
    list(APPEND host_options HD_PACKS)
endif()
nesrecomp_add_cycle_game(donkey_kong_hybrid
    ROM "${DK_NORMAL_ROM}"
    GAME_CONFIG "${CMAKE_CURRENT_SOURCE_DIR}/config/normal.toml"
    RECOMPILER "${NESRECOMP_HOST_COMPILER}"
    HOST_EXTRAS ${host_extras}
    ${host_options}
)
if(ANDROID)
    # The mobile launcher and ImGui backend need an OpenGL ES context; the
    # desktop SDL2 backend otherwise requests an unavailable GL 3.3 core
    # context and returns from SDL_main before rendering the launcher.
    target_compile_definitions(donkey_kong_hybrid PRIVATE LNG_GLES2=1)
endif()
target_link_libraries(donkey_kong_hybrid PRIVATE rl_achievements)
# Keep the prior running build intact; Windows cannot relink an executable
# while the user still has that version open.
if(ANDROID)
    target_compile_definitions(donkey_kong_hybrid PRIVATE "main=SDL_main")
    target_include_directories(donkey_kong_hybrid PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tools/recomp-ui/src/common")
    set_target_properties(donkey_kong_hybrid PROPERTIES OUTPUT_NAME "main")
else()
    set_target_properties(donkey_kong_hybrid PROPERTIES OUTPUT_NAME "DonkeyKongNES")
endif()

if(WIN32)
    enable_language(RC)
    file(TO_CMAKE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/assets/windows/donkey-kong-nes.ico" DK_APP_ICON_PATH)
    configure_file(assets/windows/donkey-kong-nes.rc.in
        "${CMAKE_CURRENT_BINARY_DIR}/donkey-kong-nes.rc" @ONLY)
    target_sources(donkey_kong_hybrid PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/donkey-kong-nes.rc")
endif()

# Ship the NES cartridge-style Donkey Kong bezel alongside the windowed build.
if(NOT DK_HEADLESS)
    add_custom_command(TARGET donkey_kong_hybrid POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:donkey_kong_hybrid>/assets"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/dk-nes-cartridge-bezel.bmp"
            "$<TARGET_FILE_DIR:donkey_kong_hybrid>/assets/dk-nes-cartridge-bezel.bmp"
        VERBATIM)
endif()


