# SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
# SPDX-License-Identifier: EUPL-1.2
cmake_minimum_required(VERSION 3.16)
project(redGrid C CXX)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(REDGRID_GATEWAY "Build the gateway services" ON)
option(REDGRID_SERVER "Build the server programs" ON)
# Filled by build.sh; the services that need them are skipped when missing
set(RLLIB_DIR "${CMAKE_SOURCE_DIR}/deps/pvb/rllib/lib" CACHE PATH "Sources of rllib (pvbrowser)")
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/deps/open62541")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
include(CheckCCompilerFlag)

# --- gateway -----------------------------------------------------------------
if(REDGRID_GATEWAY)
  pkg_check_modules(MODBUS REQUIRED IMPORTED_TARGET libmodbus)
  pkg_check_modules(SQLITE REQUIRED IMPORTED_TARGET sqlite3)

  # The services rely on tentative definitions and implicit declarations:
  # recent compilers reject both by default
  add_library(gateway_flags INTERFACE)
  target_compile_options(gateway_flags INTERFACE -fcommon -w)
  check_c_compiler_flag(-fpermissive HAVE_C_FPERMISSIVE)
  if(HAVE_C_FPERMISSIVE)
    target_compile_options(gateway_flags INTERFACE -fpermissive)
  endif()

  add_library(iniparser STATIC third_party/iniparser/src/iniparser.c third_party/iniparser/src/dictionary.c)
  target_include_directories(iniparser PUBLIC third_party/iniparser/src)
  add_library(shmlib STATIC gateway/src/shmlib/shmlib.c)
  target_include_directories(shmlib PUBLIC gateway/src/shmlib)

  function(add_gateway_service name)
    file(GLOB sources "${CMAKE_SOURCE_DIR}/gateway/src/${name}/*.c")
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE gateway_flags iniparser shmlib ${ARGN} Threads::Threads m)
  endfunction()

  foreach(name aurora_srv distribution_srv i_meter iec62056_srv printer_srv realtime_srv
               remote_srv shm_srv virtual_srv vision_srv weigher_srv)
    add_gateway_service(${name})
  endforeach()
  target_compile_definitions(iec62056_srv PRIVATE RLUNIX)

  foreach(name mb_rtu_srv mb_tcp_srv)
    add_gateway_service(${name} PkgConfig::MODBUS)
  endforeach()
  foreach(name com_srv rule_service store_srv)
    add_gateway_service(${name} PkgConfig::SQLITE)
  endforeach()

  # The client API changed between minor versions
  find_package(open62541 1.2 QUIET)
  if(open62541_FOUND AND open62541_VERSION VERSION_LESS 1.3)
    add_gateway_service(opcua_srv open62541::open62541)
  else()
    message(WARNING "open62541 1.2 not found: opcua_srv is not built")
  endif()
endif()

# --- server ------------------------------------------------------------------
if(REDGRID_SERVER)
  pkg_search_module(MYSQL REQUIRED IMPORTED_TARGET libmariadb mysqlclient)

  add_library(server_flags INTERFACE)
  target_compile_options(server_flags INTERFACE -fpermissive -w)
  target_include_directories(server_flags INTERFACE third_party/rapidjson/include/rapidjson)

  function(add_server_program name dir)
    file(GLOB sources "${CMAKE_SOURCE_DIR}/server/${dir}/*.cpp")
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE server_flags PkgConfig::MYSQL ${ARGN} Threads::Threads)
  endfunction()

  # socket_server runs commands/<name> as cmd/<name>
  function(add_server_command name)
    add_server_program(cmd_${name} commands/${name} ${ARGN})
    set_target_properties(cmd_${name} PROPERTIES OUTPUT_NAME ${name}
      RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/cmd")
  endfunction()

  add_server_program(socket_server socket_server)
  add_server_program(node_controller node_controller)
  foreach(name action child deleteAction deletePort event parent port store)
    add_server_command(${name})
  endforeach()

  if(EXISTS "${RLLIB_DIR}/rldataacquisition.cpp")
    set(rl_sources)
    foreach(name rldataacquisition rldataacquisitionprovider rlthread rlmailbox rlsharedmemory
                 rlcutil rlwthread rltime rlstring)
      list(APPEND rl_sources "${RLLIB_DIR}/${name}.cpp")
    endforeach()
    add_library(rllib STATIC ${rl_sources})
    target_include_directories(rllib PUBLIC "${RLLIB_DIR}")
    target_compile_definitions(rllib PUBLIC RLUNIX)
    target_compile_options(rllib PRIVATE -fpermissive -w)
    target_link_libraries(rllib PUBLIC Threads::Threads)

    add_server_command(transmit rllib)
    add_server_program(store_service store_service rllib)
    add_server_program(sharedMemoryReader shared_memory_reader rllib)
  else()
    message(WARNING "rllib not found: transmit, store_service and sharedMemoryReader are not built")
  endif()
endif()
