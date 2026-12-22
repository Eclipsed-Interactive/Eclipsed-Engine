cmake_minimum_required(VERSION "4.0.0")

include(Tools/options.cmake)
include(Tools/generate_files.cmake)

get_filename_component(PLUGIN_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
string(REPLACE "-" "_" PLUGIN_NAME "${PLUGIN_NAME}")


project(${PLUGIN_NAME} LANGUAGES CXX C)

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/Content")
file(GLOB_RECURSE SOURCE
    "${ROOT}/*.cpp"
    "${ROOT}/*.h"
    "${ROOT}/*.c"
    "${ROOT}/*.hpp"
    "${ROOT}/*.ipp"
    "${ROOT}/*.inl"
)

set(GEN_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/Generated")
file(GLOB_RECURSE GEN_SOURCE
    "${GEN_ROOT}/*.cpp"
    "${GEN_ROOT}/*.h"
    "${GEN_ROOT}/*.c"
    "${GEN_ROOT}/*.hpp"
    "${GEN_ROOT}/*.ipp"
    "${GEN_ROOT}/*.inl"
)

message("TYPE: ${PLUGIN_LIBRARY_TYPE}")

if(DEFINED ECL_ENGINE_DIR AND NOT BUILD_EDITOR)
    add_executable(${PLUGIN_NAME} WIN32)
else()
    if("${PLUGIN_LIBRARY_TYPE}" STREQUAL "")
        set(PLUGIN_LIBRARY_TYPE "SHARED")
    endif()

    add_library(${PLUGIN_NAME} ${PLUGIN_LIBRARY_TYPE})
endif()

set_target_properties(${PLUGIN_NAME} PROPERTIES
    MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>"
)

set(PLUGIN_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/Bin")



message("OUTPUT PATH = ${PLUGIN_OUTPUT_PATH}")

set_target_properties(${PLUGIN_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PLUGIN_OUTPUT_PATH}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${PLUGIN_OUTPUT_PATH}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${PLUGIN_OUTPUT_PATH}"
)





if(DEFINED ECL_ENGINE_DIR AND NOT BUILD_EDITOR)
    set(ENGINE_ROOT "${ECL_ENGINE_DIR}")
else()
    set(ENGINE_ROOT "$ENV{ECLIPSED_ENGINE_ROOT}")

    if(NOT ENGINE_ROOT)
        message(FATAL_ERROR "ECLIPSED_ENGINE_ROOT is not set")
    endif()
endif()

target_precompile_headers(${PLUGIN_NAME} PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${ENGINE_ROOT}/Source/Modules/Core/Core/Eclipsed.pch.h>"
)

if(DEFINED ECL_ENGINE_DIR AND NOT BUILD_EDITOR)
    target_link_libraries(${PLUGIN_NAME} PRIVATE
        EclipsedEntry
        EclipsedEngine
        OpenGL_Renderer
        Audio_FMOD
    )

    target_link_options(${PLUGIN_NAME} PRIVATE
        "/WHOLEARCHIVE:$<TARGET_FILE:EclipsedEngine>"
        "/WHOLEARCHIVE:$<TARGET_FILE:Renderer>"
        "/WHOLEARCHIVE:$<TARGET_FILE:Physics>"
        "/WHOLEARCHIVE:$<TARGET_FILE:AssetSystem>"
    )

    set_target_properties(${PLUGIN_NAME} PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "${PLUGIN_OUTPUT_PATH}"
    )

    target_compile_definitions(${PLUGIN_NAME} PRIVATE ECL_GAME)
else()
    target_include_directories(${PLUGIN_NAME} PRIVATE
        "${ENGINE_ROOT}/Source/EclipsedEngine"
        "${ENGINE_ROOT}/Source/Modules/Reflection"
        "${ENGINE_ROOT}/Source/Modules/Renderer"
        "${ENGINE_ROOT}/Source/Modules/Core"
        "${ENGINE_ROOT}/Source/Modules/ECS"

        "${ENGINE_ROOT}/Source/Externals/cereal"
        "${ENGINE_ROOT}/Source/Externals/rapidjson"
    )

    target_link_libraries(${PLUGIN_NAME} PRIVATE
        "${ENGINE_ROOT}/Bin/Libs/$<CONFIG>/Eclipsed.EclipsedEngine.lib"
        "${ENGINE_ROOT}/Bin/Libs/$<CONFIG>/Eclipsed.Reflection.lib"
        "${ENGINE_ROOT}/Bin/Libs/$<CONFIG>/Eclipsed.Renderer.lib"
        "${ENGINE_ROOT}/Bin/Libs/$<CONFIG>/Eclipsed.Core.lib"
        "${ENGINE_ROOT}/Bin/Libs/$<CONFIG>/Eclipsed.ECS.lib"
    )

    target_compile_definitions(${PLUGIN_NAME} PRIVATE EclipsedEngine_IMPORTS ECL_GAME)
endif()


target_include_directories(${PLUGIN_NAME} 
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/Content
        ${CMAKE_CURRENT_SOURCE_DIR}/Generated
    )

if(SOURCE)
    target_sources(${PLUGIN_NAME} PRIVATE
        ${SOURCE}
    )

    source_group(
        TREE "${CMAKE_CURRENT_SOURCE_DIR}/Content"
        FILES ${SOURCE}
    )
endif()

if(GEN_SOURCE)
    target_sources(${PLUGIN_NAME} PRIVATE
        ${GEN_SOURCE}
    )

    source_group(
        TREE "${CMAKE_CURRENT_SOURCE_DIR}"
        FILES ${GEN_SOURCE}
    )
endif()

set(GAME_NAME ${PLUGIN_NAME} PARENT_SCOPE)