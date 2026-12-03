include("${CMAKE_SOURCE_DIR}/CMake/common.cmake")

SetProjectKey(Sandbox)

GenerateExecutable(WIN32)

target_link_libraries(Sandbox PRIVATE 
    EclipsedEngine
    EclipsedEntry
)