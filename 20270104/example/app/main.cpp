#include "zpeak/Generator.h"
#include "zpeak/PeakFit.h"

#include <TCanvas.h>
#include <TF1.h>
#include <TFile.h>
#include <TH1D.h>
#include <TROOT.h>

#include <exception>
#include <iostream>
#include <string>

namespace {

int run(int events) {
  constexpr unsigned int seed = 12345;
  constexpr double resolution = 0.02;

  gROOT->SetBatch(true);  // no windows: works on clusters and in CI
  TH1D histogram("mass", "Z #rightarrow #mu#mu;m_{#mu#mu} [GeV];Events", 120, 60.0, 120.0);
  histogram.SetDirectory(nullptr);

  zpeak::Generator generator(seed, resolution);
  zpeak::fillMass(histogram, generator, events);
  const zpeak::PeakFit fit = zpeak::fitPeak(histogram);
  if (!fit.ok) {
    std::cerr << "zpeak: the fit failed\n";
    return 1;
  }
  std::cout << "Z mass: " << fit.mass << " +- " << fit.massError << " GeV, resolution " << fit.sigma
            << " GeV\n";

  TCanvas canvas("canvas", "Z peak", 800, 600);
  if (TF1* curve = histogram.GetFunction("voigt")) {
    curve->ResetBit(TF1::kNotDraw);  // the fit itself draws nothing
  }
  histogram.Draw("E");
  canvas.SaveAs("zpeak.pdf");

  TFile file("zpeak.root", "RECREATE");
  if (file.IsZombie() || file.WriteTObject(&histogram) == 0) {
    std::cerr << "zpeak: cannot write zpeak.root\n";
    return 1;
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  try {
    const int events = argc > 1 ? std::stoi(argv[1]) : 100000;
    if (argc > 2 || events <= 0) {
      std::cerr << "Usage: zpeak [number of events > 0]\n";
      return 2;
    }
    return run(events);
  } catch (const std::exception& error) {
    std::cerr << "zpeak: " << error.what() << '\n';
    return 1;
  }
}
