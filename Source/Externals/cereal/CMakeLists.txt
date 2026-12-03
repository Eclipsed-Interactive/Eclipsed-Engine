add_library(cereal INTERFACE)
include("${ECL_ENGINE_DIR}/CMake/common.cmake")
target_include_directories(cereal INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(cereal PROPERTIES 
    FOLDER "Externals"
    EXCLUDE_FROM_ALL TRUE
)

set_target_properties(cereal PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
    ARCHIVE_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
    ARCHIVE_OUTPUT_DIRECTORY_DEBUG          "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
    ARCHIVE_OUTPUT_DIRECTORY_RELEASE        "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
    ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
    ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL     "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
)