#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "TGraph.h"
#include "TCanvas.h"
#include "TAxis.h"
#include "TLegend.h"
#include "TString.h" // For Form()

int get_last_num(std::string file_name) {
    std::ifstream file(file_name);
    if (!file.is_open()) return -1;

    std::string line;
    std::string last_num_line;

    while (std::getline(file, line)) {
        if (line.find("num=") != std::string::npos) {
            last_num_line = line; // 
        }
    }
    file.close();

    if (!last_num_line.empty()) {
        size_t pos = last_num_line.find('=');
        return std::stoi(last_num_line.substr(pos + 1));
    }

    return -1;
}


void draw_efficiency() {
    // ScanMassPoints info
    int masspoint_MAX = 700; // MeV
    int masspoint_MIN = 0;
    int masspoint_StepLength = 50;
    int NumOfmasspoints = (masspoint_MAX - masspoint_MIN) / masspoint_StepLength + 1;

    // Mass points
    std::vector<double> mass_points; // Change to double
    for (int i = 0; i < NumOfmasspoints; i++) {
        mass_points.push_back(masspoint_MIN + i * masspoint_StepLength);
    }

    // Efficiencies
    std::vector<double> efficiencies;

double last_all_num = 0;

 for (double mass : mass_points) {

std::string file_name0 = Form("eff/mode0_all_sigmc_%d.txt", static_cast<int>(mass));
std::string file_name1 = Form("eff/mode1_all_sigmc_%d.txt", static_cast<int>(mass));
std::string file_name3 = Form("eff/mode3_all_sigmc_%d.txt", static_cast<int>(mass));


last_all_num=get_last_num(file_name0)+get_last_num(file_name1)+get_last_num(file_name3);

efficiencies.push_back(static_cast<double>(last_all_num) / 1753571.0);//1753571 is the total events generated

 }

/*
    // Loop over mass points
    for (double mass : mass_points) { // Change to double
        std::string file_name = Form("eff/mode0_all_sigmc_%d.txt", static_cast<int>(mass));
        std::ifstream file(file_name);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file " << file_name << std::endl;
            continue;
        }

        std::string line;
        std::string last_line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                last_line = line;
            }
        }

        // Extract efficiency from the last line
        double efficiency = 0;
        if (!last_line.empty()) {
            std::istringstream iss(last_line);
            std::string token;
            iss >> token; // Skip the first column (cut name)
            iss >> efficiency; // Read the efficiency value
        }

        efficiencies.push_back(efficiency);
        file.close();
    }
*/
    // Create TGraph
    TGraph *graph = new TGraph(mass_points.size(), mass_points.data(), efficiencies.data());
    graph->SetTitle("Absolute Efficiency of Signal MC");
    graph->SetMarkerStyle(20);
    graph->SetMarkerColor(kBlack);
    graph->SetMarkerSize(1);
    graph->SetLineColor(kBlack);
    graph->SetLineWidth(2);
    //graph->SetLineStyle(6);

    // Create canvas and draw graph
    TCanvas *can = new TCanvas("can", "can", 800, 600);
    graph->Draw("ALP");

    // Set axis titles
    graph->GetXaxis()->SetTitle("Mass point (MeV)");
    graph->GetYaxis()->SetTitle("Efficiency");

    // Save the canvas
    can->SaveAs("image/efficiency_vs_mass.pdf");
    can->SaveAs("image/efficiency_vs_mass.png");

    std::cout << "Plot saved as efficiency_vs_mass.pdf and efficiency_vs_mass.png" << std::endl;
}
