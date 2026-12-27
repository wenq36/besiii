#ifndef __CINT__
#include "RooGlobalFunc.h"
#endif
#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <math.h>
#include "TMath.h"
#include "TAxis.h"
#include "TCut.h"
#include "TH1F.h"
#include "TH2F.h"
#include "TFile.h"
#include "TTree.h"
#include "TCanvas.h"
#include "TFrame.h"
#include "TNtuple.h"
#include "TPostScript.h"
#include "RooFit.h"
#include "RooRealVar.h"
#include "RooGaussian.h"
#include "RooNovosibirsk.h"
#include "RooCBShape.h"
#include "RooChebychev.h"
#include "RooBreitWigner.h"
#include "RooDataHist.h"
#include "RooDataSet.h"
#include "RooArgusBG.h"
#include "RooArgList.h"
#include "RooAddPdf.h"
#include "RooAbsPdf.h"
#include "RooKeysPdf.h"
#include "RooPlot.h"
#include "RooWorkspace.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"

using namespace RooFit;

/////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//please change and do how_to_get_pdf first!!!!
//please change your cut.root first!!!!!

void check_sigmc_pdf()
{
    TString mode      = "199";
    TString year      = "all";
    TString file_type = "opt_sig.root";
    double X_axis[3]  = {100, -0.1, 0.6};  // bins, min, max

//========================================================================================
//========================================================================================

    setStyle();

    RooRealVar Mmiss2_VF1("Mmiss2_VF1", "Mmiss2_VF1", X_axis[1], X_axis[2]);
    TString BranName("Mmiss2_VF1");

    TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";

        for (int ii = 0; ii < 15; ii++) { //change ii<16
        int mass = 50 * ii;
       // if (mass == 750) mass = 740;

    TCut cut(Form("Mass_Chi == %d", mass));

    //input
    TFile* file = new TFile(Form("%s/sigmc/%s/%s", str_dir.Data(), year.Data(), file_type.Data()));
    if (!file || file->IsZombie()) {
        std::cerr << "Failed to open file: " << file_type << std::endl;
        return;
    }
    
    TTree* tree = dynamic_cast<TTree*>(file->Get(Form("STagMode%s", mode.Data())));
    if (!tree) {
        std::cerr << "Tree not found!" << std::endl;
        file->Close();
        return;
    }

    RooRealVar Mass_Chi("Mass_Chi", "Mass_Chi", 0, 1000);
    RooDataSet* data = new RooDataSet(Form("data_%d", mass), "Selected Data", tree, RooArgSet(Mmiss2_VF1,Mass_Chi), cut);
    if (!data) {
        std::cerr << "Failed to create RooDataSet!" << std::endl;
        file->Close();
        return;
    }

    // loading pdf
    TFile* file_sig_pdf = TFile::Open(Form("root/sigmc_pdf_%d.root", mass));
    if (!file_sig_pdf || file_sig_pdf->IsZombie()) {
        std::cerr << "Failed to open PDF file for mass " << mass << std::endl;
    }

    RooWorkspace* sigmc_w = dynamic_cast<RooWorkspace*>(file_sig_pdf->Get(Form("sigmc_w_%d", mass)));
    if (!sigmc_w) {
        std::cerr << "Workspace sigmc_w_" << mass << " not found!" << std::endl;
    }

    sigmc_w->Print();

    RooAbsPdf* SignalPdf = sigmc_w->pdf(Form("sigmc_pdf_%d", mass));
    if (!SignalPdf) {
        std::cerr << "PDF sigmc_pdf_" << mass << " not found!" << std::endl;
    }

    SignalPdf->SetName("SignalPdf");

    // Fit and Draw
    SignalPdf->fitTo(*data, Extended(kTRUE));

    RooPlot* frame = Mmiss2_VF1.frame();
    data->plotOn(frame, RooFit::Name("data"), Binning(X_axis[0]), LineWidth(2), MarkerStyle(20), MarkerSize(1.25));
    SignalPdf->plotOn(frame, RooFit::Name("fit"), LineColor(kRed), LineWidth(5));

    frame->GetXaxis()->SetTitle("M_{miss}^{2} (GeV^{2})");
    frame->GetYaxis()->SetTitle(Form("Events/%.2fMeV^{2}", 1000 * (X_axis[2] - X_axis[1]) / X_axis[0]));
    frame->GetYaxis()->SetTitleOffset(1);

    // 
    TCanvas* can = new TCanvas(Form("can_%d", mass), "umiss", 800, 600);
    setPad();
    frame->Draw();
    TLegend* legend = nullptr;
    if (mass >= 500)
    legend = new TLegend(0.20, 0.65, 0.43, 0.88, "", "brNDC");
    else
    legend = new TLegend(0.60, 0.65, 0.83, 0.88, "", "brNDC");

    legend->AddEntry(frame->findObject("data"), "Signal MC", "lep");
    legend->AddEntry(frame->findObject("fit"), "Signal PDF", "lp");
    legend->SetFillColor(0);
    legend->SetBorderSize(0);
    legend->Draw();

    can->SetLeftMargin(0.13);
    can->SetRightMargin(0.1);
    can->SetTopMargin(0.1);
    can->SetBottomMargin(0.18);
    can->Update();
    can->SaveAs(Form("image/sig_%d.png", mass));
    can->SaveAs(Form("image/sig_%d.pdf", mass));

    delete can;
    delete file;
    delete file_sig_pdf;}
}
