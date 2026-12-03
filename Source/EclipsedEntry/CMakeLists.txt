include("${CMAKE_SOURCE_DIR}/CMake/common.cmake")

SetProjectKey(EclipsedEntry)

CreateStaticProject()

target_link_libraries(EclipsedEntry PUBLIC 
    Core
    EclipsedEngine
)