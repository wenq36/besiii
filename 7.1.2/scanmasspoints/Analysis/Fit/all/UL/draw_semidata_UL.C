#include <iostream>
#include <fstream>
#include <vector>
#include "TGraph.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TMultiGraph.h"
#include "TLegend.h"

// Define a struct to store UL data
struct ULData {
    double expectedUL;
    double plus1sigmaUL;
    double minus1sigmaUL;
    double plus2sigmaUL;
    double minus2sigmaUL;
    double ObservedUL;
};

// Function to read the file and extract UL data
ULData readULData(const std::string& filename) {
    ULData data;
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) {
        if (line.find("Expected UL:") != std::string::npos) {
            sscanf(line.c_str(), "Expected UL: %lf", &data.expectedUL);
        } else if (line.find("+1 sigma UL:") != std::string::npos) {
            sscanf(line.c_str(), "+1 sigma UL: %lf", &data.plus1sigmaUL);
        } else if (line.find("-1 sigma UL:") != std::string::npos) {
            sscanf(line.c_str(), "-1 sigma UL: %lf", &data.minus1sigmaUL);
        } else if (line.find("+2 sigma UL:") != std::string::npos) {
            sscanf(line.c_str(), "+2 sigma UL: %lf", &data.plus2sigmaUL);
        } else if (line.find("-2 sigma UL:") != std::string::npos) {
            sscanf(line.c_str(), "-2 sigma UL: %lf", &data.minus2sigmaUL);
        }
          else if (line.find("Observed UL:") != std::string::npos) {
            sscanf(line.c_str(), "Observed UL: %lf", &data.ObservedUL);
        }

    }

    file.close();
    return data;
}

