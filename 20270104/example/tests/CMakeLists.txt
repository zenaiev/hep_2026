# Fortran only, no ROOT: fast, and clean under Valgrind.
add_executable(test_kinematics test_kinematics.cpp)
target_compile_features(test_kinematics PRIVATE cxx_std_17)
target_link_libraries(test_kinematics PRIVATE zpeak_kinematics)
add_test(NAME kinematics COMMAND test_kinematics)

# Generator, comparison with ROOT, and the fit.
add_executable(test_peak test_peak.cpp)
target_link_libraries(test_peak PRIVATE zpeak_core)
add_test(NAME peak COMMAND test_peak)

# The program itself.
add_test(NAME program COMMAND zpeak 20000)
set_tests_properties(program PROPERTIES PASS_REGULAR_EXPRESSION "Z mass: 9[01]\\.")
add_test(NAME program_bad_argument COMMAND zpeak -5)
set_tests_properties(program_bad_argument PROPERTIES WILL_FAIL ON)
