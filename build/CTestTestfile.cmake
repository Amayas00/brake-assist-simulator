# CMake generated Testfile for 
# Source directory: C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator
# Build directory: C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(brake_controller_test "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/build/Debug/brake_controller_test.exe")
  set_tests_properties(brake_controller_test PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;35;add_test;C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(brake_controller_test "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/build/Release/brake_controller_test.exe")
  set_tests_properties(brake_controller_test PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;35;add_test;C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(brake_controller_test "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/build/MinSizeRel/brake_controller_test.exe")
  set_tests_properties(brake_controller_test PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;35;add_test;C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(brake_controller_test "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/build/RelWithDebInfo/brake_controller_test.exe")
  set_tests_properties(brake_controller_test PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;35;add_test;C:/Users/TRETEC/Downloads/brake-assist-simulator/brake-assist-simulator/CMakeLists.txt;0;")
else()
  add_test(brake_controller_test NOT_AVAILABLE)
endif()
