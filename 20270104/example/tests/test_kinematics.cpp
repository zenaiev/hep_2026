// Known solutions for the Fortran function.
#include "check.h"
#include "zpeak/Kinematics.h"

int main() {
  Checker check;

  // Back-to-back massless particles: m = 2 E.
  const double a[4] = {45.0, 0.0, 0.0, 45.0};
  const double b[4] = {45.0, 0.0, 0.0, -45.0};
  check.near("back-to-back", zpeak_invariant_mass(a, b), 90.0, 1e-12);

  // Collinear massless particles: m = 0.
  check.near("collinear", zpeak_invariant_mass(a, a), 0.0, 1e-12);

  // Perpendicular massless particles: m = sqrt(2 E1 E2).
  const double c[4] = {10.0, 10.0, 0.0, 0.0};
  const double d[4] = {20.0, 0.0, 20.0, 0.0};
  check.near("perpendicular", zpeak_invariant_mass(c, d), 20.0, 1e-12);

  // The order of the particles does not matter.
  check.near("symmetry", zpeak_invariant_mass(c, a), zpeak_invariant_mass(a, c), 1e-12);

  return check.result();
}
