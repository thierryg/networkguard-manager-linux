cmake_minimum_required(VERSION 3.22)

include(cmake/SelectCompiler.cmake)

project(networkguard-manager-linux
  VERSION 1.0.0
  DESCRIPTION "Filters, observes and hardens the network of a Linux computer"
  LANGUAGES CXX)

option(NETGUARD_BUILD_TESTS "Build the unit, GUI and script tests" ON)
option(NETGUARD_BUILD_GUI "Build the graphical interface" ON)
option(NETGUARD_EBPF "Build the eBPF engine when clang and libbpf are present" ON)
option(NETGUARD_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(NETGUARD_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(NETGUARD_COVERAGE "Instrument the code for gcov/lcov" OFF)
set(NETGUARD_INIT "systemd" CACHE STRING "Service manager integration: systemd, openrc or none")
set_property(CACHE NETGUARD_INIT PROPERTY STRINGS systemd openrc none)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(GNUInstallDirs)
include(CheckCXXSourceCompiles)

set(CMAKE_REQUIRED_FLAGS "${CMAKE_CXX23_STANDARD_COMPILE_OPTION}")
check_cxx_source_compiles("
  #include <expected>
  int main() { std::expected<int, int> v = 0; return *v; }" NETGUARD_HAS_EXPECTED)
unset(CMAKE_REQUIRED_FLAGS)
if(NOT NETGUARD_HAS_EXPECTED)
  message(FATAL_ERROR
    "The C++ compiler does not provide std::expected. Use GCC 12 or later "
    "(for example: cmake -DCMAKE_CXX_COMPILER=g++-12).")
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS Core DBus Network)
if(NETGUARD_BUILD_GUI)
  find_package(Qt6 6.2 REQUIRED COMPONENTS Gui Widgets Svg LinguistTools)
endif()
find_package(SQLite3 REQUIRED)
set(NETGUARD_SQLITE SQLite::SQLite3)
if(TARGET SQLite3::SQLite3) # Name used since CMake 4.3.
  set(NETGUARD_SQLITE SQLite3::SQLite3)
endif()
find_package(PkgConfig REQUIRED)

add_library(netguard_options INTERFACE)
target_compile_options(netguard_options INTERFACE
  -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor -Woverloaded-virtual
  $<$<BOOL:${NETGUARD_WARNINGS_AS_ERRORS}>:-Werror>
  $<$<BOOL:${NETGUARD_SANITIZERS}>:-fsanitize=address,undefined -fno-omit-frame-pointer>
  $<$<BOOL:${NETGUARD_COVERAGE}>:--coverage -O0>
  -fstack-protector-strong)
target_compile_definitions(netguard_options INTERFACE
  NETGUARD_VERSION="${PROJECT_VERSION}" QT_NO_CAST_TO_ASCII
  $<$<AND:$<CONFIG:Release>,$<NOT:$<BOOL:${NETGUARD_SANITIZERS}>>>:_FORTIFY_SOURCE=2>)
target_link_options(netguard_options INTERFACE
  -Wl,-z,relro,-z,now
  $<$<BOOL:${NETGUARD_SANITIZERS}>:-fsanitize=address,undefined>
  $<$<BOOL:${NETGUARD_COVERAGE}>:--coverage>)

add_subdirectory(src)

if(NETGUARD_BUILD_TESTS AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt)
  enable_testing()
  add_subdirectory(tests)
endif()


# Catalog of attacks and script used by the service.
install(FILES data/catalog/attacks.json DESTINATION ${CMAKE_INSTALL_DATADIR}/networkguard-manager)
install(PROGRAMS tools/update-vulnerabilities.py DESTINATION ${CMAKE_INSTALL_DATADIR}/networkguard-manager)
if(NETGUARD_BUILD_GUI)
  install(FILES data/networkguard-manager.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
  install(FILES data/icons/networkguard-manager.svg
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
endif()
install(FILES LICENSE README.md DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/networkguard-manager-linux OPTIONAL)

# System integration. D-Bus, polkit and the service managers only read
# fixed directories, so these paths do not depend on the prefix.
set(NETGUARD_DAEMON_PATH "${CMAKE_INSTALL_FULL_SBINDIR}/networkguard-managerd")
foreach(file io.github.thierryg.NetworkGuardManager1.service networkguard-managerd.service
    networkguard-managerd.openrc)
  configure_file(data/integration/${file}.in ${CMAKE_BINARY_DIR}/integration/${file} @ONLY)
endforeach()
install(FILES data/integration/io.github.thierryg.NetworkGuardManager1.conf
  DESTINATION /usr/share/dbus-1/system.d)
install(FILES data/integration/io.github.thierryg.networkguardmanager.policy
  DESTINATION /usr/share/polkit-1/actions)
if(NETGUARD_INIT STREQUAL "systemd")
  install(FILES ${CMAKE_BINARY_DIR}/integration/io.github.thierryg.NetworkGuardManager1.service
    DESTINATION /usr/share/dbus-1/system-services)
  install(FILES ${CMAKE_BINARY_DIR}/integration/networkguard-managerd.service
    DESTINATION /etc/systemd/system)
elseif(NETGUARD_INIT STREQUAL "openrc")
  install(PROGRAMS ${CMAKE_BINARY_DIR}/integration/networkguard-managerd.openrc
    DESTINATION /etc/init.d RENAME networkguard-managerd)
endif()
