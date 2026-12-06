cmake_minimum_required(VERSION 3.10)

project(GroupProjectDueTDY)

# SDL2 + SDL2_mixer are kept inside the project, in the SDL2.0 folder
set(SDL2_PATH "${CMAKE_SOURCE_DIR}/SDL2.0")

# Note: no -lmingw32 here. Without SDL2main it isn't needed (the
# compiler adds it on its own, in the right order), and listing it
# first makes newer MinGW link its own main() instead of ours.
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
set(CMAKE_EXE_LINKER_FLAGS "-static-libgcc -static-libstdc++")

include_directories(${SDL2_PATH}/include)
link_directories(${SDL2_PATH}/lib)

#------------------------------------------------------------
# The full game (starts in game_main.cpp)
#------------------------------------------------------------
add_executable(GroupProjectDueTDY
        game_main.cpp
        SDL_Plotter.h SDL_Plotter.cpp
        game_constants.h
        maze.h maze.cpp
        player.h player.cpp
        game_settings.h
        maze_tools.h maze_tools.cpp
        enemy.h enemy.cpp
        graphics.h graphics.cpp
        game.h game.cpp)

# SDL_MAIN_HANDLED lets main() be a plain "int main()" on Windows
target_compile_definitions(GroupProjectDueTDY PRIVATE SDL_MAIN_HANDLED)
target_link_libraries(GroupProjectDueTDY SDL2 SDL2_mixer)

# After every build: copy the SDL DLLs and the levels next to the .exe
add_custom_command(TARGET GroupProjectDueTDY POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${SDL2_PATH}/bin/SDL2.dll
                ${SDL2_PATH}/bin/SDL2_mixer.dll
                $<TARGET_FILE_DIR:GroupProjectDueTDY>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/levels
                $<TARGET_FILE_DIR:GroupProjectDueTDY>/levels)

#------------------------------------------------------------
# The team's own main.cpp, kept unchanged as a separate test
# program (draws the maze and prints key codes)
#------------------------------------------------------------
add_executable(TeamMainTest
        main.cpp
        SDL_Plotter.h SDL_Plotter.cpp
        game_constants.h
        maze.h maze.cpp
        player.h player.cpp)

# Same switch, so the team's "int main()" also compiles on Windows
target_compile_definitions(TeamMainTest PRIVATE SDL_MAIN_HANDLED)
target_link_libraries(TeamMainTest SDL2 SDL2_mixer)