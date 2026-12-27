#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#include "TGraph.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TPad.h"
#include "TLine.h"
#include "TAxis.h"
#include "TStyle.h"
#include "TSystem.h"

struct FitData {
    double nsig = 0.0;
    double nsigError = 0.0;
    double significance = 0.0;
    bool valid = false;
};

std::string trim(const std::string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

FitData readFitData(const std::string& filename) {
    FitData data;
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Warning: cannot open file " << filename << std::endl;
        return data;
    }

    std::string line;
    bool hasNsig = false;
    bool hasSignificance = false;

    while (std::getline(file, line)) {
        if (line.find("Nsig:") != std::string::npos) {
            size_t colon_pos = line.find(":");
            size_t plus_minus_pos = line.find("+/-");

            if (colon_pos != std::string::npos && plus_minus_pos != std::string::npos) {
                std::string nsig_str = trim(line.substr(colon_pos + 1, plus_minus_pos - colon_pos - 1));
                std::string error_str = trim(line.substr(plus_minus_pos + 3));

                try {
                    data.nsig = std::stod(nsig_str);
                    data.nsigError = std::stod(error_str);
                    hasNsig = true;
                } catch (...) {
                    std::cerr << "Warning: failed to parse Nsig in " << filename << std::endl;
                }
            }
        } else if (line.find("Significance:") != std::string::npos) {
            size_t colon_pos = line.find(":");
            if (colon_pos != std::string::npos) {
                std::string sig_str = trim(line.substr(colon_pos + 1));
                try {
                    data.significance = std::stod(sig_str);
                    hasSignificance = true;
                } catch (...) {
                    std::cerr << "Warning: failed to parse Significance in " << filename << std::endl;
                }
            }
        }
    }

    file.close();
    data.valid = hasNsig && hasSignificance;
    return data;
}

