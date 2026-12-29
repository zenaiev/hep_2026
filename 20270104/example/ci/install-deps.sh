#!/bin/sh
# Install everything needed to build and check zpeak.
# Used by both GitHub and GitLab CI: Fedora, AlmaLinux (root user) and macOS.
set -eu

if [ "$(uname)" = Darwin ]; then
  brew install root gcc cmake
  exit 0
fi

if ! grep -q '^ID=fedora' /etc/os-release; then
  # AlmaLinux: ROOT is in EPEL, some of its dependencies are in CRB.
  dnf install -y epel-release dnf-plugins-core
  dnf config-manager --set-enabled crb
fi

dnf install -y --setopt=install_weak_deps=False \
  git cmake make gcc-c++ gcc-gfortran clang clang-tools-extra valgrind doxygen \
  libasan libubsan libomp-devel \
  root root-physics root-genvector root-graf-gpad
