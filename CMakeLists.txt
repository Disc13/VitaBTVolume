cmake_minimum_required(VERSION 3.16)
set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake")
project(VitaBTVolume C)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)
add_executable(VitaBTVolume main.c)
target_compile_options(VitaBTVolume PRIVATE -O2 -Wall -Wextra -Werror -std=gnu11
  -mcpu=cortex-a9 -mthumb -mgeneral-regs-only -fno-tree-vectorize)
target_link_options(VitaBTVolume PRIVATE -nostdlib)
target_link_libraries(VitaBTVolume taihenForKernel_stub SceCtrlForDriver_stub
  SceThreadmgrForDriver_stub SceIofilemgrForDriver_stub SceSysmemForDriver_stub SceSysrootForDriver_stub gcc)
vita_create_self(vitabtvolume.skprx VitaBTVolume CONFIG exports.yml UNSAFE)
