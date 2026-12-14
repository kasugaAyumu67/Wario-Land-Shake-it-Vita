# PS Vita target. Included from runtime/CMakeLists.txt when -DWARIO_TARGET=vita.
#
# The host checks in the parent file do not apply here: the Vita is 32-bit ARM, and the
# aurora, libco, Dawn and OpenSSL/mbedTLS paths are host-only. This file defines the one
# target that the Vita build needs, built from vita_platform/. Add sources to it as the
# platform layer is ported (see vita_platform/aurora_shim/aurora_vita.h).

project(wario_vita LANGUAGES C CXX)

# The VitaSDK packaging helpers (vita_create_self, vita_create_vpk) are defined in this module.
# Without it, configure fails with "Unknown CMake command". VITASDK comes from the environment.
include("$ENV{VITASDK}/share/vita.cmake")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WARIO_VITA_DIR "${CMAKE_CURRENT_LIST_DIR}/../../vita_platform")
set(WARIO_RUNTIME_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/../include")
set(WARIO_RUNTIME_DIR "${CMAKE_CURRENT_LIST_DIR}/..")

set(WARIO_VITA_SOURCES
    ${WARIO_VITA_DIR}/app/wario_vita_main.cpp
    ${WARIO_VITA_DIR}/motion/vita_motion.cpp
    ${WARIO_RUNTIME_DIR}/src/phone_accel.cpp
    # TODO(vita): aurora_shim/aurora_vita.cpp, gx backend, audio, hle. Not ported yet.
)

add_executable(wario-vita ${WARIO_VITA_SOURCES})
target_include_directories(wario-vita PRIVATE
    ${WARIO_VITA_DIR}/motion
    ${WARIO_VITA_DIR}/aurora_shim
    ${WARIO_RUNTIME_INCLUDE}
)
target_link_libraries(wario-vita PRIVATE SceMotion_stub SceCtrl_stub SceThreadmgr_stub)

# Packaging helpers come from the VitaSDK cmake module. Names as in the VitaSDK sample projects;
# verify them against your installed version on the first run.
vita_create_self(wario-vita.self wario-vita UNSAFE)
vita_create_vpk(wario-vita.vpk "WARIO0001" wario-vita.self
    VERSION "01.00" NAME "Wario Land Shake It")
