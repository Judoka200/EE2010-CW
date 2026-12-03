cmake_minimum_required(VERSION 3.23)

project(EE2010_CW VERSION 1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 14)             
set(CMAKE_CXX_STANDARD_REQUIRED True)



include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW ON
    SYSTEM)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_MakeAvailable(SFML)



# ---- game logic: everything in src/ except the two mains ----

file(COPY ${CMAKE_SOURCE_DIR}/assets
     DESTINATION ${CMAKE_BINARY_DIR})
     
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(FILTER SOURCES EXCLUDE REGEX ".*/main(_1)?\\.cpp$")

add_library(game STATIC ${SOURCES}
)
target_include_directories(game PUBLIC src)

# ---- SFML UI (src/main.cpp) ----
add_executable(main src/main.cpp
    src/combat.cpp
    src/combat.h
        src/enemyGeneration.cpp
        src/enemyGeneration.h)
target_link_libraries(main PRIVATE game SFML::Graphics)






add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:main>/assets
)

SET(CMAKE_INCLUDE_PATH ${CMAKE_INCLUDE_PATH} "C:/Program Files/boost/boost_1_68_0")
SET(CMAKE_LIBRARY_PATH ${CMAKE_LIBRARY_PATH} "C:/Program Files/boost/boost_1_68_0/libs")
include_directories(.)

#[[find_package(Boost 1.68.0 COMPONENTS system filesystem REQUIRED)]]

find_package(Boost 1.68.0)

if(Boost_FOUND)

    message(STATUS "Boost_INCLUDE_DIRS: ${Boost_INCLUDE_DIRS}")
    message(STATUS "Boost_LIBRARIES: ${Boost_LIBRARIES}")
    message(STATUS "Boost_VERSION: ${Boost_VERSION}")

    include_directories(${Boost_INCLUDE_DIRS})

endif()

if(Boost_FOUND)

    target_link_libraries(main PRIVATE ${Boost_LIBRARIES})

endif()


# ---- console test build (src/main_1.cpp) ----
