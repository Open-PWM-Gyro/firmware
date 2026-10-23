cmake_minimum_required(VERSION 3.22)


# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME Open_PWM_Gyro)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Device support (CMSIS core + STM32C5 device files)
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    "startup_stm32c551xx.c"
    "Core/Src/main.c"
    "Core/Src/syscalls.c"
    "Core/Src/sysmem.c"
    "Core/Src/system_stm32c5xx.c"
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    "Drivers/CMSIS/Include"
    "Drivers/CMSIS/Device/ST/STM32C5xx/Include"
)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # AHRS library
    "Lib/AHRS/Src/ahrs.c"
    # App library
    "Lib/App/Src/app.c"
    # Clock library
    "Lib/Clock/Src/clock.c"
    # Debug library
    "Lib/Debug/Src/debug.c"
    # IMU library
    "Lib/IMU/Src/imu.c"
    "Lib/IMU/Src/imu_exti.c"
    "Lib/IMU/Src/spi1.c"
    # LED library
    "Lib/LED/Src/led.c"
    # 3D math library
    "Lib/Math3D/Src/math3d.c"
    # PWM library
    "Lib/PWM/Src/pwm.c"
    "Lib/PWM/Src/timers.c"
    # Receiver library
    "Lib/Receiver/Src/ibus.c"
    "Lib/Receiver/Src/receiver.c"
    "Lib/Receiver/Src/usart1.c"
    # SysTick library
    "Lib/SysTick/Src/systick.c"
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    "Lib/AHRS/Inc"
    "Lib/App/Inc"
    "Lib/Clock/Inc"
    "Lib/Common/Inc"
    "Lib/Debug/Inc"
    "Lib/IMU/Inc"
    "Lib/LED/Inc"
    "Lib/Math3D/Inc"
    "Lib/PWM/Inc"
    "Lib/Receiver/Inc"
    "Lib/SysTick/Inc"
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    STM32C551xx
    $<$<CONFIG:Debug>:DEBUG>
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    ${TOOLCHAIN_LINK_LIBRARIES}
)

# Add the map file to the list of files to be removed with 'clean' target
set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES ${CMAKE_PROJECT_NAME}.map)
