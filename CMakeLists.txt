cmake_minimum_required(VERSION 3.18)
project(1945 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS src/*.c)

set(GAME_INCLUDE_DIRS
    include
    include/engine
    include/UI
    include/Weapons
    include/collections
    include/entities
)

add_executable(1945 ${GAME_SOURCES})
target_include_directories(1945 PRIVATE ${GAME_INCLUDE_DIRS})

target_link_directories(1945 PRIVATE lib)
target_link_libraries(1945 PRIVATE raylibdll)

add_custom_command(TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945>
)

add_custom_command(TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:1945>/resources
)

# --- UNIT TESTS (Clove-Unit) -----------------------------------------------
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.c)

if(TEST_SOURCES)
    # The game's main.c is excluded so there is a single entry point (the test runner)
    set(GAME_SOURCES_NO_MAIN ${GAME_SOURCES})
    list(FILTER GAME_SOURCES_NO_MAIN EXCLUDE REGEX ".*/main\\.c$")

    add_executable(run_tests EXCLUDE_FROM_ALL
        ${TEST_SOURCES}
        ${GAME_SOURCES_NO_MAIN}
    )

    target_include_directories(run_tests PRIVATE tests ${GAME_INCLUDE_DIRS})

    target_link_directories(run_tests PRIVATE lib)
    target_link_libraries(run_tests PRIVATE raylibdll)

    add_custom_command(TARGET run_tests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:run_tests>
    )

    add_custom_command(TARGET run_tests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/resources
            $<TARGET_FILE_DIR:run_tests>/resources
    )
endif()
