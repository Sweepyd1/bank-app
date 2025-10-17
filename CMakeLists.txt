cmake_minimum_required(VERSION 3.14)
project(BankApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

set(SOURCES
    main.cpp
    database.cpp
    bank_service.cpp
)

add_executable(bank ${SOURCES})

target_include_directories(bank PRIVATE .)

target_link_libraries(bank ${PQXX_LIBRARIES})