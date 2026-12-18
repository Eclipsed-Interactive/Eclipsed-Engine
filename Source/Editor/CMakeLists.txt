create_executable(WIN32)

include_core_pch()

link(
    PRIVATE
        Core

        EclipsedEngine
        ImGui
        Reflection    
        EclipsedEntry
)