#ifndef ZPEAK_GENERATOR_H
#define ZPEAK_GENERATOR_H

#include <TRandom3.h>

#include <array>

namespace zpeak {

/// Four-momentum (E, px, py, pz) in GeV: the layout the Fortran code expects.
using FourMomentum = std::array<double, 4>;

/// Two muons from one Z decay.
struct MuonPair {
  FourMomentum minus;
  FourMomentum plus;
};

constexpr double kZMass = 91.1876;  ///< Z boson mass, GeV
constexpr double kZWidth = 2.4952;  ///< Z boson width, GeV

/// Toy generator: Z -> mu mu with a simple detector resolution.
class Generator {
public:
  /// @param seed random seed; must not be 0, so that results are reproducible
  /// @param resolution relative momentum resolution, for example 0.02
  Generator(unsigned int seed, double resolution);

  /// Generate one event.
  MuonPair next();

private:
  TRandom3 random_;
  double resolution_;
};

}  // namespace zpeak

#endif
