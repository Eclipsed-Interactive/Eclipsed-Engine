add_library(asio INTERFACE)

target_include_directories(asio INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(asio PROPERTIES FOLDER "Externals")

    set_target_properties(asio PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
        ARCHIVE_OUTPUT_DIRECTORY                "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
        ARCHIVE_OUTPUT_DIRECTORY_DEBUG          "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
        ARCHIVE_OUTPUT_DIRECTORY_RELEASE        "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
        ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
        ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL     "${ECL_ENGINE_DIR}/Bin/Externals/Libs/$<CONFIG>"
    )
