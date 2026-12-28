cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(zBot VERSION 3.0.0 LANGUAGES CXX)

set(SOURCES
    src/gui.cpp
    src/keybinds.cpp
    src/physicsbypass.cpp
    src/playbackmanager.cpp
    src/recordmanager.cpp
    src/speedhackaudio.cpp
    # src/clickbetweenframescompat.cpp
    # src/zPracticeMode/practicemode.cpp
)

foreach(OPTIONAL_SOURCE
    src/framecounting.cpp
    src/zClickbot/clickbot.cpp
    src/zKeyChecker/keychecker.cpp
)
    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${OPTIONAL_SOURCE}")
        list(APPEND SOURCES "${OPTIONAL_SOURCE}")
        if (OPTIONAL_SOURCE STREQUAL "src/zClickbot/clickbot.cpp")
            set(HAS_ZCLICKBOT TRUE)
        endif()
    else()
        message(STATUS "Optional source not found, skipping: ${OPTIONAL_SOURCE}")
    endif()
endforeach()

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    src
)

if (HAS_ZCLICKBOT)
    target_compile_definitions(${PROJECT_NAME} PRIVATE ZBOT_HAS_CLICKBOT)
endif()

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} $ENV{GEODE_SDK}/build)

CPMAddPackage("gh:maxnut/GDReplayFormat#9c32b5529067901418ea6e4dfbd36437dc8712bc")
CPMAddPackage("gh:matcool/gd-imgui-cocos#b93f08ccef778a53ebba09b20c347f6a63980119")
target_compile_definitions(${PROJECT_NAME} PRIVATE MOD_VERSION="${CMAKE_PROJECT_VERSION}")

if (WIN32)
target_link_libraries(${PROJECT_NAME} imgui-cocos libGDR)
elseif (APPLE)
target_link_libraries(${PROJECT_NAME} imgui-cocos libGDR "-framework IOKit")
endif()


setup_geode_mod(${PROJECT_NAME})
