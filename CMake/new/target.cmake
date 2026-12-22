include_guard(GLOBAL)

function(add_source_dir DIR)
    file(GLOB_RECURSE _FILES CONFIGURE_DEPENDS "${DIR}/*.cpp" "${DIR}/*.h" "${DIR}/*.hpp")
    target_sources(${TARGET_NAME} PRIVATE ${_FILES})
    target_include_directories(${TARGET_NAME} PRIVATE "${DIR}")
endfunction()

function(link_if_enabled OPTION)
    if(${OPTION})
        target_link_libraries(${TARGET_NAME} ${ARGN})
    endif()
endfunction()

function(link)
    target_link_libraries(${TARGET_NAME} ${ARGN})
endfunction()

function(include_core_pch)
    target_precompile_headers(${TARGET_NAME} PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:${ECL_ENGINE_DIR}/Source/Modules/Core/Core/Eclipsed.pch.h>"
    )
endfunction()


function(_setup_target)
    file(GLOB_RECURSE _ROOT_FILES CONFIGURE_DEPENDS
        "${ROOT}/${TARGET_NAME}.Core.hpp"
        "${ROOT}/${TARGET_NAME}.pch.h"
    )
    
    file(GLOB_RECURSE _SOURCES CONFIGURE_DEPENDS
        "${ROOT}/${TARGET_NAME}/*.h"
        "${ROOT}/${TARGET_NAME}/*.hpp"
        "${ROOT}/${TARGET_NAME}/*.inl"
        "${ROOT}/${TARGET_NAME}/*.cpp"
        "${ROOT}/${TARGET_NAME}/*.c"
    )

    target_sources(${TARGET_NAME} PRIVATE ${_SOURCES} ${_ROOT_FILES})
    source_group(TREE "${ROOT}"                FILES ${_ROOT_FILES})
    source_group(TREE "${ROOT}/${TARGET_NAME}" FILES ${_SOURCES})

    set_target_properties(${TARGET_NAME} PROPERTIES
        OUTPUT_NAME              "Eclipsed.${TARGET_NAME}"
        UNITY_BUILD              ${ECL_UNITY_BUILD}
        UNITY_BUILD_BATCH_SIZE   50
        ARCHIVE_OUTPUT_DIRECTORY "${ECL_ENGINE_DIR}/Bin/Libs/$<CONFIG>"
        LIBRARY_OUTPUT_DIRECTORY "$<1:${ECL_ENGINE_DIR}/Bin>"
        RUNTIME_OUTPUT_DIRECTORY "$<1:${ECL_ENGINE_DIR}/Bin>"
    )
endfunction()


function(create_library)
    if(ARGC GREATER 0)
        set(TYPE ${ARGV0})
    else()
        set(TYPE ${ECL_LIBRARY_TYPE})
    endif()

    get_filename_component(TARGET_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

    add_library(${TARGET_NAME} ${TYPE})
    add_library(Eclipse::${TARGET_NAME} ALIAS ${TARGET_NAME})
    
    if(TYPE STREQUAL "INTERFACE")
        target_include_directories(${TARGET_NAME} INTERFACE
            $<BUILD_INTERFACE:${ROOT}>
            $<INSTALL_INTERFACE:include>)
        set(TARGET_NAME ${TARGET_NAME} PARENT_SCOPE)
        return()
    endif()

    if(TYPE STREQUAL "SHARED")
        target_compile_definitions(${TARGET_NAME} INTERFACE ${TARGET_NAME}_IMPORTS)
    endif()

    target_include_directories(${TARGET_NAME}
        PUBLIC  $<BUILD_INTERFACE:${ROOT}>
                $<INSTALL_INTERFACE:include>
        PRIVATE $<BUILD_INTERFACE:${ROOT}/${TARGET_NAME}>
    )

    _setup_target()

    set(TARGET_NAME ${TARGET_NAME} PARENT_SCOPE)
    set(ROOT ${ROOT} PARENT_SCOPE)
endfunction()

function(create_static_library)
    create_library(STATIC)
    set(TARGET_NAME ${TARGET_NAME} PARENT_SCOPE)
endfunction()

function(create_module_library)
    create_library(MODULE)
    set(TARGET_NAME ${TARGET_NAME} PARENT_SCOPE)
endfunction()

function(create_shared_library)
    create_library(SHARED)
    set(TARGET_NAME ${TARGET_NAME} PARENT_SCOPE)
endfunction()

function(create_executable)
    get_filename_component(TARGET_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

    add_executable(${TARGET_NAME} ${ARGN})
    _setup_target()

    target_include_directories(${TARGET_NAME} PRIVATE "${ROOT}")
    set_target_properties(${TARGET_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${ECL_ENGINE_DIR}/Bin")

    set(TARGET_NAME ${TARGET_NAME} PARENT_SCOPE)
    set(ROOT ${ROOT} PARENT_SCOPE)
endfunction()