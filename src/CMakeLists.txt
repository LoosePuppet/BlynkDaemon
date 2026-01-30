cmake_minimum_required( VERSION 3.8.0 )
project(BlynkDaemon)

set(DAEMON_NAME "blynkd")
#set(SDK_DIR "${CMAKE_CURRENT_LIST_DIR}/../Tuya/tuya-iot-core-sdk/")
set(INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/include")
set(SRC_DIR "${CMAKE_CURRENT_LIST_DIR}/src")

#add_compile_options(-g)

file(GLOB SRC
    "${SRC_DIR}/*.c"
)

add_executable(
    ${DAEMON_NAME}
        ${SRC}
)

#include_directories("${SDK_DIR}/interface")
#include_directories("${SDK_DIR}/include")
#include_directories("${SDK_DIR}/utils")

#link_directories("${SKD_DIR}/build/lib")

target_link_libraries(
    ${DAEMON_NAME}
    PUBLIC
        mosquitto
        argp
)

target_include_directories(
    ${DAEMON_NAME}
    PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}
)

include(GNUInstallDirs)

install(TARGETS ${DEAMON_NAME} DESTINATION ${CMAKE_INSTALL_FULL_BINDIR})
