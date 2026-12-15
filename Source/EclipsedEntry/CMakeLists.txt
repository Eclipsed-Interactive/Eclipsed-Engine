include("${ECL_ENGINE_DIR}/CMake/common.cmake")

SetProjectKey(EclipsedEntry)

if(BUILD_EDITOR)
    CreateStaticProject()

    target_link_libraries(EclipsedEntry PUBLIC
        Core
        EclipsedEngine
    )
else()
    GenerateExecutable(WIN32)

    set_target_properties(EclipsedEntry PROPERTIES OUTPUT_NAME "${GAME_NAME}")

    target_link_libraries(EclipsedEntry PRIVATE
        EclipsedEngine
        OpenGL_Renderer
        Audio_FMOD
    )

    target_link_options(EclipsedEntry PRIVATE
        "/WHOLEARCHIVE:$<TARGET_FILE:EclipsedEngine>"
        "/WHOLEARCHIVE:$<TARGET_FILE:Renderer>"
        "/WHOLEARCHIVE:$<TARGET_FILE:Physics>"
        "/WHOLEARCHIVE:$<TARGET_FILE:AssetSystem>"
    )
endif()
