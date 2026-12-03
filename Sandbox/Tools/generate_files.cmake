include_guard(GLOBAL)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Content") 
    # file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/Content/Temp.h" 
    #     "// This is just a temporary header.\n" 
    #     "// It exists because the project has not been given\n" 
    #     "// any real source files yet.\n" 
    #     "//\n" 
    #     "// One day, a real header will take its place.\n" 
    #     "// Until then, Temp.h is here to keep the Content\n" 
    #     "// directory alive and remind us that this project\n" 
    #     "// is only getting started.\n" 
    # ) 
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Generated/Main.hpp")
    # file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/Generated/Main.hpp"
    #     "#pragma once\n"
    #     "\n"
    #     "#include \"Plugin.Core.hpp\"\n\n"
    #     "extern \"C\"\n"
    #     "{\n"
    #     "\tDLL void Init();\n" 
    #     "}\n"
    # )
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Generated/Main.cpp")
    # file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/Generated/Main.cpp"
    #     "#include \"Main.hpp\"\n"
    #     "\n"
    #     "void Init()\n"
    #     "{\n"
    #     "\n" 
    #     "}\n"
    # )
endif()

if(NOT EXISTS "{CMAKE_CURRENT_SOURCE_DIR}/Content/Main.hpp")
    # file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/Generated/Plugin.Core.hpp"
    #     "#pragma once\n"
    #     "\n"
    #     "#define DLL __declspec(dllexport)\n"
    # )
endif()