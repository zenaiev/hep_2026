#include "zpeak/PeakFit.h"

#include "zpeak/Kinematics.h"

#include <TF1.h>
#include <TFitResult.h>
#include <TMath.h>

#include <cmath>

namespace zpeak {

void fillMass(TH1D& histogram, Generator& generator, int events) {
  for (int i = 0; i < events; ++i) {
    const MuonPair pair = generator.next();
    histogram.Fill(zpeak_invariant_mass(pair.minus.data(), pair.plus.data()));
  }
}

PeakFit fitPeak(TH1D& histogram) {
  const auto voigt = [](const double* x, const double* par) {
    return par[0] * TMath::Voigt(x[0] - par[1], par[2], kZWidth);
  };
  TF1 function("voigt", voigt, 80.0, 102.0, 3);
  function.SetParNames("norm", "mass", "sigma");
  function.SetParameters(histogram.Integral("width"), kZMass, 1.0);
  function.SetParLimits(2, 0.01, 10.0);

  // R: use the function range, S: return the result, Q: quiet, L: likelihood,
  // 0: do not draw.
  const TFitResultPtr result = histogram.Fit(&function, "RSQL0");
  PeakFit fit;
  fit.ok = result.Get() != nullptr && result->IsValid();
  if (fit.ok) {
    fit.mass = result->Parameter(1);
    fit.massError = result->ParError(1);
    fit.sigma = std::abs(result->Parameter(2));
  }
  return fit;
}

}  // namespace zpeak
