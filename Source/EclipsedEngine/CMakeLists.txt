create_library()
include_core_pch()

add_source_dir("${ECL_ENGINE_DIR}/Source/Generated")

link(
    PUBLIC
        Core
        Input
        Audio
        ECS
        Renderer
        Physics
        Reflection
        Serialization
        AssetSystem

    PRIVATE ImGui
)

link_if_enabled(ENABLE_NETWORKING PUBLIC Networking)