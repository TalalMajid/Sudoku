cmake_minimum_required(VERSION 3.26)
project(SudokuGame)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

add_executable(SudokuGame main.cpp
        DynamicArray.h
        Stack.h
        HashSet.h
        PriorityQueue.h
        HighScoreBST.h
        RoundedButton.h
        SudokuGame.h
        UserManager.h
        HighScoreManager.h
        SudokuUI.h
        GameStructures.h
)
target_link_libraries(SudokuGame sfml-graphics sfml-window sfml-system)

# Make the SFML runtime DLLs available beside the executable when using the
# shared SFML package on Windows.
if(WIN32)
    add_custom_command(TARGET SudokuGame POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:sfml-graphics>"
            "$<TARGET_FILE:sfml-window>"
            "$<TARGET_FILE:sfml-system>"
            "$<TARGET_FILE_DIR:SudokuGame>"
            COMMAND_EXPAND_LISTS
    )
endif()
