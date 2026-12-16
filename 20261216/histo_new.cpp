// g++ histo.cpp `root-config --cflags --libs` -o histo

#include <TH1I.h>
#include <TH1D.h>
#include <TMath.h>

double calc_chi2(TH1* h1, TH1* h2) {
  if(h1->GetNbinsX() != h2->GetNbinsX()) {
    printf("Inconsistent number of bins\n");
    return -1.0;
  }
  for(int b = 0; b <= h1->GetNbinsX(); b++) {
    if (h1->GetBinLowEdge(b) != h2->GetBinLowEdge(b)) {
      printf("Inconsistent bin boundaries\n");
      return -1.0;
    }
  }
  double chi2 = 0.;
  for(int b = 0; b < h1->GetNbinsX(); b++) {
    double num = TMath::Power(h1->GetBinContent(b+1) - h2->GetBinContent(b+1), 2.);
    double den = TMath::Power(h1->GetBinError(b+1), 2.) + TMath::Power(h2->GetBinError(b+1), 2.);
    if (den != 0.) {
      chi2 += num / den;
    }
    //printf("%f %f\n", num, den);
  }
  printf("chi2 = %f\n", chi2);
  return chi2;
}

void Norm(TH1* h) {
  h->Scale(1./h->Integral());
}

void Norm2(TH1D h) {
  h.Scale(1./h.Integral());
}

int main() {
  TH1D* hd1 = new TH1D("hd1", "hd1", 10, 0., 10.);
  TH1D* hd2 = new TH1D("hd2", "hd2", 10, 0., 10.);
  hd1->Fill(5.6);
  hd2->Fill(9.6);
  hd2->Fill(1.2);
  hd2->Fill(5.5);
  hd1->Print("all");
  hd2->Print("all");
  //Norm(hd1);
  //Norm(hd2);
  Norm2(*hd1);
  Norm2(*hd2);
  hd1->Print("all");
  hd2->Print("all");
  return 0;
  auto chi2 = calc_chi2(hd1, hd2);
  TH1I* hi1 = new TH1I("hi1", "hi1", 10, 0., 10.);
  TH1I* hi2 = new TH1I("hi2", "hi2", 10, 0., 10.);
  hi1->Fill(5.6);
  hi2->Fill(9.6);
  hi2->Fill(1.2);
  hi2->Fill(5.5);
  chi2 = calc_chi2(hi1, hi2);
  std::vector<TH1*> hists1, hists2;
  hists1.push_back(hd1);
  hists2.push_back(hd2);
  hists1.push_back(hi1);
  hists2.push_back(hi2);
  for(auto i = 0; i < hists1.size(); i++) {
    double chi2 = calc_chi2(hists1[i], hists2[i]);
  }
}
