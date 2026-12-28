cmake_minimum_required(VERSION 3.28)

# NOTE: update EXECUTABLE_NAME in .github/workflows/cmake.yml when changing executable name in this file
# for now, the project name is used as the executable name
set(MAIN_PROJECT_NAME "oop")
set(MAIN_EXECUTABLE_NAME "${MAIN_PROJECT_NAME}_main")
set(MAIN_LIBRARY_NAME "${MAIN_PROJECT_NAME}")
set(TESTS_EXECUTABLE_NAME "${MAIN_PROJECT_NAME}_test")

# needs to be before `project()` to take effect
option(CMAKE_EXPORT_COMPILE_COMMANDS "Export compilation database" ON)

project(${MAIN_PROJECT_NAME})
# set(CMAKE_PROJECT_VERSION_MAJOR 0)
# set(CMAKE_PROJECT_VERSION_MINOR 0)
# set(CMAKE_PROJECT_VERSION_PATCH 1)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

include(cmake/Options.cmake)
include(cmake/CompilerFlags.cmake)
include(cmake/CopyHelper.cmake)

include(CTest)
include(cmake/RegisterTests.cmake)

if(MSVC)
        add_compile_definitions(_DISABLE_ASAN_ANNOTATIONS _DISABLE_STRING_ANNOTATION
                _DISABLE_VECTOR_ANNOTATION _DISABLE_OPTIONAL_ANNOTATION)
endif()
include(FetchContent)

set(FETCHCONTENT_QUIET OFF CACHE INTERNAL "Override verbose output" FORCE)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON CACHE INTERNAL "Override update strategy" FORCE)

# NOTE: Also update env vars used for caching in
#     - .github/actions/configure-cmake/action.yml
#     - .github/workflows/cmake.yml
FetchContent_Declare(
        nlohmann_json
        SYSTEM         # keeps ext libs out of static code analysis
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG        v3.11.3
        GIT_SHALLOW    1
        GIT_PROGRESS   ON
)
FetchContent_Declare(
        spdlog
        SYSTEM
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG        v1.14.1
        GIT_SHALLOW    1
        GIT_PROGRESS   ON
)

