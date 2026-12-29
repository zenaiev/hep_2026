# Image for CI: a clean Fedora with everything zpeak needs.
FROM fedora:45
RUN dnf install -y --setopt=install_weak_deps=False \
      git cmake make gcc-c++ gcc-gfortran clang clang-tools-extra \
      valgrind doxygen libasan libubsan libomp-devel \
      root root-physics root-genvector root-graf-gpad \
    && dnf clean all
