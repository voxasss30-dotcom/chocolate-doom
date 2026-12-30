cmake_minimum_required(VERSION 3.22.1)
project(chocolate_doom_android C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Paths to upstream git submodules
set(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../../")
set(SDL2_DIR "${REPO_ROOT}/external/SDL2")
set(CHOCO_DIR "${REPO_ROOT}/external/chocolate-doom")

if(NOT EXISTS "${SDL2_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "SDL2 submodule not found at ${SDL2_DIR}. Run: git submodule update --init --recursive")
endif()

if(NOT EXISTS "${CHOCO_DIR}/src/i_system.c")
    message(FATAL_ERROR "Chocolate Doom submodule not found at ${CHOCO_DIR}. Run: git submodule update --init --recursive")
endif()

# Stage 1: Disable optional Chocolate Doom dependencies
option(ENABLE_SDL2_MIXER "Enable SDL2_mixer" OFF)
option(ENABLE_SDL2_NET "Enable SDL2_net" OFF)

# Configure SDL2 build options for Android
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory("${SDL2_DIR}" "${CMAKE_BINARY_DIR}/SDL2")

# Generate Chocolate Doom config.h without optional deps (libpng, libsamplerate, FluidSynth)
set(PACKAGE_NAME "Chocolate Doom")
set(PACKAGE_TARNAME "chocolate-doom")
set(PACKAGE_VERSION "3.1.1")
set(PACKAGE_STRING "Chocolate Doom 3.1.1")
set(PROGRAM_PREFIX "chocolate-")
set(HAVE_FLUIDSYNTH OFF)
set(HAVE_LIBSAMPLERATE OFF)
set(HAVE_LIBPNG OFF)
set(HAVE_DIRENT_H ON)

include(CheckSymbolExists)
check_symbol_exists(strcasecmp "strings.h" HAVE_DECL_STRCASECMP)
check_symbol_exists(strncasecmp "strings.h" HAVE_DECL_STRNCASECMP)

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/config.h.cin"
               "${CMAKE_BINARY_DIR}/config.h")

# Common compile definitions for Stage 1
set(CHOCO_DEFINES
    DISABLE_SDL2MIXER=1
    DISABLE_SDL2NET=1
    _DEFAULT_SOURCE
)

# textscreen static library
set(TEXTSCREEN_SOURCES
    "${CHOCO_DIR}/textscreen/txt_button.c"
    "${CHOCO_DIR}/textscreen/txt_checkbox.c"
    "${CHOCO_DIR}/textscreen/txt_conditional.c"
    "${CHOCO_DIR}/textscreen/txt_desktop.c"
    "${CHOCO_DIR}/textscreen/txt_dropdown.c"
    "${CHOCO_DIR}/textscreen/txt_fileselect.c"
    "${CHOCO_DIR}/textscreen/txt_gui.c"
    "${CHOCO_DIR}/textscreen/txt_inputbox.c"
    "${CHOCO_DIR}/textscreen/txt_io.c"
    "${CHOCO_DIR}/textscreen/txt_label.c"
    "${CHOCO_DIR}/textscreen/txt_radiobutton.c"
    "${CHOCO_DIR}/textscreen/txt_scrollpane.c"
    "${CHOCO_DIR}/textscreen/txt_separator.c"
    "${CHOCO_DIR}/textscreen/txt_spinctrl.c"
    "${CHOCO_DIR}/textscreen/txt_sdl.c"
    "${CHOCO_DIR}/textscreen/txt_strut.c"
    "${CHOCO_DIR}/textscreen/txt_table.c"
    "${CHOCO_DIR}/textscreen/txt_utf8.c"
    "${CHOCO_DIR}/textscreen/txt_widget.c"
    "${CHOCO_DIR}/textscreen/txt_window.c"
    "${CHOCO_DIR}/textscreen/txt_window_action.c"
)

# opl static library
set(OPL_SOURCES
    "${CHOCO_DIR}/opl/opl.c"
    "${CHOCO_DIR}/opl/opl_linux.c"
    "${CHOCO_DIR}/opl/opl_obsd.c"
    "${CHOCO_DIR}/opl/opl_queue.c"
    "${CHOCO_DIR}/opl/opl_sdl.c"
    "${CHOCO_DIR}/opl/opl_timer.c"
    "${CHOCO_DIR}/opl/opl_win32.c"
    "${CHOCO_DIR}/opl/ioperm_sys.c"
    "${CHOCO_DIR}/opl/opl3.c"
)

# pcsound static library
set(PCSOUND_SOURCES
    "${CHOCO_DIR}/pcsound/pcsound.c"
    "${CHOCO_DIR}/pcsound/pcsound_bsd.c"
    "${CHOCO_DIR}/pcsound/pcsound_sdl.c"
    "${CHOCO_DIR}/pcsound/pcsound_linux.c"
    "${CHOCO_DIR}/pcsound/pcsound_win32.c"
)

# Doom game module sources
set(DOOM_SOURCES
    "${CHOCO_DIR}/src/doom/am_map.c"
    "${CHOCO_DIR}/src/doom/deh_ammo.c"
    "${CHOCO_DIR}/src/doom/deh_bexstr.c"
    "${CHOCO_DIR}/src/doom/deh_cheat.c"
    "${CHOCO_DIR}/src/doom/deh_doom.c"
    "${CHOCO_DIR}/src/doom/deh_frame.c"
    "${CHOCO_DIR}/src/doom/deh_misc.c"
    "${CHOCO_DIR}/src/doom/deh_ptr.c"
    "${CHOCO_DIR}/src/doom/deh_sound.c"
    "${CHOCO_DIR}/src/doom/deh_thing.c"
    "${CHOCO_DIR}/src/doom/deh_weapon.c"
    "${CHOCO_DIR}/src/doom/d_items.c"
    "${CHOCO_DIR}/src/doom/d_main.c"
    "${CHOCO_DIR}/src/doom/d_net.c"
    "${CHOCO_DIR}/src/doom/doomdef.c"
    "${CHOCO_DIR}/src/doom/doomstat.c"
    "${CHOCO_DIR}/src/doom/dstrings.c"
    "${CHOCO_DIR}/src/doom/f_finale.c"
    "${CHOCO_DIR}/src/doom/f_wipe.c"
    "${CHOCO_DIR}/src/doom/g_game.c"
    "${CHOCO_DIR}/src/doom/hu_lib.c"
    "${CHOCO_DIR}/src/doom/hu_stuff.c"
    "${CHOCO_DIR}/src/doom/info.c"
    "${CHOCO_DIR}/src/doom/m_menu.c"
    "${CHOCO_DIR}/src/doom/m_random.c"
    "${CHOCO_DIR}/src/doom/p_ceilng.c"
    "${CHOCO_DIR}/src/doom/p_doors.c"
    "${CHOCO_DIR}/src/doom/p_enemy.c"
    "${CHOCO_DIR}/src/doom/p_floor.c"
    "${CHOCO_DIR}/src/doom/p_inter.c"
    "${CHOCO_DIR}/src/doom/p_lights.c"
    "${CHOCO_DIR}/src/doom/p_map.c"
    "${CHOCO_DIR}/src/doom/p_maputl.c"
    "${CHOCO_DIR}/src/doom/p_mobj.c"
    "${CHOCO_DIR}/src/doom/p_plats.c"
    "${CHOCO_DIR}/src/doom/p_pspr.c"
    "${CHOCO_DIR}/src/doom/p_saveg.c"
    "${CHOCO_DIR}/src/doom/p_setup.c"
    "${CHOCO_DIR}/src/doom/p_sight.c"
    "${CHOCO_DIR}/src/doom/p_spec.c"
    "${CHOCO_DIR}/src/doom/p_switch.c"
    "${CHOCO_DIR}/src/doom/p_telept.c"
    "${CHOCO_DIR}/src/doom/p_tick.c"
    "${CHOCO_DIR}/src/doom/p_user.c"
    "${CHOCO_DIR}/src/doom/r_bsp.c"
    "${CHOCO_DIR}/src/doom/r_data.c"
    "${CHOCO_DIR}/src/doom/r_draw.c"
    "${CHOCO_DIR}/src/doom/r_main.c"
    "${CHOCO_DIR}/src/doom/r_plane.c"
    "${CHOCO_DIR}/src/doom/r_segs.c"
    "${CHOCO_DIR}/src/doom/r_sky.c"
    "${CHOCO_DIR}/src/doom/r_things.c"
    "${CHOCO_DIR}/src/doom/s_sound.c"
    "${CHOCO_DIR}/src/doom/sounds.c"
    "${CHOCO_DIR}/src/doom/statdump.c"
    "${CHOCO_DIR}/src/doom/st_lib.c"
    "${CHOCO_DIR}/src/doom/st_stuff.c"
    "${CHOCO_DIR}/src/doom/wi_stuff.c"
)

# Common + Game + DeHackEd sources (replacing src/i_main.c with android_main.c)
set(CHOCO_CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/android_main.c"
    "${CHOCO_DIR}/src/i_system.c"
    "${CHOCO_DIR}/src/m_argv.c"
    "${CHOCO_DIR}/src/m_misc.c"
    "${CHOCO_DIR}/src/aes_prng.c"
    "${CHOCO_DIR}/src/d_event.c"
    "${CHOCO_DIR}/src/d_iwad.c"
    "${CHOCO_DIR}/src/d_loop.c"
    "${CHOCO_DIR}/src/d_mode.c"
    "${CHOCO_DIR}/src/deh_str.c"
    "${CHOCO_DIR}/src/gusconf.c"
    "${CHOCO_DIR}/src/i_cdmus.c"
    "${CHOCO_DIR}/src/i_endoom.c"
    "${CHOCO_DIR}/src/i_flmusic.c"
    "${CHOCO_DIR}/src/i_glob.c"
    "${CHOCO_DIR}/src/i_input.c"
    "${CHOCO_DIR}/src/i_joystick.c"
    "${CHOCO_DIR}/src/i_musicpack.c"
    "${CHOCO_DIR}/src/i_oplmusic.c"
    "${CHOCO_DIR}/src/i_pcsound.c"
    "${CHOCO_DIR}/src/i_sdlmusic.c"
    "${CHOCO_DIR}/src/i_sdlsound.c"
    "${CHOCO_DIR}/src/i_sound.c"
    "${CHOCO_DIR}/src/i_timer.c"
    "${CHOCO_DIR}/src/i_video.c"
    "${CHOCO_DIR}/src/i_videohr.c"
    "${CHOCO_DIR}/src/i_winmusic.c"
    "${CHOCO_DIR}/src/midifallback.c"
    "${CHOCO_DIR}/src/midifile.c"
    "${CHOCO_DIR}/src/mus2mid.c"
    "${CHOCO_DIR}/src/m_bbox.c"
    "${CHOCO_DIR}/src/m_cheat.c"
    "${CHOCO_DIR}/src/m_config.c"
    "${CHOCO_DIR}/src/m_controls.c"
    "${CHOCO_DIR}/src/m_fixed.c"
    "${CHOCO_DIR}/src/net_client.c"
    "${CHOCO_DIR}/src/net_common.c"
    "${CHOCO_DIR}/src/net_dedicated.c"
    "${CHOCO_DIR}/src/net_gui.c"
    "${CHOCO_DIR}/src/net_io.c"
    "${CHOCO_DIR}/src/net_loop.c"
    "${CHOCO_DIR}/src/net_packet.c"
    "${CHOCO_DIR}/src/net_petname.c"
    "${CHOCO_DIR}/src/net_query.c"
    "${CHOCO_DIR}/src/net_sdl.c"
    "${CHOCO_DIR}/src/net_server.c"
    "${CHOCO_DIR}/src/net_structrw.c"
    "${CHOCO_DIR}/src/p_rejectpad.c"
    "${CHOCO_DIR}/src/sha1.c"
    "${CHOCO_DIR}/src/memio.c"
    "${CHOCO_DIR}/src/tables.c"
    "${CHOCO_DIR}/src/v_diskicon.c"
    "${CHOCO_DIR}/src/v_video.c"
    "${CHOCO_DIR}/src/w_checksum.c"
    "${CHOCO_DIR}/src/w_main.c"
    "${CHOCO_DIR}/src/w_wad.c"
    "${CHOCO_DIR}/src/w_file.c"
    "${CHOCO_DIR}/src/w_file_stdc.c"
    "${CHOCO_DIR}/src/w_file_posix.c"
    "${CHOCO_DIR}/src/w_file_win32.c"
    "${CHOCO_DIR}/src/w_merge.c"
    "${CHOCO_DIR}/src/z_zone.c"
    "${CHOCO_DIR}/src/deh_io.c"
    "${CHOCO_DIR}/src/deh_main.c"
    "${CHOCO_DIR}/src/deh_mapping.c"
    "${CHOCO_DIR}/src/deh_text.c"
)

# Shared library loaded by SDLActivity ("main" -> libmain.so)
add_library(main SHARED
    ${CHOCO_CORE_SOURCES}
    ${DOOM_SOURCES}
    ${TEXTSCREEN_SOURCES}
    ${OPL_SOURCES}
    ${PCSOUND_SOURCES}
)

target_include_directories(main PRIVATE
    "${CMAKE_BINARY_DIR}"
    "${CHOCO_DIR}/src"
    "${CHOCO_DIR}/src/doom"
    "${CHOCO_DIR}/textscreen"
    "${CHOCO_DIR}/opl"
    "${CHOCO_DIR}/pcsound"
    "${SDL2_DIR}/include"
)

target_compile_definitions(main PRIVATE ${CHOCO_DEFINES})

# Keep Chocolate Doom C99 build clean without turning warnings into errors
target_compile_options(main PRIVATE
    -Wall
    -Wno-unused-function
    -Wno-unused-variable
)

# Wrap SDL_GetPrefPath so Chocolate Doom configs/saves use SDL_AndroidGetExternalStoragePath()
target_link_options(main PRIVATE
    "-Wl,--wrap=SDL_GetPrefPath"
)

target_link_libraries(main PRIVATE
    SDL2::SDL2
    m
    android
    log
    GLESv2
)
