include("${ECL_ENGINE_DIR}/CMake/common.cmake")

SetProjectKey(Renderer)
GenerateCoreApiFile(RENDERER_API)

GenerateProject()

target_link_libraries(Renderer PUBLIC 
    Core
    stb_image
    Input
)

SetFolder("Modules")