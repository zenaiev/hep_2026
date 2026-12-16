import ROOT


def calc_chi2(h1, h2):
  if h1.GetNbinsX() != h2.GetNbinsX():
    print("Inconsistent number of bins\n")
    return -1.0
  for b in range(h1.GetNbinsX()+1):
    if h1.GetBinLowEdge(b) != h2.GetBinLowEdge(b):
      print("Inconsistent bin boundaries\n")
      return -1.0
  chi2 = 0.
  for b in range(h1.GetNbinsX()):
    num = ROOT.TMath.Power(h1.GetBinContent(b+1) - h2.GetBinContent(b+1), 2.)
    den = ROOT.TMath.Power(h1.GetBinError(b+1), 2.) + ROOT.TMath.Power(h2.GetBinError(b+1), 2.)
    if den != 0.:
      chi2 += num / den
  print("chi2 = {:f}".format(chi2))
  return chi2

def Norm(h):
  h = h.Clone()
  h.Scale(1./h.Integral())

if __name__ == '__main__':
  hd1 = ROOT.TH1D("hd1", "hd1", 10, 0., 10.)
  hd2 = ROOT.TH1D("hd2", "hd2", 10, 0., 10.)
  hd1.Fill(5.6)
  hd2.Fill(9.6)
  hd2.Fill(1.2)
  hd2.Fill(5.5)
  hd1.Print("all")
  hd2.Print("all")
  Norm(hd1)
  Norm(hd2)
  hd1.Print("all")
  hd2.Print("all")
  chi2 = calc_chi2(hd1, hd2)
  hi1 = ROOT.TH1I("hi1", "hi1", 10, 0., 10.)
  hi2 = ROOT.TH1I("hi2", "hi2", 10, 0., 10.)
  hi1.Fill(5.6)
  hi2.Fill(9.6)
  hi2.Fill(1.2)
  hi2.Fill(5.5)
  chi2 = calc_chi2(hi1, hi2)
  hists1, hists2 = [], []
  hists1.append(hd1)
  hists2.append(hd2)
  hists1.append(hi1)
  hists2.append(hi2)
  for i in range(len(hists1)):
    chi2 = calc_chi2(hists1[i], hists2[i])
