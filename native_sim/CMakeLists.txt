cmake_minimum_required(VERSION 3.24)
project(m5stack_nes_emu_native LANGUAGES C CXX)

set(M5_HARNESS_DIR "${CMAKE_CURRENT_LIST_DIR}/../../M5StackRemoteDebugger"
    CACHE PATH "Path to m5unified-sdl-harness repository")

if(NOT EXISTS "${M5_HARNESS_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "M5_HARNESS_DIR does not contain CMakeLists.txt: ${M5_HARNESS_DIR}")
endif()

# Disable harness CTest registration in the downstream app build by default.
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory("${M5_HARNESS_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/harness_build")

set(FW_DIR "${CMAKE_CURRENT_LIST_DIR}/../firmware")

file(GLOB_RECURSE NOFRENDO_SRCS CONFIGURE_DEPENDS
    "${FW_DIR}/lib/nofrendo/src/*.c"
)
file(GLOB GNUBOY_SRCS CONFIGURE_DEPENDS
    "${FW_DIR}/lib/gnuboy/src/*.c"
)

add_library(nes_gb_cores STATIC
    ${NOFRENDO_SRCS}
    ${GNUBOY_SRCS}
)
target_include_directories(nes_gb_cores PUBLIC
    "${FW_DIR}/lib/nofrendo/src"
    "${FW_DIR}/lib/nofrendo/src/cpu"
    "${FW_DIR}/lib/nofrendo/src/nes"
    "${FW_DIR}/lib/nofrendo/src/sndhrdw"
    "${FW_DIR}/lib/nofrendo/src/mappers"
    "${FW_DIR}/lib/nofrendo/src/libsnss"
    "${FW_DIR}/lib/gnuboy/src"
)
target_compile_options(nes_gb_cores PRIVATE
    -O2
    -include stdint.h
    -Wno-implicit-function-declaration
    -Wno-implicit-int
    -Wno-incompatible-pointer-types
    -Wno-unused-parameter
    -Wno-sign-compare
    -Wno-implicit-fallthrough
    -Wno-format-truncation
)
target_link_libraries(nes_gb_cores PRIVATE m5_sdl_shims)

file(GLOB APP_CPP_SRCS CONFIGURE_DEPENDS
    "${FW_DIR}/src/*.cpp"
    "${FW_DIR}/src/gb/*.cpp"
)
list(REMOVE_ITEM APP_CPP_SRCS "${FW_DIR}/src/wifi_transfer.cpp")
file(GLOB APP_C_SRCS CONFIGURE_DEPENDS
    "${FW_DIR}/src/cgs/*.c"
)
set_source_files_properties(${APP_C_SRCS} PROPERTIES
    COMPILE_OPTIONS "-include;stdlib.h;-include;limits.h"
)

add_executable(m5stack_nes_emu
    ${APP_CPP_SRCS}
    ${APP_C_SRCS}
    "${CMAKE_CURRENT_LIST_DIR}/embed_stubs.c"
    "${CMAKE_CURRENT_LIST_DIR}/xip_hook.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/wifi_stub.cpp"
)
target_include_directories(m5stack_nes_emu PRIVATE
    "${FW_DIR}/src"
)
target_compile_features(m5stack_nes_emu PRIVATE cxx_std_17)
target_compile_options(m5stack_nes_emu PRIVATE -O2)
target_link_libraries(m5stack_nes_emu PRIVATE
    nes_gb_cores
    m5_sdl_shims
)
target_link_options(m5stack_nes_emu PRIVATE
    "-Wl,--wrap=bmp_create"
    "-Wl,--wrap=bmp_destroy"
)
