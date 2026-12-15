set(GAME_NAME "Eclipsed-Engine-Game" CACHE STRING "Name of the game project and executable")

set(PROJ_NAME ${GAME_NAME})
set(PROJ_LANGUAGES C CXX)

add_compile_definitions(ECL_STATIC_BUILD)

set(PLUGIN_LIBRARY_TYPE STATIC)