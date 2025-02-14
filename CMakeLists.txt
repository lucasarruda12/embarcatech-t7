# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 1.5.1)
set(toolchainVersion 13_3_Rel1)
set(picotoolVersion 2.1.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(modgame C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1
add_executable(modgame 
    src/modgame.c
    src/question.c
    src/display.c
    src/music.c
    src/wifi.c
    include/inc/ssd1306_i2c.c
)

pico_set_program_name(modgame "modgame")
pico_set_program_version(modgame "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(modgame 0)
pico_enable_stdio_usb(modgame 1)

pico_add_library(example_lwip_http_util NOFLAG)
pico_mirrored_target_link_libraries(example_lwip_http_util INTERFACE
        pico_lwip_http
        pico_lwip_mbedtls
        )

# Add the standard library to the build
target_link_libraries(modgame
        pico_stdlib    
        pico_rand
        hardware_i2c
        hardware_pwm
        hardware_timer
        pico_cyw43_arch_lwip_threadsafe_background
        example_lwip_http_util
        )
        
# Add the standard include files to the build
target_include_directories(modgame PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
)

pico_add_extra_outputs(modgame)

