cmake_minimum_required(VERSION 3.20)

project(OptionsMarketDataFeedHandler VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" ON)

add_library(mdfh_core
    src/OptionQuote.cpp
    src/FeedHandler.cpp
    src/ConsolePublisher.cpp
)

target_include_directories(mdfh_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(mdfh_app
    src/main.cpp
)

target_link_libraries(mdfh_app
    PRIVATE
        mdfh_core
)

if(BUILD_TESTING)
    enable_testing()

    add_executable(mdfh_tests
        tests/FeedHandlerTests.cpp
    )

    target_link_libraries(mdfh_tests
        PRIVATE
            mdfh_core
    )

    add_test(NAME FeedHandlerTests COMMAND mdfh_tests)
endif()
