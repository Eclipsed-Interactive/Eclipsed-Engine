include_guard(GLOBAL)

set(ECL_ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Eclipsed engine root")
set(GAME_PROJECT_DIR "${ECL_ENGINE_DIR}/Sandbox" CACHE STRING "Root of the game project (Content/, Generated/, Settings/)")

option(BUILD_EDITOR "Build the editor." ON)
if(BUILD_EDITOR)
    add_compile_definitions(EDITOR)
endif()

option(USE_SANDBOX "Use the Sandbox project as content path." ON)
if(USE_SANDBOX)
    add_compile_definitions("CONTENT_PATH=\"${GAME_PROJECT_DIR}\"")
else()
    add_compile_definitions("CONTENT_PATH=\"${ECL_ENGINE_DIR}\"")
endif()


option(ENABLE_NETWORKING "Include the network engine." ON)
if(ENABLE_NETWORKING)
    add_compile_definitions(ECLIPSED_NETWORKING)
endif()

option(ENABLE_STEAM_SDK "Enable the Steam SDK." ON)
if(ENABLE_STEAM_SDK)
    add_compile_definitions(ENABLE_STEAM_SDK)
endif()

option(ENABLE_DISCORD_SDK "Enable the Discord SDK." ON)
if(ENABLE_DISCORD_SDK)
    add_compile_definitions(ENABLE_DISCORD_SDK)
endif()

option(ECL_UNITY_BUILD "Use unity builds." ON)
set(ECL_LIBRARY_TYPE "STATIC" CACHE STRING "Default library type for create_library()")
set_property(CACHE ECL_LIBRARY_TYPE PROPERTY STRINGS STATIC SHARED)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF) 

set(CMAKE_PCH_INSTANTIATE_TEMPLATES ON)

set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")