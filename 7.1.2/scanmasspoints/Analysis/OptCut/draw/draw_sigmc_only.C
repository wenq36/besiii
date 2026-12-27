#include <string>
#include <vector>
#include <iostream>
#include <TMath.h>
#include <TFile.h>
#include <TTree.h>
#include "TCut.h"
#include "TStyle.h"
#include "TCanvas.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"

void draw_sigmc_only() {
    TString mode            = "199";
    TString year            = "all";
    TString file_name       = "opt_sig.root";
    double  X_axis[3]       = {100, -0.25, 0.6}; // bins, Xmin, Xmax
    TString data            = "0"; // 0, semi, 1
    TString variable        = "Mmiss2_VF1";
    TString xTitle          = "M^{2}_{miss}";
    int isGeV               = 2; // 0, 1, 2
    bool isLog              = 0;

    // ScanMassPoints info
    int masspoint_MAX = 700; // MeV
    int masspoint_MIN = 0;
    int masspoint_StepLength = 50;
    int NumOfmasspoints = (masspoint_MAX - masspoint_MIN) / masspoint_StepLength + 1;
	
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
    TChain *sigmc_ch = new TChain(Form("STagMode%s", mode.Data()));
    sigmc_ch->Add(Form("%s/sigmc/all/%s", str_dir.Data(), file_name.Data()));

    // Create canvas and draw signal histogram
    TCanvas *can = new TCanvas("can", "can", 800, 600);
    can->SetFillColor(0);
    can->SetFrameFillColor(0);
    can->SetLeftMargin(0.16);
    can->SetTopMargin(0.1);
    can->SetRightMargin(0.1);
    can->SetBottomMargin(0.18);
    can->SetLogy(isLog);

    // Legend
    TLegend *legend = new TLegend(0.2, 0.85, 0.35, 0.3); // Move legend to the left
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetTextSize(0.03);

	int LineColor[15] = {1,2,3,4,5,6,7,8,9,13,46,38,28,616,807};

    // Find the global maximum bin content
    double global_max = 0;
    for (int i = 0; i < NumOfmasspoints; i++) {
        int mass = masspoint_MIN + i * masspoint_StepLength;

        TCut cut = Form("Mass_Chi==%d", mass);
        TCut range_cut = Form("%s>=%f&&%s<=%f", variable.Data(), X_axis[1], variable.Data(), X_axis[2]);
        cut = cut && range_cut;

        // TH1D for signal MC
        TH1D *sigmc_h = new TH1D(Form("sigmc_h_%d", mass), "", X_axis[0], X_axis[1], X_axis[2]);
        sigmc_ch->Project(Form("sigmc_h_%d", mass), variable, cut);

        // Update global maximum
        double current_max = sigmc_h->GetMaximum();
		cout << mass << "MeV:current_max=" << current_max << endl;
        if (current_max > global_max) {
            global_max = current_max;
        }
    }

    // Loop over mass points
    for (int i = 0; i < NumOfmasspoints; i++) {
        int mass = masspoint_MIN + i * masspoint_StepLength;

        TCut cut = Form("Mass_Chi==%d", mass);
        TCut range_cut = Form("%s>=%f&&%s<=%f", variable.Data(), X_axis[1], variable.Data(), X_axis[2]);
        cut = cut && range_cut;

        // TH1D for signal MC
        TH1D *sigmc_h = new TH1D(Form("sigmc_h_%d", mass), "", X_axis[0], X_axis[1], X_axis[2]);
        sigmc_h->SetLineColor(LineColor[i]); // Different color for each mass
        sigmc_h->SetLineWidth(2); // Increase line width
        sigmc_h->SetFillStyle(0); // No fill
        sigmc_h->SetFillColor(0); // No fill
        sigmc_h->SetStats(0); // Disable statistics box
        sigmc_ch->Project(Form("sigmc_h_%d", mass), variable, cut);

        // Set the same maximum for all histograms
        sigmc_h->SetMaximum(global_max * 1.1); // Add 10% margin

		// Scale the histogram to the global maximum
    //    sigmc_h->Scale(sigmc_h->GetMaximum() / global_max);

        if (isGeV == 1) {
            sigmc_h->GetXaxis()->SetTitle(Form("%s(GeV)", xTitle.Data()));
            sigmc_h->GetYaxis()->SetTitle(Form("Events / %.fMeV", 1000 * (X_axis[2] - X_axis[1]) / X_axis[0]));
        }
        else if (isGeV == 2) {
            sigmc_h->GetXaxis()->SetTitle(Form("%s(GeV^{2})", xTitle.Data()));
            sigmc_h->GetYaxis()->SetTitle(Form("Events / %.fMeV^{2}", 1000000 * (X_axis[2] - X_axis[1]) / X_axis[0]));
        }
        else {
            sigmc_h->GetXaxis()->SetTitle(Form("%s", xTitle.Data()));
            sigmc_h->GetYaxis()->SetTitle(Form("Events / %.2f", (X_axis[2] - X_axis[1]) / X_axis[0]));
        }

        sigmc_h->GetYaxis()->SetTitleOffset(1.2);
        sigmc_h->GetYaxis()->SetMaxDigits(4);

        // Draw the histogram
        if (i == 0) {
            sigmc_h->Draw("HIST");
        } else {
            sigmc_h->Draw("HIST SAME");
        }

        // Add entry to legend
        legend->AddEntry(sigmc_h, Form("%d MeV", mass), "l");
    }

    // Draw legend
    legend->Draw();

    // Save the canvas
    can->SaveAs(Form("image/%s_sig_all.pdf", variable.Data()));
    can->SaveAs(Form("image/%s_sig_all.png", variable.Data()));

    cout << "\n\tFinish!!!" << endl;
}
