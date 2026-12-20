cmake_minimum_required(VERSION 3.20)
project(grp_monitor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(GRP_BUILD_TESTS "Собирать модульные тесты GoogleTest" ON)

# ---------- Основная библиотека ----------
add_library(grp-core STATIC
    src/ConfigLoader.cpp
    src/FilterSensor.cpp
    src/Logger.cpp
    src/Monitor.cpp
    src/RandomSensor.cpp
    src/RegulatorSensor.cpp
    src/SafetyValveSensor.cpp
    src/SensorFactory.cpp
    src/Statistics.cpp
    src/ThresholdChecker.cpp
    src/ThresholdStrategy.cpp
)
target_include_directories(grp-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(grp-core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---------- Консольное приложение ----------
add_executable(grp-monitor src/main.cpp)
target_link_libraries(grp-monitor PRIVATE grp-core)

# ---------- Модульные тесты GoogleTest ----------
if(GRP_BUILD_TESTS)
    enable_testing()

    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    add_subdirectory(third_party/googletest EXCLUDE_FROM_ALL)

    find_package(Threads REQUIRED)

    add_executable(grp-tests
        tests/test_threshold.cpp
        tests/test_statistics.cpp
        tests/test_config.cpp
        tests/test_monitor.cpp
        tests/test_sensors.cpp
        tests/test_logger.cpp
    )
    target_link_libraries(grp-tests PRIVATE
        grp-core
        GTest::gtest_main
        Threads::Threads
    )

    add_test(NAME grp-tests COMMAND grp-tests)
endif()
