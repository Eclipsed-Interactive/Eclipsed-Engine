include("${ECL_ENGINE_DIR}/CMake/common.cmake")

SetProjectKey(OpenGL_Renderer)

CreateSharedProject()

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/OpenGL")

target_link_libraries(OpenGL_Renderer 
    PUBLIC 
        EclipsedEngine

    PRIVATE
        OpenGL
        ImGui
)

# glfw3.h must not pull in <GL/gl.h>; glad provides the GL headers (breaks unity builds otherwise)
target_compile_definitions(OpenGL_Renderer PRIVATE GLFW_INCLUDE_NONE)

SetFolder("Plugins")


get_target_property(TYPE OpenGL_Renderer TYPE)
get_target_property(LINKS OpenGL_Renderer LINK_LIBRARIES)

set_target_properties(OpenGL_Renderer PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Plugins"
    ARCHIVE_OUTPUT_DIRECTORY_DEBUG          "${ECL_ENGINE_DIR}/Bin/Plugins"
    ARCHIVE_OUTPUT_DIRECTORY_RELEASE        "${ECL_ENGINE_DIR}/Bin/Plugins"
    ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${ECL_ENGINE_DIR}/Bin/Plugins"
    ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL     "${ECL_ENGINE_DIR}/Bin/Plugins"

    LIBRARY_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Plugins"
    LIBRARY_OUTPUT_DIRECTORY_DEBUG          "${ECL_ENGINE_DIR}/Bin/Plugins"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE        "${ECL_ENGINE_DIR}/Bin/Plugins"
    LIBRARY_OUTPUT_DIRECTORY_RELWITHDEBINFO "${ECL_ENGINE_DIR}/Bin/Plugins"
    LIBRARY_OUTPUT_DIRECTORY_MINSIZEREL     "${ECL_ENGINE_DIR}/Bin/Plugins"

    RUNTIME_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Plugins"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG          "${ECL_ENGINE_DIR}/Bin/Plugins"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE        "${ECL_ENGINE_DIR}/Bin/Plugins"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${ECL_ENGINE_DIR}/Bin/Plugins"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL     "${ECL_ENGINE_DIR}/Bin/Plugins"
)