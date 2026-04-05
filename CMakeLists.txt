# Copyright (c)
# 	2021 Sharjeel Ali <sharjeelali@cmail.carleton.ca>
# 	2016 Doran Nussbaum <nussbaum@scs.carleton.ca>

cmake_minimum_required(VERSION 3.16)

# -------------------------
# Project
# -------------------------
set(PROJ_NAME Assignment1)
project(${PROJ_NAME} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -------------------------
# Sources
# -------------------------
add_executable(${PROJ_NAME}
    ${PROJECT_SOURCE_DIR}/main.cpp

    ${PROJECT_SOURCE_DIR}/src/app.cpp
    ${PROJECT_SOURCE_DIR}/src/geometry.cpp
    ${PROJECT_SOURCE_DIR}/src/geometry_manager.cpp
    ${PROJECT_SOURCE_DIR}/src/scene_node.cpp
    ${PROJECT_SOURCE_DIR}/src/camera.cpp

    ${PROJECT_SOURCE_DIR}/include/app.h
    ${PROJECT_SOURCE_DIR}/include/geometry.h
    ${PROJECT_SOURCE_DIR}/include/geometry_manager.h
    ${PROJECT_SOURCE_DIR}/include/scene_node.h
    ${PROJECT_SOURCE_DIR}/include/camera.h
)

target_include_directories(${PROJ_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/include
)

# -------------------------
# OpenGL
# -------------------------
find_package(OpenGL REQUIRED)
target_link_libraries(${PROJ_NAME} PRIVATE OpenGL::GL)

# -------------------------
# Local 3rd-party libraries
# -------------------------
# Default path; can be overridden when configuring:
#   cmake -S . -B build -DLIBRARY_PATH="C:/Libraries"
set(LIBRARY_PATH "C:/Libraries" CACHE PATH "Path to the provided libraries folder (include/ and lib/)")

target_include_directories(${PROJ_NAME} PRIVATE
    ${LIBRARY_PATH}/include
)

# -------------------------
# GLEW / GLUT / SOIL
# -------------------------
if(WIN32)
    # Common names in course packs:
    #   glew32s.lib, freeglut.lib, SOIL.lib
    find_library(GLEW_LIBRARY  NAMES glew32s glew32  HINTS ${LIBRARY_PATH}/lib REQUIRED)
    find_library(GLUT_LIBRARY  NAMES freeglut glut    HINTS ${LIBRARY_PATH}/lib REQUIRED)
    find_library(SOIL_LIBRARY  NAMES SOIL             HINTS ${LIBRARY_PATH}/lib REQUIRED)

    target_link_libraries(${PROJ_NAME} PRIVATE
        ${GLEW_LIBRARY}
        ${GLUT_LIBRARY}
        ${SOIL_LIBRARY}
    )

    # Copy runtime DLLs (if your pack provides them)
    # If your pack uses different DLL names, adjust these lines.
    foreach(dll freeglut.dll glew32.dll SOIL.dll)
        if(EXISTS "${LIBRARY_PATH}/lib/${dll}")
            add_custom_command(TARGET ${PROJ_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${LIBRARY_PATH}/lib/${dll}"
                        "$<TARGET_FILE_DIR:${PROJ_NAME}>"
            )
        endif()
    endforeach()

    # Visual Studio: use _d postfix for Debug builds (matches some packs)
    set_target_properties(${PROJ_NAME} PROPERTIES DEBUG_POSTFIX _d)

else()
    # Prefer config packages when available; fall back to find_library
    find_library(GLEW_LIBRARY NAMES GLEW REQUIRED)
    find_library(GLUT_LIBRARY NAMES glut GLUT freeglut REQUIRED)
    find_library(SOIL_LIBRARY NAMES SOIL SOIL2 REQUIRED)

    target_link_libraries(${PROJ_NAME} PRIVATE
        ${GLEW_LIBRARY}
        ${GLUT_LIBRARY}
        ${SOIL_LIBRARY}
    )
endif()

# -------------------------
# Helpful warnings (optional)
# -------------------------
if(MSVC)
    target_compile_options(${PROJ_NAME} PRIVATE /W3)
else()
    target_compile_options(${PROJ_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()
