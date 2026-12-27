#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include "TGraph.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TMultiGraph.h"
#include "TLegend.h"
#include "TPad.h"
#include "TFrame.h"

// Define a struct to store fit data
struct FitData {
    double nsig;
    double nsigError;
    double significance;
};

// Function to read the file and extract fit data
FitData readFitData(const std::string& filename) {
    FitData data;
    std::ifstream file(filename);
    std::string line;
    
    while (std::getline(file, line)) {
        if (line.find("Nsig:") != std::string::npos) {
            // Parse line like: "Nsig: 18.8865 +/- 7.02533"
            size_t colon_pos = line.find(":");
            size_t plus_minus_pos = line.find("+/-");
            
            if (colon_pos != std::string::npos && plus_minus_pos != std::string::npos) {
                std::string nsig_str = line.substr(colon_pos + 1, plus_minus_pos - colon_pos - 1);
                std::string error_str = line.substr(plus_minus_pos + 3);
                
                // Remove any whitespace
                nsig_str.erase(0, nsig_str.find_first_not_of(" \t"));
                nsig_str.erase(nsig_str.find_last_not_of(" \t") + 1);
                error_str.erase(0, error_str.find_first_not_of(" \t"));
                error_str.erase(error_str.find_last_not_of(" \t") + 1);
                
                data.nsig = std::stod(nsig_str);
                data.nsigError = std::stod(error_str);
            }
        } else if (line.find("Significance:") != std::string::npos) {
            // Parse line like: "Significance: 2.64982"
            size_t colon_pos = line.find(":");
            if (colon_pos != std::string::npos) {
                std::string sig_str = line.substr(colon_pos + 1);
                // Remove any whitespace
                sig_str.erase(0, sig_str.find_first_not_of(" \t"));
                sig_str.erase(sig_str.find_last_not_of(" \t") + 1);
                data.significance = std::stod(sig_str);
            }
        }
    }
    file.close();
    return data;
}

void draw_semi() {
    std::vector<double> xValues; // Store x-axis data (0, 45, 90, ..., 540)
    std::vector<double> nsigValues; // Store Nsig data
    std::vector<double> nsigErrors; // Store Nsig errors
    std::vector<double> significanceValues; // Store Significance data

   int draw_sigma =0;//

    // Read files from 0 to 540
    for (int i = 0; i <= 700; i += 50) {
        std::string filename = "./output/output_fit_semidata_mass" + std::to_string(i) + ".txt";
        FitData data = readFitData(filename);
        xValues.push_back(i);
        nsigValues.push_back(data.nsig);
        nsigErrors.push_back(data.nsigError);
        significanceValues.push_back(data.significance);
    }

    // Create TGraph objects
  //  TGraphErrors* graphNsig = new TGraphErrors(xValues.size(), xValues.data(), nsigValues.data(), nullptr, nsigErrors.data());
    TGraph* graphSignificance = new TGraph(xValues.size(), xValues.data(), significanceValues.data());
    TGraph* graphNsig = new TGraph(xValues.size(), xValues.data(), nsigValues.data());

    // Set graph styles - all in black
    graphNsig->SetLineColor(kBlack);
    graphNsig->SetLineWidth(2);
    graphNsig->SetMarkerColor(kBlack);
    graphNsig->SetMarkerStyle(20);
    graphNsig->SetMarkerSize(1);
    
    // Set error bar style to vertical lines only
    graphNsig->SetFillStyle(0); // No fill
    graphNsig->SetLineWidth(2); // Line width for the main curve

    graphSignificance->SetLineColor(kBlack);
    graphSignificance->SetLineWidth(2);
    graphSignificance->SetMarkerColor(kBlack);
    graphSignificance->SetMarkerStyle(21);
    graphSignificance->SetMarkerSize(1);

    // Create a wider and shorter canvas
    TCanvas* canvas = new TCanvas("canvas", "Fit Results", 1000, 600); // Wider (1000) and shorter (600)
    
    // Create two pads with reduced spacing and adjusted heights
    TPad* pad1 = new TPad("pad1", "Nsig Pad", 0.0, 0.6, 1.0, 1.0);  // Top pad: 45% height
    TPad* pad2 = new TPad("pad2", "Significance Pad", 0.0, 0.0, 1.0, 0.6);  // Bottom pad: 55% height
    
    // Reduce margins to minimize spacing between pads
    pad1->SetBottomMargin(0.02);  // Very small bottom margin to reduce spacing
    pad1->SetTopMargin(0.1);
    pad1->SetLeftMargin(0.12);
    pad1->SetRightMargin(0.05);
    
    pad2->SetTopMargin(0.02);     // Very small top margin to reduce spacing
    pad2->SetBottomMargin(0.18);  // Space for x-axis labels
    pad2->SetLeftMargin(0.12);
    pad2->SetRightMargin(0.05);
    
    pad1->Draw();
    pad2->Draw();

    // Draw Nsig in the top pad
    pad1->cd();
    graphNsig->Draw("ALP");  // Use "AP" for points with error bars
    graphNsig->SetTitle(";M_{#chi};Nsig");
    graphNsig->GetXaxis()->SetLabelSize(0);  // Hide x-axis labels on top pad
    graphNsig->GetXaxis()->SetTitleSize(0);
    graphNsig->GetYaxis()->SetTitleSize(0.1);
    graphNsig->GetYaxis()->SetTitleOffset(0.5);
    graphNsig->GetYaxis()->SetLabelSize(0.08);

    // Draw Significance in the bottom pad
    pad2->cd();
    graphSignificance->Draw("APL");
    graphSignificance->SetTitle(";M_{#chi}[MeV/c^{2}];Significance");
    graphSignificance->GetXaxis()->SetTitleSize(0.08);
    graphSignificance->GetXaxis()->SetTitleOffset(0.9);
    graphSignificance->GetXaxis()->SetLabelSize(0.06);
    graphSignificance->GetYaxis()->SetTitleSize(0.1);
    graphSignificance->GetYaxis()->SetTitleOffset(0.5);
    graphSignificance->GetYaxis()->SetLabelSize(0.08);
    graphSignificance->GetYaxis()->SetRangeUser(-3.5, 3.5);

    //3sigma line
    if(draw_sigma==1){
    TLine* line1 =new TLine();
    TLine* line2 =new TLine();
    TLine* line3 =new TLine();

    line1->SetLineColor(kRed);
    line1->SetLineStyle(2);
    line1->SetLineWidth(2);
    line2->SetLineColor(kRed);
    line2->SetLineStyle(2);
    line2->SetLineWidth(2);
    line3->SetLineColor(kBlack);
    line3->SetLineStyle(2);
    line3->SetLineWidth(2);


    double xmin = graphNsig->GetXaxis()->GetXmin();
    double xmax = graphNsig->GetXaxis()->GetXmax();  
    line1->DrawLine(xmin, 3, xmax, 3);
    line2->DrawLine(xmin, -3, xmax, -3);
    line3->DrawLine(xmin, 0, xmax, 0); }


    // Add a legend to the top pad
    pad1->cd();
    TLegend* legend = new TLegend(0.7, 0.65, 0.9, 0.85);
    legend->AddEntry(graphNsig, "Nsig", "lp");
    legend->AddEntry(graphSignificance, "Significance", "lp");
    legend->AddEntry(line1,"3#sigma","l");
    legend->SetBorderSize(0);
    legend->SetTextSize(0.08);
    legend->Draw();

    // Update the canvas
    canvas->Update();

    // Save the graph as a PDF file
    canvas->SaveAs("image/draw_fit.pdf");
    canvas->SaveAs("image/draw_fit.png");
}
