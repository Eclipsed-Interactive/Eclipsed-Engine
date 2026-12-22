include("${ECL_ENGINE_DIR}/CMake/common.cmake")

SetProjectKey(AssetSystem)
GenerateCoreApiFile(ASSETSYSTEM_API)

GenerateProject()

target_link_libraries(AssetSystem PUBLIC 
    Core 
    FreeType
    OpenGL
    fmod
    Audio
    Renderer
    Audio
    Serialization
)

SetFolder("Modules")