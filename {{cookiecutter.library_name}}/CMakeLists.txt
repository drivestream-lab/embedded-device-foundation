cmake_minimum_required(VERSION 3.20)
project({{ cookiecutter.library_name | replace('-', '_') }} C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror)

option(ENABLE_SANITIZERS "Build with ASan and UBSan" OFF)
if(ENABLE_SANITIZERS)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

set(OS_PORT "host" CACHE STRING "OS port directory under src/ports")
set(CLOUD_PROFILE "null" CACHE STRING "Cloud profile directory under src/profiles")

if(NOT OS_PORT STREQUAL "host")
  message(FATAL_ERROR "OS_PORT=${OS_PORT} is not implemented in the chassis; add a port and an ADR")
endif()
if(NOT CLOUD_PROFILE STREQUAL "null")
  message(FATAL_ERROR "CLOUD_PROFILE=${CLOUD_PROFILE} is not implemented in the chassis; add a profile and an ADR")
endif()

set(LIB_NAME {{ cookiecutter.library_name | replace('-', '_') }})

find_package(Threads REQUIRED)

add_library(${LIB_NAME} STATIC
  src/core/lifecycle.c
  src/core/diag.c
  src/core/queue.c
  src/core/runtime.c
  src/ports/${OS_PORT}/port_os_host.c
  src/ports/${OS_PORT}/port_storage_host.c
  src/ports/${OS_PORT}/port_bus_host.c
  src/ports/${OS_PORT}/port_msg_host.c
  src/ports/${OS_PORT}/port_platform_host.c
  src/ports/${OS_PORT}/port_codec_host.c
  src/profiles/${CLOUD_PROFILE}/profile_null.c
)
target_include_directories(${LIB_NAME} PUBLIC include)
target_include_directories(${LIB_NAME} PRIVATE src/core)
target_link_libraries(${LIB_NAME} PUBLIC Threads::Threads)

add_executable(${LIB_NAME}_host src/app/main.c)
target_link_libraries(${LIB_NAME}_host PRIVATE ${LIB_NAME})

# Every test target is built by `make check`, so a broken test fails there.
add_executable(test_lifecycle tests/unit/test_lifecycle.c)
target_include_directories(test_lifecycle PRIVATE tests/support src/ports/${OS_PORT})
target_link_libraries(test_lifecycle PRIVATE ${LIB_NAME})
