cmake_minimum_required(VERSION 3.28)

project(ConsoleCalculatorClient VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
include(FetchContent)

# =========================
# Dependencies
# =========================

find_package(Boost REQUIRED)

set(CALCULATOR_PROTOCOL_GIT_REPOSITORY
  "https://github.com/otus-25-masik-52/ConsoleCalculatorProtocol.git"
  CACHE STRING "Git repository URL for ConsoleCalculatorProtocol")

set(CALCULATOR_PROTOCOL_GIT_TAG
  "master"
  CACHE STRING "Git tag, branch, or commit hash for ConsoleCalculatorProtocol")

FetchContent_Declare(
  ConsoleCalculatorProtocol
  GIT_REPOSITORY ${CALCULATOR_PROTOCOL_GIT_REPOSITORY}
  GIT_TAG ${CALCULATOR_PROTOCOL_GIT_TAG}
  GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(ConsoleCalculatorProtocol)

# =========================
# Library
# =========================

add_library(calculator_client_lib
  src/app/client-application.cpp
  src/cli/command-line-options.cpp
  src/cli/command-line-parser.cpp
  src/errors/client-error.cpp
  src/tcp/tcp-json-client.cpp
)

target_include_directories(calculator_client_lib
  PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(calculator_client_lib
  PUBLIC
  calculator_protocol
  Boost::headers
)

target_compile_features(calculator_client_lib
  PUBLIC
  cxx_std_20
)

# =========================
# Executable
# =========================

add_executable(calculator_client
  src/main.cpp
)

target_link_libraries(calculator_client
  PRIVATE
  calculator_client_lib
)

# =========================
# Tests
# =========================

if (BUILD_TESTING)
  if (NOT TARGET GTest::gtest_main)
    FetchContent_Declare(
      Googletest
      URL https://github.com/google/googletest/archive/refs/heads/main.zip
    )

    if (MSVC)
      set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    endif ()

    FetchContent_MakeAvailable(Googletest)
  endif ()

  add_executable(calculator_client_tests
    tests/command-line-parser-tests.cpp
  )

  target_link_libraries(calculator_client_tests
    PRIVATE
    calculator_client_lib
    GTest::gtest_main
  )

  include(GoogleTest)
  gtest_discover_tests(calculator_client_tests)
endif ()

# =========================
# Install
# =========================

include(GNUInstallDirs)

install(
  TARGETS calculator_client
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)