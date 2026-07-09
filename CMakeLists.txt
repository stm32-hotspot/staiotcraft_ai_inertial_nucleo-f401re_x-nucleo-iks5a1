cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME STAIOTCRAFT_AI_Inertial_NUCLEO-F401RE_X-NUCLEO-IKS5A1)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

file(GLOB APP_AI_INERTIAL_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/AI_INERTIAL/App/*.c
)

file(GLOB X_CUBE_MEMS1_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/X-CUBE-MEMS1/Target/*.c
)

file(GLOB PNP_MODEL_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/Addons/PnPL/AppModel/*.c
)

file(GLOB PNP_COMPONENT_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/Addons/PnPL/Components/*.c
)

file(GLOB PNP_MANAGER_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/ST/PnPLCompManager/Src/*.c
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    ${APP_AI_INERTIAL_SOURCES}
    ${X_CUBE_MEMS1_SOURCES}
    ${PNP_MODEL_SOURCES}
    ${PNP_COMPONENT_SOURCES}
    ${PNP_MANAGER_SOURCES}
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/custom_bus.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/stlink_transport.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/Third_Party/Parson_DataOoExchange/parson/parson.c
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_CURRENT_SOURCE_DIR}/AI_INERTIAL/App
    ${CMAKE_CURRENT_SOURCE_DIR}/X-CUBE-MEMS1/Target
    ${CMAKE_CURRENT_SOURCE_DIR}/Addons/PnPL/AppModel
    ${CMAKE_CURRENT_SOURCE_DIR}/Addons/PnPL/Components
    ${CMAKE_CURRENT_SOURCE_DIR}/Addons/smart_sensors
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/ST/PnPLCompManager/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/ST/CMSIS/DSP/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Middlewares/Third_Party/Parson_DataOoExchange/parson
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/BSP/Components/Common
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)

# Parson serializes JSON numbers using floating-point printf formats.
# With newlib-nano, this must be explicitly enabled or numeric fields can be emitted as empty.
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE -u _printf_float)

add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary
            $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
            $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}>/$<TARGET_FILE_BASE_NAME:${CMAKE_PROJECT_NAME}>.bin
    COMMENT "Generating binary image (.bin)"
)
