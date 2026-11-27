# Creado por Israel Torres
# El día 27/11/2026 08:56
# alientostd@gmail.com

cmake_minimum_required(VERSION 3.25.0)

project(StudioSatTurbo VERSION 1.1.2 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Studio Sat Turbo solo se compila para procesadores de 64 bits.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_WAYLAND_SUPPORT OFF CACHE BOOL "" FORCE)
set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)
set(SMTG_RUN_VST_VALIDATOR OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_AUV2_BUILDS ON CACHE BOOL "" FORCE)

set(VST3_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dependencias/vst3sdk")
set(CLAP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dependencias/clap")

if(MSVC)
    set(PLUGIN_COMPILE_FLAGS /EHs-c- /GR- /Gy /Gw)
    set(PLUGIN_LINK_FLAGS)
    set(PLUGIN_RELEASE_LINK_FLAGS)
else()
    set(PLUGIN_COMPILE_FLAGS
        -fno-exceptions
        -fno-rtti
        -fvisibility=hidden
        -ffunction-sections
        -fdata-sections
        -ffp-contract=off)
    if(APPLE)
        set(PLUGIN_LINK_FLAGS -Wl,-dead_strip)
    else()
        set(PLUGIN_LINK_FLAGS -Wl,--gc-sections)
    endif()
    set(PLUGIN_RELEASE_LINK_FLAGS $<$<CONFIG:Release>:-s>)
endif()

add_subdirectory("${VST3_SDK_DIR}" "${CMAKE_BINARY_DIR}/vst3sdk")

if(WIN32)
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/dllmain.cpp")
elseif(APPLE)
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/macmain.cpp")
else()
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/linuxmain.cpp")
endif()

set(VST3_SOURCES
    StudioSatTurbo.h
    StudioSatTurboProc.cpp
    StudioSatTurboVST3.cpp
    "${VST3_SDK_DIR}/public.sdk/source/vst/vstsinglecomponenteffect.cpp"
    "${VST3_ENTRY_SOURCE}")

smtg_add_vst3plugin(StudioSatTurbo
    PACKAGE_NAME "Studio Sat Turbo"
    SOURCES_LIST ${VST3_SOURCES})

target_include_directories(StudioSatTurbo PRIVATE "${VST3_SDK_DIR}")
target_compile_features(StudioSatTurbo PRIVATE cxx_std_17)
target_compile_options(StudioSatTurbo PRIVATE ${PLUGIN_COMPILE_FLAGS})
target_link_options(StudioSatTurbo PRIVATE
    ${PLUGIN_LINK_FLAGS}
    ${PLUGIN_RELEASE_LINK_FLAGS})
target_link_libraries(StudioSatTurbo PRIVATE sdk)

add_library(StudioSatTurboCLAP MODULE
    StudioSatTurbo.h
    StudioSatTurboProc.cpp
    StudioSatTurboCLAP.cpp)

set_target_properties(StudioSatTurboCLAP PROPERTIES
    PREFIX ""
    SUFFIX ".clap"
    OUTPUT_NAME "Studio Sat Turbo"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/CLAP")

target_include_directories(StudioSatTurboCLAP PRIVATE "${CLAP_DIR}/include")
target_compile_features(StudioSatTurboCLAP PRIVATE cxx_std_17)
target_compile_options(StudioSatTurboCLAP PRIVATE ${PLUGIN_COMPILE_FLAGS})
target_link_options(StudioSatTurboCLAP PRIVATE
    ${PLUGIN_LINK_FLAGS}
    ${PLUGIN_RELEASE_LINK_FLAGS})

if(APPLE AND XCODE)
    include(SMTG_AddVST3AuV2)
    smtg_target_add_auv2(StudioSatTurboAU
        BUNDLE_NAME "Studio Sat Turbo"
        BUNDLE_IDENTIFIER com.alientostudio.studiosatturbo.audiounit
        INFO_PLIST_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/au-info.plist"
        VST3_PLUGIN_TARGET StudioSatTurbo)
    target_sources(StudioSatTurboAU PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/StudioSatTurboAU.cpp")
endif()
