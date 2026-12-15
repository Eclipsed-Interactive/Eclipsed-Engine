cmake_minimum_required(VERSION "4.0.0")

set(ECL_ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Eclipsed engine root")

set(GAME_PROJECT_DIR "${ECL_ENGINE_DIR}/Sandbox" CACHE STRING "Root of the game project (Content/, Generated/, Settings/)")
get_filename_component(GAME_NAME "${GAME_PROJECT_DIR}" NAME)

# Enable optimisation in debug
#cmake_policy(SET CMP0184 NEW)
#set(CMAKE_MSVC_RUNTIME_CHECKS "")
#set(CMAKE_CXX_FLAGS_DEBUG "-O2")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF) # Not using C++20 modules; skip the dependency scan step

set(CMAKE_PCH_INSTANTIATE_TEMPLATES ON)
# set(CMAKE_UNITY_BUILD ON)

option(BUILD_EDITOR "If enabled, then builds the editor." ON)
option(USE_SANDBOX "If enabled, then builds the editor." ON)

add_compile_definitions(
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

if(BUILD_EDITOR)
    include(CMake/generate/editor.cmake)
else()
    include(CMake/generate/game.cmake)
endif()

project(${PROJ_NAME} LANGUAGES ${PROJ_LANGUAGES})

set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")

option(ENABLE_NETWORKING "Includes the network engine in game build." ON)
if(${ENABLE_NETWORKING})
    add_compile_definitions(ECLIPSED_NETWORKING)
endif()

option(ENABLE_STEAM_SDK "Enables the steam sdk." ON)
if(${ENABLE_STEAM_SDK})
    add_compile_definitions(ENABLE_STEAM_SDK)
endif()

option(ENABLE_DISCORD_SDK "Enables the discord sdk." ON)
if(${ENABLE_DISCORD_SDK})
    add_compile_definitions(ENABLE_DISCORD_SDK)
endif()

add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/cereal)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/FreeType)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/stb_image)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/rapidjson)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/box2d)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/asio)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/FontAwesome)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/ImGui)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Source/Externals/steamsdk/CMakeLists.txt")
    add_subdirectory(${ECL_ENGINE_DIR}/Source/Externals/steamsdk)
    add_compile_definitions(STEAMSDK_PRESENT)
endif()

if(USE_SANDBOX)
    add_compile_definitions("CONTENT_PATH=\"${ECL_ENGINE_DIR}/Sandbox\"")
else()
    add_compile_definitions("CONTENT_PATH=\"${CMAKE_SOURCE_DIR}\"")
endif()

add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Core)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Audio)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/AssetSystem)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Input)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/ECS)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Renderer)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Physics)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Reflection)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Networking)
add_subdirectory(${ECL_ENGINE_DIR}/Source/Modules/Serialization)
add_subdirectory(${ECL_ENGINE_DIR}/Source/EclipsedEngine)
add_subdirectory(${ECL_ENGINE_DIR}/Source/EclipsedEntry)

if(BUILD_EDITOR)
    add_subdirectory(${ECL_ENGINE_DIR}/Source/Editor)
else()
    add_subdirectory("${GAME_PROJECT_DIR}" "${CMAKE_BINARY_DIR}/Game")

    target_link_libraries(EclipsedEntry PRIVATE ${GAME_NAME})
    target_link_options(EclipsedEntry PRIVATE "/WHOLEARCHIVE:$<TARGET_FILE:${GAME_NAME}>")
endif()

file(GLOB SUBDIRS LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/Plugins/*"
)

foreach(DIR ${SUBDIRS})
    if(IS_DIRECTORY "${DIR}")
        get_filename_component(DIR_NAME "${DIR}" NAME)
        string(REPLACE "-" "_" DIR_NAME "${DIR_NAME}")

        add_subdirectory("${DIR}")

        if(BUILD_EDITOR)
            add_dependencies(Editor ${DIR_NAME})
        endif()
    endif()
endforeach()



if(BUILD_EDITOR)
    file(GLOB SUBDIRS LIST_DIRECTORIES true
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/Tools/*"
    )

    foreach(DIR ${SUBDIRS})
        if(IS_DIRECTORY "${DIR}")
            get_filename_component(DIR_NAME "${DIR}" NAME)
            string(REPLACE "-" "_" DIR_NAME "${DIR_NAME}")

            add_subdirectory("${DIR}")

            add_dependencies(Editor ${DIR_NAME})
        endif()
    endforeach()

    set_property(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        PROPERTY VS_STARTUP_PROJECT Editor
    )
else()
    set_property(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        PROPERTY VS_STARTUP_PROJECT EclipsedEntry
    )
endif()

# foreach(_tgt ALL_BUILD ZERO_CHECK)
#     if(TARGET ${_tgt})
#         set_target_properties(${_tgt} PROPERTIES
#             VS_INTERMEDIATE_DIRECTORY "${CMAKE_BINARY_DIR}/Intermediate/${_tgt}"
#         )
#     endif()
# endforeach()

if(CMAKE_GENERATOR MATCHES "Visual Studio")
    list(APPEND CMAKE_VS_GLOBALS
        "BaseIntermediateOutputPath=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/"
        "IntermediateOutputPath=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/$(Platform)/$(Configuration)/"
        "IntDir=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/$(Platform)/$(Configuration)/"
    )
endif()




if(CMAKE_GENERATOR MATCHES "Visual Studio")
    list(APPEND CMAKE_VS_GLOBALS
        "OutDir=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/$(Platform)/$(Configuration)/"
        "BaseIntermediateOutputPath=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/"
        "IntermediateOutputPath=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/$(Platform)/$(Configuration)/"
        "IntDir=${CMAKE_BINARY_DIR}/Intermediate/$(MSBuildProjectName)/$(Platform)/$(Configuration)/"
    )
endif()
if(BUILD_EDITOR)
    include(CMake/packaging.cmake)
    InstallCMakePackage()
endif()
