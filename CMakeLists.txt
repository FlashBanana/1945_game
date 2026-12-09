cmake_minimum_required(VERSION 3.18)
project(1945 LANGUAGES C)

file(GLOB_RECURSE SOURCES src/*.c)
file(GLOB_RECURSE ENGINE src/engine/*.c)
file(GLOB_RECURSE UI src/UI/*.c)
file(GLOB_RECURSE WEAPONS src/Weapons/*.c)
file(GLOB_RECURSE COLLECTIONS src/collections/*.c)
file(GLOB_RECURSE ENTITIES src/entities/*.c)
add_executable(1945 ${SOURCES} ${ENGINE} ${UI} ${WEAPONS} ${COLLECTIONS} ${ENTITIES})
target_include_directories(1945 PRIVATE include include/engine include/UI include/Weapons include/collections include/entities)

target_link_directories(1945 PRIVATE lib)
target_link_libraries(1945 PRIVATE raylibdll)


add_custom_command(TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945>
)

add_custom_command(TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}
        $<TARGET_FILE_DIR:1945>/resources
)

# WIN32, APPLE, UNIX
# if (WIN32)
#     message(STATUS "I'm on WINDOWS!")
# elseif(APPLE) 
#     message(STATUS "I'm on MAC!")
# elseif(UNIX)
#     message(STATUS "I'm on Unix (maybe)!")
# endif()
