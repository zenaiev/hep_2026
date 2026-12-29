// Comparison of Fortran with ROOT, and a check of the full chain.
#include "check.h"
#include "zpeak/Generator.h"
#include "zpeak/Kinematics.h"
#include "zpeak/PeakFit.h"

#include <TH1D.h>
#include <TLorentzVector.h>

namespace {

TLorentzVector toRoot(const zpeak::FourMomentum& p) {
  return {p[1], p[2], p[3], p[0]};
}

}  // namespace

int main() {
  Checker check;

  // Two independent implementations must agree.
  zpeak::Generator generator(1, 0.02);
  for (int i = 0; i < 1000; ++i) {
    const zpeak::MuonPair pair = generator.next();
    const double fortran = zpeak_invariant_mass(pair.minus.data(), pair.plus.data());
    const double root = (toRoot(pair.minus) + toRoot(pair.plus)).M();
    check.near("Fortran and ROOT", fortran, root, 1e-6);
  }

  // The fit must return the mass and the resolution we put in:
  // sigma(m) / m = 0.02 / sqrt(2).
  TH1D histogram("mass", "", 120, 60.0, 120.0);
  histogram.SetDirectory(nullptr);
  zpeak::fillMass(histogram, generator, 50000);
  const zpeak::PeakFit fit = zpeak::fitPeak(histogram);
  check.near("fit converged", fit.ok ? 1.0 : 0.0, 1.0, 0.0);
  check.near("fitted mass", fit.mass, zpeak::kZMass, 0.1);
  check.near("fitted resolution", fit.sigma, 1.29, 0.1);

  return check.result();
}
