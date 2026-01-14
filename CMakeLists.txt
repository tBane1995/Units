cmake_minimum_required(VERSION 3.10)
project(Units VERSION 1.0 LANGUAGES CXX)

# ========================
# EXECUTABLE
# ========================
add_executable(${PROJECT_NAME}
    Units/src/main.cpp
    Units/src/objects.cpp
    Units/include/objects.hpp
)

# ========================
# SOURCE GROUPS (VS)
# ========================
source_group(
    TREE ${CMAKE_SOURCE_DIR}/Units/src
    PREFIX "Source Files"
    FILES Units/src/main.cpp Units/src/objects.cpp
)

source_group(
    TREE ${CMAKE_SOURCE_DIR}/Units/include
    PREFIX "Header Files"
    FILES Units/include/objects.hpp
)

# ========================
# INCLUDES
# ========================
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/Units/include
)

# ========================
# C++ STANDARD
# ========================
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# ========================
# SFML 2.6.2
# ========================
set(SFML_DIR "C:/SFML-2.6.2/lib/cmake/SFML")

find_package(SFML 2.6.2 COMPONENTS
    graphics
    window
    system
    audio
    REQUIRED
)

target_link_libraries(${PROJECT_NAME}
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

# ========================
# WORKING DIRECTORY (ASSETS)
# ========================
set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/Units
)

# ========================
# SFML DLL PATH (Windows)
# ========================
set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_DEBUGGER_ENVIRONMENT
    "PATH=%PATH%;C:\\SFML-2.6.2\\bin"
)