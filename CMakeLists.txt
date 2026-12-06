cmake_minimum_required(VERSION 3.10)

project(GroupProjectDueTDY)


set(SDL2_PATH "${CMAKE_SOURCE_DIR}/SDL2.0")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -lmingw32")
set(CMAKE_EXE_LINKER_FLAGS "-static-libgcc -static-libstdc++")

include_directories(${SDL2_PATH}/include)
link_directories(${SDL2_PATH}/lib)

add_executable(GroupProjectDueTDY
        main.cpp
        SDL_Plotter.h SDL_Plotter.cpp
        game_constants.h
        maze.h maze.cpp
        player.h player.cpp
        enemy.h enemy.cpp
        graphics.h graphics.cpp
        game.h game.cpp)

target_link_libraries(GroupProjectDueTDY mingw32 SDL2main SDL2 SDL2_mixer)


add_custom_command(TARGET GroupProjectDueTDY POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SDL2_PATH}/bin/SDL2.dll
        ${SDL2_PATH}/bin/SDL2_mixer.dll
        $<TARGET_FILE_DIR:GroupProjectDueTDY>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/levels
        $<TARGET_FILE_DIR:GroupProjectDueTDY>/levels)