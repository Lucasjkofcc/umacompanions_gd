cmake_minimum_required(VERSION 3.25)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(UmaCompanions VERSION 1.0.0)

add_library(${PROJECT_NAME} SHARED
	src/Art.cpp
	src/PlayAs.cpp
	src/Companion.cpp
	src/Lines.cpp
	src/Lore.cpp
	src/Story.cpp
	src/Menu.cpp
	src/main.cpp
)

option(UMA_TEST "Inclui o roteiro de teste automático" OFF)
if (UMA_TEST)
	target_sources(${PROJECT_NAME} PRIVATE test/autotest.cpp)
endif()

if (NOT DEFINED ENV{GEODE_SDK})
	message(FATAL_ERROR "Defina GEODE_SDK (o build.sh faz isso)")
endif()
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})
