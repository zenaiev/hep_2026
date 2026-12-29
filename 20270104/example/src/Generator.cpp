#include "zpeak/Generator.h"

#include <TLorentzVector.h>
#include <TVector3.h>

#include <cmath>
#include <stdexcept>

namespace zpeak {

namespace {

constexpr double kMuonMass = 0.1056584;  // GeV
constexpr double kMinMass = 60.0;        // GeV
constexpr double kMaxMass = 120.0;       // GeV
constexpr double kMaxRapidity = 2.0;

FourMomentum smear(const TLorentzVector& muon, double factor) {
  const TVector3 p = factor * muon.Vect();
  return {std::sqrt(p.Mag2() + kMuonMass * kMuonMass), p.X(), p.Y(), p.Z()};
}

}  // namespace

Generator::Generator(unsigned int seed, double resolution)
    : random_(seed), resolution_(resolution) {
  if (seed == 0) {
    throw std::invalid_argument("seed must not be 0");
  }
  if (resolution < 0.0) {
    throw std::invalid_argument("resolution must not be negative");
  }
}

MuonPair Generator::next() {
  double mass = 0.0;
  do {
    mass = random_.BreitWigner(kZMass, kZWidth);
  } while (mass < kMinMass || mass > kMaxMass);

  // Back-to-back muons in the Z rest frame, isotropic direction.
  const double energy = 0.5 * mass;
  const double momentum = std::sqrt(energy * energy - kMuonMass * kMuonMass);
  TVector3 direction;
  random_.Sphere(direction[0], direction[1], direction[2], momentum);
  TLorentzVector minus(direction, energy);
  TLorentzVector plus(-direction, energy);

  // Boost along the beam axis.
  const double beta = std::tanh(random_.Uniform(-kMaxRapidity, kMaxRapidity));
  minus.Boost(0.0, 0.0, beta);
  plus.Boost(0.0, 0.0, beta);

  const double smearMinus = random_.Gaus(1.0, resolution_);
  const double smearPlus = random_.Gaus(1.0, resolution_);
  return {smear(minus, smearMinus), smear(plus, smearPlus)};
}

}  // namespace zpeak