set(SPDLOG_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(nlohmann_json spdlog)

if(APPLE)
        target_compile_definitions(spdlog PUBLIC FMT_CONSTEVAL= FMT_USE_CONSTEVAL=0)
endif()
set(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(nlohmann_json spdlog)


if(APPLE)
    target_compile_definitions(spdlog PUBLIC FMT_CONSTEVAL= FMT_USE_CONSTEVAL=0)
endif()

###############################################################################

# External dependencies with find_package

# find_package(Threads REQUIRED)

###############################################################################

# Configure sources

# always STATIC (simpler); TBD if we ever want dynamic for this; BUILD_SHARED_LIBS is for ext deps
add_library(${MAIN_LIBRARY_NAME} STATIC
        include/Client.hpp
        include/Comanda.hpp
        include/IstoricVanzari.hpp
        include/LinieComanda.hpp
        include/Cafenea.hpp
        include/CReteta.hpp
        include/Ingrediente.hpp
        include/Reteta.hpp
        include/Promotie.hpp
        include/RaportFinanciar.hpp
        include/Exceptii.hpp
        include/PromotieProcent.hpp
        include/PromotieNPlusUnu.hpp
        include/PromotiePragCantitate.hpp
        include/IncarcatorDate.hpp
        include/PromotieReducereFixa.hpp
        include/LinieComanda.hpp
        include/Livrator.hpp
        include/LivratorFix.hpp
        include/LivratorProcent.hpp
        include/LivratorPrag.hpp
        include/LivratorDistanta.hpp
        include/Parametri.hpp
        include/Fabrica.hpp
        include/Fabrici.hpp
        include/ObservatorStoc.hpp
        include/AlertaLog.hpp
        include/ListaAprovizionare.hpp

)

# NOTE: update EXECUTABLE_NAME in .github/workflows/cmake.yml when changing name here
add_executable(${MAIN_EXECUTABLE_NAME}
        app/main.cpp
)
target_sources(${MAIN_LIBRARY_NAME}
        PRIVATE
        src/Ingrediente.cpp
        src/CReteta.cpp
        src/Reteta.cpp
        src/Cafenea.cpp
        src/Client.cpp
        src/Comanda.cpp
        src/IstoricVanzari.cpp
        src/LinieComanda.cpp
        src/Promotie.cpp
        src/RaportFinanciar.cpp
        src/Exceptii.cpp
        src/PromotieProcent.cpp
        src/PromotieNPlusUnu.cpp
        src/PromotiePragCantitate.cpp
        src/IncarcatorDate.cpp
        src/PromotieReducereFixa.cpp
        src/Livrare.cpp
        src/Livrator.cpp
        src/LivratorFix.cpp
        src/LivratorProcent.cpp
        src/LivratorPrag.cpp
        src/LivratorDistanta.cpp
        src/Fabrici.cpp
        src/AlertaLog.cpp
        src/ListaAprovizionare.cpp

)

# NOTE: Add all defined targets (e.g. executables, libraries, etc. )
# NOTE: RUN_SANITIZERS is optional, if it's not present it will default to true
set_compiler_flags(RUN_SANITIZERS ${USE_ASAN} TARGET_NAMES ${MAIN_EXECUTABLE_NAME} ${MAIN_LIBRARY_NAME})

###############################################################################

# Configure includes

# app/ needs no include dir of its own: it inherits include/ by linking the library
target_include_directories(${MAIN_LIBRARY_NAME} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_include_directories(${MAIN_LIBRARY_NAME} PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
)

# use SYSTEM so cppcheck and clang-tidy do not report warnings from these directories
# vendored external deps should be private by default
# a public dep is an interface commitment, shared by app/ and tests/
target_include_directories(${MAIN_LIBRARY_NAME} SYSTEM PUBLIC
        ${EXT_PUBLIC_DIR}
)
target_include_directories(${MAIN_LIBRARY_NAME} SYSTEM PRIVATE
        ${EXT_PRIVATE_DIR}
)

# target_include_directories(${MAIN_EXECUTABLE_NAME} SYSTEM PRIVATE ${<SomeLib>_SOURCE_DIR}/include)

###############################################################################

# Link libraries

target_link_libraries(${MAIN_EXECUTABLE_NAME} PRIVATE ${MAIN_LIBRARY_NAME})

# external libs are used only in src/*.cpp, so they are not part of the public interface
target_link_libraries(${MAIN_LIBRARY_NAME} PRIVATE nlohmann_json::nlohmann_json spdlog::spdlog)

# target_link_directories(${MAIN_EXECUTABLE_NAME} PRIVATE ${<SomeLib>_BINARY_DIR}/lib)
# target_link_libraries(${MAIN_EXECUTABLE_NAME} <SomeLib>)

###############################################################################

# copy binaries to "bin" folder; these are uploaded as artifacts on each release
# DESTINATION_DIR is set as "bin" in cmake/Options.cmake
install(TARGETS ${MAIN_EXECUTABLE_NAME} DESTINATION ${DESTINATION_DIR})
install(TARGETS ${MAIN_LIBRARY_NAME} ARCHIVE DESTINATION lib)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
        DESTINATION include
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
)
if(APPLE)
    install(FILES ${CMAKE_SOURCE_DIR}/launcher.command DESTINATION ${DESTINATION_DIR})
endif()
copy_files(FILES tastatura.txt DIRECTORY assets COPY_TO_DESTINATION TARGET_NAME ${MAIN_EXECUTABLE_NAME})
# copy_files(FILES tastatura.txt config.json DIRECTORY images sounds COPY_TO_DESTINATION TARGET_NAME ${MAIN_EXECUTABLE_NAME})
# copy_files(DIRECTORY images sounds COPY_TO_DESTINATION TARGET_NAME ${MAIN_EXECUTABLE_NAME})

###############################################################################

# Tests; BUILD_TESTING is declared in cmake/Options.cmake, include(CTest) enables it. No framework on main

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()