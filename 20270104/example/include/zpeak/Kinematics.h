#ifndef ZPEAK_KINEMATICS_H
#define ZPEAK_KINEMATICS_H

/// @file
/// C++ declaration of the function implemented in src/kinematics.f90.

extern "C" {

/// Invariant mass of two particles.
/// @param p1 four-momentum (E, px, py, pz) of the first particle, GeV
/// @param p2 four-momentum (E, px, py, pz) of the second particle, GeV
/// @return invariant mass in GeV; 0 if rounding makes the squared mass negative
double zpeak_invariant_mass(const double* p1, const double* p2);
}

#endif
