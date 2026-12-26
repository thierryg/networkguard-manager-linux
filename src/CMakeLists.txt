# The kernel filter is optional: it needs clang to be compiled and libbpf to be loaded.
set(NETGUARD_BPF_LIBRARY "")
if(NETGUARD_EBPF)
  find_program(NETGUARD_CLANG NAMES clang clang-20 clang-19 clang-18 clang-17 clang-16 clang-15 clang-14
    PATHS /usr/lib/llvm/20/bin /usr/lib/llvm/19/bin /usr/lib/llvm/18/bin)
  pkg_check_modules(BPF IMPORTED_TARGET libbpf>=0.5)
  if(NETGUARD_CLANG AND BPF_FOUND)
    # Debian keeps <asm/types.h> in the directory of the architecture.
    execute_process(COMMAND ${CMAKE_CXX_COMPILER} -print-multiarch OUTPUT_VARIABLE multiarch
      OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    set(NETGUARD_BPF_OBJECT ${CMAKE_CURRENT_BINARY_DIR}/networkguard.bpf.o)
    set(bpf_includes "")
    foreach(directory ${BPF_INCLUDE_DIRS} /usr/include/${multiarch})
      list(APPEND bpf_includes -I${directory})
    endforeach()
    add_custom_command(OUTPUT ${NETGUARD_BPF_OBJECT}
      COMMAND ${NETGUARD_CLANG} -target bpf -mcpu=v3 -O2 -g -Wall -Werror ${bpf_includes}
        -c ${CMAKE_CURRENT_SOURCE_DIR}/bpf/networkguard.bpf.c -o ${NETGUARD_BPF_OBJECT}
      DEPENDS bpf/networkguard.bpf.c bpf/shared.h VERBATIM)
    add_custom_target(netguard_bpf ALL DEPENDS ${NETGUARD_BPF_OBJECT})
    install(FILES ${NETGUARD_BPF_OBJECT} DESTINATION ${CMAKE_INSTALL_DATADIR}/networkguard-manager)
    set(NETGUARD_BPF_LIBRARY PkgConfig::BPF)
    message(STATUS "eBPF engine: enabled (${NETGUARD_CLANG})")
  else()
    message(STATUS "eBPF engine: disabled, clang or libbpf is missing")
  endif()
endif()

# Domain: model, rules, engines, persistence and access to the system.
file(GLOB NETGUARD_CORE_SOURCES CONFIGURE_DEPENDS core/*.cpp core/*.h)
add_library(netguard_core STATIC ${NETGUARD_CORE_SOURCES})
target_include_directories(netguard_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(netguard_core PUBLIC Qt6::Core Qt6::Network netguard_options ${NETGUARD_BPF_LIBRARY}
  PRIVATE ${NETGUARD_SQLITE})
if(NETGUARD_BPF_LIBRARY)
  target_compile_definitions(netguard_core PUBLIC NETGUARD_HAS_EBPF)
endif()
target_precompile_headers(netguard_core PRIVATE <QtCore> <expected> <memory>)

# Decoding of the packets and detection. Only the isolated sensor uses it.
file(GLOB NETGUARD_SENSOR_SOURCES CONFIGURE_DEPENDS sensor/*.cpp sensor/*.h)
add_library(netguard_sensor STATIC ${NETGUARD_SENSOR_SOURCES})
target_link_libraries(netguard_sensor PUBLIC netguard_core)
add_executable(networkguard-sensor sensord/main.cpp)
target_link_libraries(networkguard-sensor PRIVATE netguard_sensor)

# Client side of the D-Bus interface, and the names that both sides share.
file(GLOB NETGUARD_CLIENT_SOURCES CONFIGURE_DEPENDS client/*.cpp client/*.h)
add_library(netguard_client STATIC ${NETGUARD_CLIENT_SOURCES})
target_link_libraries(netguard_client PUBLIC netguard_core Qt6::DBus)

add_library(netguard_daemon STATIC daemon/BusService.cpp daemon/BusService.h
  daemon/PolkitAuthorizer.cpp daemon/PolkitAuthorizer.h)
target_link_libraries(netguard_daemon PUBLIC netguard_client)
add_executable(networkguard-managerd daemon/main.cpp)
target_link_libraries(networkguard-managerd PRIVATE netguard_daemon)
target_compile_definitions(networkguard-managerd PRIVATE
  NETGUARD_DATA_PATH="${CMAKE_INSTALL_FULL_DATADIR}/networkguard-manager"
  NETGUARD_SENSOR_PATH="${CMAKE_INSTALL_FULL_LIBEXECDIR}/networkguard-sensor"
  NETGUARD_CLIENT_PATH="${CMAKE_INSTALL_FULL_BINDIR}/networkguard-manager-cli")

add_executable(networkguard-manager-cli cli/main.cpp)
target_link_libraries(networkguard-manager-cli PRIVATE netguard_client)

# Graphical interface. The translations and the icons are compiled into it.
if(NETGUARD_BUILD_GUI)
  file(GLOB NETGUARD_TRANSLATIONS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/translations/*.ts)
  set(NETGUARD_QM_ENTRIES "")
  foreach(translation ${NETGUARD_TRANSLATIONS})
    get_filename_component(name ${translation} NAME_WE)
    string(APPEND NETGUARD_QM_ENTRIES
      "    <file alias=\"${name}.qm\">${CMAKE_CURRENT_BINARY_DIR}/${name}.qm</file>\n")
  endforeach()
  file(CONFIGURE OUTPUT translations.qrc CONTENT
    "<RCC>\n  <qresource prefix=\"/i18n\">\n@NETGUARD_QM_ENTRIES@  </qresource>\n</RCC>\n" @ONLY)
  if(NETGUARD_TRANSLATIONS)
    qt_add_translation(NETGUARD_QM_FILES ${NETGUARD_TRANSLATIONS} OPTIONS -silent)
  endif()

  file(GLOB_RECURSE NETGUARD_GUI_SOURCES CONFIGURE_DEPENDS gui/*.cpp gui/*.h)
  add_library(netguard_gui STATIC ${NETGUARD_GUI_SOURCES} ${NETGUARD_QM_FILES}
    ${CMAKE_CURRENT_BINARY_DIR}/translations.qrc ${CMAKE_SOURCE_DIR}/data/resources.qrc)
  target_link_libraries(netguard_gui PUBLIC netguard_client Qt6::Widgets Qt6::Svg)
  target_precompile_headers(netguard_gui PRIVATE <QtCore> <QtWidgets> <expected> <memory>)
  add_executable(networkguard-manager app/main.cpp)
  target_link_libraries(networkguard-manager PRIVATE netguard_gui)
  install(TARGETS networkguard-manager DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

install(TARGETS networkguard-managerd DESTINATION ${CMAKE_INSTALL_SBINDIR})
install(TARGETS networkguard-manager-cli DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS networkguard-sensor DESTINATION ${CMAKE_INSTALL_LIBEXECDIR})
