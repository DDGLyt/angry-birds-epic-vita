cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake")
endif()
project(epic C CXX)
include("${VITASDK}/share/vita.cmake" REQUIRED)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=gnu11 -O2 -Wall -Wextra -Wno-cast-function-type")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=gnu++17 -O2 -Wall -Wno-misleading-indentation -Wno-missing-field-initializers -Wno-unused-parameter $ENV{EPICDEF}")
set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS} -d ATTRIBUTE2=12")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--gc-sections -Wl,--defsym=__sce_headroom=0x4000")
include_directories(${VITASDK}/arm-vita-eabi/include/freetype2)
add_executable(epic src/main.cpp src/boot.cpp src/core.cpp src/script.cpp src/icalls.cpp src/icalls2.cpp src/gfx.cpp src/etc.cpp src/anim.cpp src/audio.cpp src/input.cpp src/pak.cpp src/lzma.cpp src/part.cpp src/atalhos.cpp src/so.c src/shim.c)
target_link_libraries(epic ${CMAKE_SOURCE_DIR}/libs/libkubridge_stub_weak.a ScePower_stub SceTouch_stub SceAudio_stub vorbis ogg vita2d SceGxm_stub SceDisplay_stub SceCtrl_stub SceSysmodule_stub SceCommonDialog_stub SceAppMgr_stub freetype png16 jpeg bz2 z m SceSysmem_stub SceKernelThreadMgr_stub SceProcessmgr_stub SceIofilemgr_stub SceRtc_stub SceLibKernel_stub SceKernelModulemgr_stub)
vita_create_self(epic.self epic UNSAFE)
vita_create_vpk(epic.vpk EPIC00001 epic.self VERSION 01.00 NAME "Angry Birds Epic"
  FILE sce_sys/icon0.png sce_sys/icon0.png
  FILE sce_sys/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE sce_sys/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
  FILE sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml
  FILE ecras/falta.png falta.png FILE ecras/invalido.png invalido.png FILE ecras/plugin.png plugin.png FILE ecras/preparar.png preparar.png FILE ecras/carregar.png carregar.png FILE ecras/espaco.png espaco.png)
