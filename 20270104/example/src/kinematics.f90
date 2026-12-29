!> Kinematics in modern Fortran, callable from C and C++.
module zpeak_kinematics
  use, intrinsic :: iso_c_binding, only: c_double
  implicit none
  private
  public :: invariant_mass

contains

  !> Invariant mass of two particles with four-momenta p = (E, px, py, pz).
  pure function invariant_mass(p1, p2) result(mass) &
      bind(C, name="zpeak_invariant_mass")
    real(c_double), intent(in) :: p1(4), p2(4)
    real(c_double) :: mass
    real(c_double) :: p(4)

    p = p1 + p2
    mass = sqrt(max(0.0_c_double, p(1)**2 - sum(p(2:4)**2)))
  end function invariant_mass

end module zpeak_kinematics