void draw_semidata_UL() {
    std::vector<double> xValues; // Store x-axis data (0, 50, 100, ..., 500)
    std::vector<double> expectedULs; // Store Expected UL data
    std::vector<double> plus1sigmaULs; // Store +1 sigma UL data
    std::vector<double> minus1sigmaULs; // Store -1 sigma UL data
    std::vector<double> plus2sigmaULs; // Store +2 sigma UL data
    std::vector<double> minus2sigmaULs; // Store -2 sigma UL data
    std::vector<double> ObservedULs;

    // Read files from 0 to 500
    for (int i = 0; i <= 700; i += 50) {
        std::string filename = "./output/output_UL_semidata_" + std::to_string(i) + ".txt";
        ULData data = readULData(filename);

        xValues.push_back(i);
        expectedULs.push_back(data.expectedUL);
        plus1sigmaULs.push_back(data.plus1sigmaUL);
        minus1sigmaULs.push_back(data.minus1sigmaUL);
        plus2sigmaULs.push_back(data.plus2sigmaUL);
        minus2sigmaULs.push_back(data.minus2sigmaUL);
        ObservedULs.push_back(data.ObservedUL);
    }

    // Create TGraph objects
    TGraph* graphExpected = new TGraph(xValues.size(), xValues.data(), expectedULs.data());
    TGraph* graphPlus1sigma = new TGraph(xValues.size(), xValues.data(), plus1sigmaULs.data());
    TGraph* graphMinus1sigma = new TGraph(xValues.size(), xValues.data(), minus1sigmaULs.data());
    TGraph* graphPlus2sigma = new TGraph(xValues.size(), xValues.data(), plus2sigmaULs.data());
    TGraph* graphMinus2sigma = new TGraph(xValues.size(), xValues.data(), minus2sigmaULs.data());
    TGraph* graphObservedUL = new TGraph(xValues.size(), xValues.data(), ObservedULs.data());
    // Create objects for filled regions
    TGraph* graphFill1sigma = new TGraph(2 * xValues.size());
    TGraph* graphFill2sigma = new TGraph(2 * xValues.size());

    // Fill the ±1 sigma region
    for (size_t i = 0; i < xValues.size(); i++) {
        graphFill1sigma->SetPoint(i, xValues[i], plus1sigmaULs[i]);
        graphFill1sigma->SetPoint(xValues.size() + i, xValues[xValues.size() - 1 - i], minus1sigmaULs[xValues.size() - 1 - i]);
    }

    // Fill the ±2 sigma region
    for (size_t i = 0; i < xValues.size(); i++) {
        graphFill2sigma->SetPoint(i, xValues[i], plus2sigmaULs[i]);
        graphFill2sigma->SetPoint(xValues.size() + i, xValues[xValues.size() - 1 - i], minus2sigmaULs[xValues.size() - 1 - i]);
    }

    // Set graph styles
    graphExpected->SetLineColor(kBlack);
    graphExpected->SetLineWidth(3);
    graphExpected->SetLineStyle(6);
    graphExpected->SetMarkerStyle(20);
    graphExpected->SetMarkerSize(1);
    graphExpected->SetMarkerColor(kBlack);

    graphPlus1sigma->SetLineColor(kBlue);
    graphPlus1sigma->SetLineWidth(3);
    graphPlus1sigma->SetLineStyle(6);
    graphPlus1sigma->SetMarkerStyle(20);
    graphPlus1sigma->SetMarkerSize(1);
    graphPlus1sigma->SetMarkerColor(kBlue);

    graphMinus1sigma->SetLineColor(kBlue);
    graphMinus1sigma->SetLineWidth(3);
    graphMinus1sigma->SetLineStyle(6);
    graphMinus1sigma->SetMarkerStyle(20);
    graphMinus1sigma->SetMarkerSize(1);
    graphMinus1sigma->SetMarkerColor(kBlue);

    graphPlus2sigma->SetLineColor(kGreen);
    graphPlus2sigma->SetLineWidth(3);
    graphPlus2sigma->SetLineStyle(6);
    graphPlus2sigma->SetMarkerStyle(20);
    graphPlus2sigma->SetMarkerSize(1);
    graphPlus2sigma->SetMarkerColor(kGreen);

    graphMinus2sigma->SetLineColor(kGreen);
    graphMinus2sigma->SetLineWidth(3);
    graphMinus2sigma->SetLineStyle(6);
    graphMinus2sigma->SetMarkerStyle(20);
    graphMinus2sigma->SetMarkerSize(1);
    graphMinus2sigma->SetMarkerColor(kGreen);

    graphObservedUL->SetLineColor(kRed);
    graphObservedUL->SetLineWidth(3);
    graphObservedUL->SetLineStyle(6);
    graphObservedUL->SetMarkerStyle(20);
    graphObservedUL->SetMarkerSize(1);
    graphObservedUL->SetMarkerColor(kRed);


    // Set fill region styles
    graphFill1sigma->SetFillColor(kBlue); // Light blue
    graphFill1sigma->SetFillStyle(3003); //3003
    graphFill2sigma->SetFillColor(kGreen); // Light green
    graphFill2sigma->SetFillStyle(3003); //3003

    // Create a multi-graph object and add graphs
    TMultiGraph* multiGraph = new TMultiGraph();
    multiGraph->Add(graphFill2sigma, "F"); // Add fill regions first
    multiGraph->Add(graphFill1sigma, "F");
    multiGraph->Add(graphExpected, "PL");
    multiGraph->Add(graphPlus1sigma, "PL");
    multiGraph->Add(graphMinus1sigma, "PL");
    multiGraph->Add(graphPlus2sigma, "PL");
    multiGraph->Add(graphMinus2sigma, "PL");
    multiGraph->Add(graphObservedUL, "PL");

    // Create a canvas and draw the graph
    TCanvas* canvas = new TCanvas("canvas", "UL Plot", 800, 600);
    multiGraph->Draw("AL");
    multiGraph->SetTitle("Upper Limits;M_{#chi};UL");

    // Add a legend
    TLegend* legend = new TLegend(0.15, 0.85, 0.4, 0.7);
    legend->AddEntry(graphExpected, "Expected UL", "lp");
    legend->AddEntry(graphPlus1sigma, "#pm1 #sigma UL", "lp");
    legend->AddEntry(graphPlus2sigma, "#pm2 #sigma UL", "lp");
//    legend->AddEntry(graphFill1sigma, "#pm1 #sigma Band", "f");
//    legend->AddEntry(graphFill2sigma, "#pm2 #sigma Band", "f");
    legend->AddEntry(graphObservedUL, "Observed UL", "lp");
    legend->Draw();

    // Save the graph as a PDF file
    canvas->SaveAs("UL_plot/UL_plot_semidata.pdf");
    canvas->SaveAs("UL_plot/UL_plot_semidata.png");
}
