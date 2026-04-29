cmake_minimum_required(VERSION 3.20)
project(AirplaneTicketingSystemCpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ats_core
    src/AuthService.cpp
    src/BookingService.cpp
    src/ConsoleUI.cpp
    src/FlightService.cpp
    src/JsonStore.cpp
    src/Logger.cpp
    src/PasswordHasher.cpp
    src/Payment.cpp
    src/PricingCalculator.cpp
    src/Types.cpp
)

target_include_directories(ats_core PUBLIC include)
target_compile_options(ats_core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -pedantic>
)

add_executable(airplane_ticketing_system src/main.cpp)
target_link_libraries(airplane_ticketing_system PRIVATE ats_core)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(ats_tests
        tests/AuthTests.cpp
        tests/BookingTests.cpp
        tests/FlightSearchTests.cpp
        tests/PricingTests.cpp
    )
    target_link_libraries(ats_tests PRIVATE ats_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(ats_tests)
endif()