void draw_semi(int draw_sigma = 1) {
    gStyle->SetOptStat(0);

    std::vector<double> xValues;
    std::vector<double> xErrors;
    std::vector<double> nsigValues;
    std::vector<double> nsigErrors;
    std::vector<double> significanceValues;

    for (int i = 0; i <= 700; i += 50) {
        std::string filename = "./output/output_fit_semidata_mass" + std::to_string(i) + ".txt";
        FitData data = readFitData(filename);

        if (!data.valid) {
            std::cerr << "Skip invalid file: " << filename << std::endl;
            continue;
        }

        xValues.push_back(i);
        xErrors.push_back(0.0);
        nsigValues.push_back(data.nsig);
        nsigErrors.push_back(data.nsigError);
        significanceValues.push_back(data.significance);
    }

    if (xValues.empty()) {
        std::cerr << "Error: no valid input points found." << std::endl;
        return;
    }

    int nPoints = static_cast<int>(xValues.size());

 /*   TGraphErrors* graphNsig = new TGraphErrors(
        nPoints,
        xValues.data(),
        nsigValues.data(),
        xErrors.data(),
        nsigErrors.data()
    );*/

TGraph* graphNsig = new TGraph(
    nPoints,
    xValues.data(),
    nsigValues.data()
);

    TGraph* graphSignificance = new TGraph(
        nPoints,
        xValues.data(),
        significanceValues.data()
    );

    graphNsig->SetLineColor(kBlack);
    graphNsig->SetLineWidth(2);
    graphNsig->SetMarkerColor(kBlack);
    graphNsig->SetMarkerStyle(20);
    graphNsig->SetMarkerSize(1.0);
    graphNsig->SetFillStyle(0);

    graphSignificance->SetLineColor(kBlack);
    graphSignificance->SetLineWidth(2);
    graphSignificance->SetMarkerColor(kBlack);
    graphSignificance->SetMarkerStyle(21);
    graphSignificance->SetMarkerSize(1.0);

    double nsigMax = *std::max_element(nsigValues.begin(), nsigValues.end());
    double nsigMin = *std::min_element(nsigValues.begin(), nsigValues.end());

    double yMaxNsig = (nsigMax > 0.0) ? 1.5 * nsigMax : 1.0;
    double yMinNsig = std::min(0.0, 1.2 * nsigMin);

    TCanvas* canvas = new TCanvas("canvas", "Fit Results", 1000, 600);

    TPad* pad1 = new TPad("pad1", "Nsig Pad", 0.0, 0.6, 1.0, 1.0);
    TPad* pad2 = new TPad("pad2", "Significance Pad", 0.0, 0.0, 1.0, 0.6);

    pad1->SetBottomMargin(0.02);
    pad1->SetTopMargin(0.10);
    pad1->SetLeftMargin(0.12);
    pad1->SetRightMargin(0.05);

    pad2->SetTopMargin(0.02);
    pad2->SetBottomMargin(0.18);
    pad2->SetLeftMargin(0.12);
    pad2->SetRightMargin(0.05);

    pad1->Draw();
    pad2->Draw();

    TLine* lineNsig0 = nullptr;
    TLine* lineSigP3 = nullptr;
    TLine* lineSigM3 = nullptr;

    double xmin = xValues.front();
    double xmax = xValues.back();

    pad1->cd();
    graphNsig->Draw("APL");
    graphNsig->SetTitle(";M_{#chi};Nsig");
    graphNsig->GetXaxis()->SetLabelSize(0);
    graphNsig->GetXaxis()->SetTitleSize(0);
    graphNsig->GetYaxis()->SetTitleSize(0.10);
    graphNsig->GetYaxis()->SetTitleOffset(0.50);
    graphNsig->GetYaxis()->SetLabelSize(0.08);
    graphNsig->GetYaxis()->SetRangeUser(yMinNsig, yMaxNsig);

    if (draw_sigma == 1) {
        lineNsig0 = new TLine(xmin, 0.0, xmax, 0.0);
        lineNsig0->SetLineColor(kRed);
        lineNsig0->SetLineStyle(2);
        lineNsig0->SetLineWidth(2);
        lineNsig0->Draw("same");
    }

    pad2->cd();
    graphSignificance->Draw("APL");
    graphSignificance->SetTitle(";M_{#chi}[MeV];Significance");
    graphSignificance->GetXaxis()->SetTitleSize(0.08);
    graphSignificance->GetXaxis()->SetTitleOffset(0.9);
    graphSignificance->GetXaxis()->SetLabelSize(0.06);
    graphSignificance->GetYaxis()->SetTitleSize(0.10);
    graphSignificance->GetYaxis()->SetTitleOffset(0.50);
    graphSignificance->GetYaxis()->SetLabelSize(0.08);
    graphSignificance->GetYaxis()->SetRangeUser(-5.0, 5.0);

    if (draw_sigma == 1) {
        lineSigP3 = new TLine(xmin, 3.0, xmax, 3.0);
        lineSigM3 = new TLine(xmin, -3.0, xmax, -3.0);

        lineSigP3->SetLineColor(kRed);
        lineSigP3->SetLineStyle(2);
        lineSigP3->SetLineWidth(2);

        lineSigM3->SetLineColor(kRed);
        lineSigM3->SetLineStyle(2);
        lineSigM3->SetLineWidth(2);

        lineSigP3->Draw("same");
        lineSigM3->Draw("same");
    }

    pad1->cd();
    TLegend* legend = new TLegend(0.68, 0.60, 0.90, 0.86);
    legend->AddEntry(graphNsig, "Nsig", "lp");
    legend->AddEntry(graphSignificance, "Significance", "lp");
    if (draw_sigma == 1 && lineSigP3 != nullptr) {
        legend->AddEntry(lineSigP3, "Ref. line", "l");
    }
    legend->SetBorderSize(0);
    legend->SetFillStyle(0);
    legend->SetTextSize(0.08);
    legend->Draw();

    canvas->Update();

    gSystem->mkdir("image", kTRUE);
    canvas->SaveAs("image/draw_fit.pdf");
    canvas->SaveAs("image/draw_fit.png");
}
