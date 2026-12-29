#ifndef ZPEAK_PEAKFIT_H
#define ZPEAK_PEAKFIT_H

#include "zpeak/Generator.h"

#include <TH1D.h>

namespace zpeak {

/// Result of the fit of the mass peak.
struct PeakFit {
  bool ok = false;         ///< true if the fit converged
  double mass = 0.0;       ///< peak position, GeV
  double massError = 0.0;  ///< statistical uncertainty of the position, GeV
  double sigma = 0.0;      ///< detector resolution, GeV
};

/// Generate events and fill the invariant mass, computed in Fortran.
void fillMass(TH1D& histogram, Generator& generator, int events);

/// Fit a Breit-Wigner of known width convoluted with a Gaussian (Voigt).
PeakFit fitPeak(TH1D& histogram);

}  // namespace zpeak

#endif
