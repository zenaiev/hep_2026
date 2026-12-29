#ifndef ZPEAK_TESTS_CHECK_H
#define ZPEAK_TESTS_CHECK_H

#include <cmath>
#include <iostream>

/// Compare two numbers, print a message if they differ, count the failures.
class Checker {
public:
  void near(const char* what, double value, double expected, double tolerance) {
    if (!(std::abs(value - expected) <= tolerance)) {
      std::cerr << "FAILED " << what << ": " << value << ", expected " << expected << " +- "
                << tolerance << '\n';
      ++failures_;
    }
  }
  /// Exit code for main().
  int result() const { return failures_ == 0 ? 0 : 1; }

private:
  int failures_ = 0;
};

#endif
