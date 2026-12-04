cmake_minimum_required(VERSION 3.25)
include(FetchContent)

set(FETCHCONTENT_FULLY_DISCONNECTED ON)
set(FETCHCONTENT_BASE_DIR ${CMAKE_SOURCE_DIR}/dependencies)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

project(tp_5 LANGUAGES CXX)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wshadow -fsanitize=address,undefined")
endif()

#----------------------------------------
# Mandatory: Add any new source files here
set(sources
)

# Optional: Add any new header files here
set(headers
	# src/classe.hpp
	# src/comparateur.hpp
	# src/echantillon.hpp
	# src/histogramme.hpp
	src/valeur.hpp
)
#----------------------------------------

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)
FetchContent_MakeAvailable(Catch2)

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

add_library(tp_5 INTERFACE)
target_sources(tp_5 INTERFACE ${sources} ${headers})
target_include_directories(tp_5 INTERFACE src)

add_executable(tp5_test)
target_link_libraries(tp5_test PRIVATE Catch2::Catch2WithMain tp_5)
target_sources(tp5_test PRIVATE test/tp5_test.cpp)

add_executable(tp5_histo)
target_link_libraries(tp5_histo PRIVATE tp_5)
target_sources(tp5_histo PRIVATE src/main_histo.cpp)

add_executable(tp5_histo_hsv)
target_link_libraries(tp5_histo_hsv PRIVATE tp_5)
target_sources(tp5_histo_hsv PRIVATE src/main_histo_hsv.cpp)
target_include_directories(tp5_histo_hsv PRIVATE dependencies/CImg)

add_executable(sandbox)
target_link_libraries(sandbox PRIVATE tp_5)
target_sources(sandbox PRIVATE sandbox/main.cpp)
target_include_directories(sandbox PRIVATE sandbox/src)
