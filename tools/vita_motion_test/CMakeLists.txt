# Build with the VitaSDK toolchain:
#   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake
#   cmake --build build
# Verify the helper names (vita_create_vpk, etc.) against your installed VitaSDK version.
cmake_minimum_required(VERSION 3.13)
project(vita_motion_test)
include("${VITASDK}/share/vita.cmake")

add_executable(vita_motion_test main.cpp)
target_link_libraries(vita_motion_test SceMotion_stub SceCtrl_stub SceThreadmgr_stub)
vita_create_self(vita_motion_test.self vita_motion_test UNSAFE)
vita_create_vpk(vita_motion_test.vpk "VMOTION00" vita_motion_test.self
  VERSION "01.00" NAME "Vita Motion Test")
