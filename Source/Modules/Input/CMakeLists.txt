include("${ECL_ENGINE_DIR}/CMake/common.cmake")

SetProjectKey(Input)
GenerateCoreApiFile(INPUT_API)

GenerateProject()

target_link_libraries(Input PUBLIC 
    Core
    ImGui
)

SetFolder("Modules")