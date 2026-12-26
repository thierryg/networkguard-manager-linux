# GoogleTest and GoogleMock: installed package, distribution sources, then download.
find_package(GTest QUIET)
if(NOT TARGET GTest::gmock)
  if(EXISTS /usr/src/googletest/CMakeLists.txt)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    add_subdirectory(/usr/src/googletest ${CMAKE_BINARY_DIR}/googletest EXCLUDE_FROM_ALL)
  else()
    include(FetchContent)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
      URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz)
    FetchContent_MakeAvailable(googletest)
  endif()
  set(NETGUARD_GMOCK gmock)
else()
  set(NETGUARD_GMOCK GTest::gmock)
endif()

find_package(Qt6 REQUIRED COMPONENTS Test)

# Each suite is one CTest test, cut in parts that run at the same time. Starting a
# program for each test would be much slower than the tests themselves.
function(netguard_add_test name)
  cmake_parse_arguments(ARG "" "SHARDS" "SOURCES;LIBRARIES" ${ARGN})
  if(NOT ARG_SHARDS)
    set(ARG_SHARDS 1)
  endif()
  add_executable(${name} ${ARG_SOURCES})
  target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_compile_definitions(${name} PRIVATE NETGUARD_SOURCE_DATA="${PROJECT_SOURCE_DIR}/data")
  target_link_libraries(${name} PRIVATE ${ARG_LIBRARIES} Qt6::Test ${NETGUARD_GMOCK})
  math(EXPR last "${ARG_SHARDS} - 1")
  foreach(shard RANGE ${last})
    add_test(NAME ${name}.${shard} COMMAND ${name} --gtest_brief=1)
    set_tests_properties(${name}.${shard} PROPERTIES TIMEOUT 60
      ENVIRONMENT "QT_QPA_PLATFORM=offscreen;${NETGUARD_TEST_TMP};GTEST_TOTAL_SHARDS=${ARG_SHARDS};GTEST_SHARD_INDEX=${shard}")
  endforeach()
endfunction()

# The temporary files stay in memory: the audit trail is written synchronously, so
# the same tests are twenty times slower on a disk.
if(IS_DIRECTORY /dev/shm)
  set(NETGUARD_TEST_TMP "TMPDIR=/dev/shm")
endif()

netguard_add_test(test_sensor SHARDS 2 SOURCES unit/test_sensor.cpp unit/main.cpp LIBRARIES netguard_sensor)
netguard_add_test(test_firewall SOURCES unit/test_firewall.cpp unit/main.cpp LIBRARIES netguard_core)
netguard_add_test(test_service SHARDS 4 SOURCES unit/test_service.cpp unit/main.cpp LIBRARIES netguard_core)
netguard_add_test(test_system SHARDS 2 SOURCES unit/test_system.cpp unit/main.cpp LIBRARIES netguard_daemon)
if(NETGUARD_BUILD_GUI)
netguard_add_test(test_gui SHARDS 4 SOURCES gui/test_gui.cpp gui/main.cpp LIBRARIES netguard_gui netguard_sensor)

# Images of the documentation: "make screenshots".
add_executable(screenshots EXCLUDE_FROM_ALL gui/screenshots.cpp)
target_include_directories(screenshots PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(screenshots PRIVATE NETGUARD_SOURCE_DATA="${PROJECT_SOURCE_DIR}/data")
target_link_libraries(screenshots PRIVATE netguard_gui netguard_sensor Qt6::Test ${NETGUARD_GMOCK})
endif()

add_test(NAME scripts COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/test_scripts.sh ${PROJECT_SOURCE_DIR})
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
  add_test(NAME vulnerabilities COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/scripts/test_vulnerabilities.py)
  add_test(NAME translations COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIR}/tools/translations.py check)
  add_test(NAME detections COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIR}/tools/detections.py --check)
endif()
