#include <string>
#include <vector>
#include <iostream>
#include <TMath.h>
#include <algorithm>
#include <TFile.h>
#include <TTree.h>
#include "TCut.h"
#include "TStyle.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TPaveText.h"
#include "TH1D.h"
#include "THStack.h"
#include "TChain.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"

void draw(){

    TString year            = "all";
    TString topo_file_name  = "init_topo*.root";  
    TString othe_file_name  = "init_cut.root";
    double  X_axis[3]       = {100, 0, 0.2};
    double  Y_axis[3]       = {0, 0, 40};
    double  Arrow[4]        = {-999, -999, -999, -999};
    TString sigmc           = "0";
    TString data            = "1";
    TString variable        = "Gamma_sum";
    TString xTitle          = "E_{#gamma}^{other}";
    int     isGeV           = 1;
    bool    isLog           = 0;
    TString LG_position     = "L";

    double bkg_scale = 40.;
    if (data == "semi") bkg_scale = 400.;

    TCut cut = "";
    TCut range_cut = Form("%s>=%f&&%s<=%f", variable.Data(), X_axis[1], variable.Data(), X_axis[2]);
    cut = cut && range_cut;

    cout << "\n\t本底处理模式: 不区分类型 (Combined Background)" << endl;

    // 设置主画布
    TCanvas *can = new TCanvas("can", "can", 800, 600);
    can->SetFillColor(0);
    can->SetFrameFillColor(0);
    can->SetLeftMargin(0.16);
    can->SetTopMargin(0.1);
    can->SetRightMargin(0.1);
    can->SetBottomMargin(0.18);
    can->SetLogy(isLog);
    setStyle();

    cout << "\n\tFinish Set Style and Canvas" << endl;


    TChain *topo_ch = new TChain("Events");
    topo_ch->Add("gamma_Combined_mc.root");

    TChain *sigmc_ch = new TChain("Events");

    TChain *data_ch = new TChain("Events");
    if (data == "1")      data_ch->Add("gamma_Combined_data.root");

    cout << "\n\tFinish Add Root To Chain" << endl;

    // --- 创建主图画布所需的直方图 (开始) ---
    TH1D *topo_h_total = new TH1D("topo_h_total", "Combined Background", X_axis[0], X_axis[1], X_axis[2]);
    topo_h_total->SetLineColor(kBlue);
    topo_h_total->SetFillColor(kBlue-7);
    topo_h_total->SetLineWidth(0);

    TH1D *sigmc_h = new TH1D("sigmc_h", "Signal MC", X_axis[0], X_axis[1], X_axis[2]);
    sigmc_h->SetLineColor(kBlack);
    sigmc_h->SetLineWidth(1);
    sigmc_h->SetFillStyle(3344);
    sigmc_h->SetFillColor(kBlack);
    if (sigmc == "1") sigmc_ch->Project("sigmc_h", variable, cut);

    TH1D *data_h = new TH1D("data_h", "Data", X_axis[0], X_axis[1], X_axis[2]);
    data_h->SetLineColor(kBlack);
    data_h->SetLineWidth(3);
    data_h->SetMarkerStyle(20);
    data_h->SetMarkerSize(0.8);
    double num_data = 0;
    if (data == "1" || data == "semi") {
        data_ch->Project("data_h", variable, cut);
        num_data = data_ch->GetEntries(cut);
    }

    double num_bkg = topo_ch->GetEntries(cut) * 1.0 ;
    topo_ch->Project("topo_h_total", variable, cut);

    THStack *bkg_h = new THStack("bkg_h", "Combined Background");
    bkg_h->Add(topo_h_total);

    topo_h_total->Scale(num_data / num_bkg );
    if (sigmc == "1") sigmc_h->Scale(topo_ch->GetEntries(cut) * 1.0 / bkg_scale / sigmc_ch->GetEntries(cut));

    can->cd();
    bkg_h->Draw("HIST");
    if (sigmc == "1") sigmc_h->Draw("HIST, same");
    if (data == "1" || data == "semi") data_h->Draw("elp, same");

    if (isGeV == 1) {
        bkg_h->GetXaxis()->SetTitle(Form("%s (GeV)", xTitle.Data()));
        bkg_h->GetYaxis()->SetTitle(Form("Events / %.1f MeV", 1000 * (X_axis[2] - X_axis[1]) / X_axis[0]));
    } else if (isGeV == 2) {
        bkg_h->GetXaxis()->SetTitle(Form("%s (GeV^{2})", xTitle.Data()));
        bkg_h->GetYaxis()->SetTitle(Form("Events / %.0f MeV^{2}", 1000000 * (X_axis[2] - X_axis[1]) / X_axis[0]));
    } else {
        bkg_h->GetXaxis()->SetTitle(Form("%s", xTitle.Data()));
        bkg_h->GetYaxis()->SetTitle(Form("Events / %.2f", (X_axis[2] - X_axis[1]) / X_axis[0]));
    }
    bkg_h->GetYaxis()->SetTitleOffset(1.2);

    int Max = 0;
    if (data == "1" || data == "semi") {
        if (data_h->GetMaximum() > Max) Max = data_h->GetMaximum();
    }
    if (bkg_h->GetMaximum() > Max) Max = bkg_h->GetMaximum();
    if (sigmc == "1" && sigmc_h->GetMaximum() > Max) Max = sigmc_h->GetMaximum();
    bkg_h->SetMaximum(1.1 * Max);
    if (isLog) {
        bkg_h->SetMinimum(0.5);
        bkg_h->SetMaximum(10 * Max);
    }
    if (Y_axis[0] == 1) {
        bkg_h->SetMinimum(Y_axis[1]);
        bkg_h->SetMaximum(Y_axis[2]);
    }

    TArrow *xy1 = nullptr;
    TArrow *xy2 = nullptr;
    if (Arrow[0] != -999 || Arrow[1] != -999) {
        double arrowY = (Y_axis[0] == 1) ? Y_axis[2] / 2 : Max / 2;
        if (Arrow[2] != -999 && Arrow[3] != -999) arrowY = (Arrow[2] + Arrow[3]) / 2;

        if (Arrow[0] != -999) {
            xy1 = new TArrow(Arrow[0], arrowY - 0.1 * arrowY, Arrow[0], arrowY + 0.1 * arrowY, 0.015, "<");
            xy1->SetLineColor(kRed);
            xy1->SetLineWidth(3);
            xy1->Draw();
        }
        if (Arrow[1] != -999) {
            xy2 = new TArrow(Arrow[1], arrowY - 0.1 * arrowY, Arrow[1], arrowY + 0.1 * arrowY, 0.015, "<");
            xy2->SetLineColor(kRed);
            xy2->SetLineWidth(3);
            xy2->Draw();
        }
    }

    int N_legend_entries = 0;
    if (data == "1" || data == "semi") N_legend_entries++;
    if (sigmc == "1") N_legend_entries++;
    N_legend_entries++;

    TLegend *legend = nullptr;
    if (LG_position == "L") {
        legend = new TLegend(0.20, 0.89 - N_legend_entries * 0.05, 0.28, 0.89);
    } else if (LG_position == "R") {
        legend = new TLegend(0.67, 0.89 - N_legend_entries * 0.05, 0.75, 0.89);
    }
    legend->SetBorderSize(0);
    legend->SetFillColor(0);
    legend->SetTextSize(0.035);

    if (data == "1") legend->AddEntry("data_h", Form("Combined Data (%.0f)", num_data), "elp");
    if (data == "semi") legend->AddEntry("data_h", Form("Semi Data (%.0f)", num_data), "elp");
    if (sigmc == "1") legend->AddEntry("sigmc_h", "Signal MC", "f");
    legend->AddEntry("topo_h_total", Form("Combined Bkg (%.0f)", num_bkg), "f");

    legend->Draw();

    TPaveText *pt = nullptr;
    if (Arrow[0] != -999 || Arrow[1] != -999) {
        if (LG_position == "L") pt = new TPaveText(0.63, 0.7, 0.63, 0.9, "BRNDC");
        if (LG_position == "R") pt = new TPaveText(0.25, 0.7, 0.25, 0.9, "BRNDC");
        if (pt) {
            pt->SetFillStyle(0);
            pt->SetBorderSize(0);
            pt->SetTextAlign(10);
            pt->SetTextSize(0.04);
            pt->SetTextColor(kRed);
            TString arrowText = "Arrow : ";
            if (Arrow[0] != -999 && Arrow[1] != -999 && fabs(Arrow[0] - Arrow[1]) > 1e-9) {
                arrowText += Form("%.3f, %.3f", Arrow[0], Arrow[1]);
            } else if (Arrow[0] != -999) {
                arrowText += Form("%.3f", Arrow[0]);
            } else if (Arrow[1] != -999) {
                arrowText += Form("%.3f", Arrow[1]);
            }
            pt->AddText(arrowText);
            pt->Draw();
        }
    }
    // --- 创建主图画布所需的直方图 (结束) ---

    can->Update();
    cout << "\n\tFinish Draw Main Canvas" << endl;

    // ======================= 以下是新增的子图（小窗口）部分 =======================
    cout << "\n\tStart Creating Sub-pad (小窗口)..." << endl;

    // 创建子图画布 (TPad)，定义其在主画布上的位置和大小
    TPad *subpad = new TPad("subpad", "subpad", 0.25, 0.2, 0.85, 0.7);
    subpad->SetFillColor(0);
    subpad->SetBorderMode(0);
    subpad->SetFrameFillStyle(0);
    subpad->SetFrameBorderMode(0);
    subpad->Draw(); // 在画布上绘制出子图区域
    subpad->cd();   // 将当前绘图上下文切换到子图，接下来的绘图操作都在子图内进行

    // 定义子图的X轴范围 (放大显示的区间)
    double sub_Xmin = 0.02;
    double sub_Xmax = 0.2;

    // --- 创建子图所需的直方图 (开始) ---
    // 为数据、信号MC、合并本底创建新的直方图，用于子图
    TH1D *sub_data_h = new TH1D("sub_data_h", "", 50, sub_Xmin, sub_Xmax);
    TH1D *sub_sigmc_h = new TH1D("sub_sigmc_h", "", 50, sub_Xmin, sub_Xmax);
    TH1D *sub_topo_h_total = new TH1D("sub_topo_h_total", "", 50, sub_Xmin, sub_Xmax); // 合并本底在子图中的直方图

    // 设置子图本底的样式，与主图保持一致
    sub_topo_h_total->SetLineColor(topo_h_total->GetLineColor());
    sub_topo_h_total->SetFillColor(topo_h_total->GetFillColor());
    sub_topo_h_total->SetLineWidth(0);

    // 设置子图信号MC的样式
    if (sigmc == "1") {
        sub_sigmc_h->SetLineColor(kBlack);
        sub_sigmc_h->SetLineWidth(1);
        sub_sigmc_h->SetFillStyle(3344);
        sub_sigmc_h->SetFillColor(kBlack);
    }

    // 定义子图的Cut条件：在主图Cut的基础上，追加X轴范围限制
    TCut sub_cut = cut && Form("%s>=%f&&%s<=%f", variable.Data(), sub_Xmin, variable.Data(), sub_Xmax);

    // 将数据投影到子图直方图
    if (data == "1" || data == "semi") {
        data_ch->Project("sub_data_h", variable, sub_cut);
    }
    // 将信号MC投影到子图直方图
    if (sigmc == "1") {
        sigmc_ch->Project("sub_sigmc_h", variable, sub_cut);
    }
    // 将所有本底投影到子图的单个本底直方图 (关键修改点：不再按类型区分)
    topo_ch->Project("sub_topo_h_total", variable, sub_cut);

    // 创建子图的堆叠(THStack)并添加合并的本底
    THStack *sub_bkg_h = new THStack("sub_bkg_h", "Combined Background (Zoom)");
    sub_bkg_h->Add(sub_topo_h_total);

    // 对子图中的本底和信号MC进行与主图相同的缩放
    sub_topo_h_total->Scale(num_data / num_bkg );
    if (sigmc == "1") {
        sub_sigmc_h->Scale(topo_ch->GetEntries(cut) * 1.0 / bkg_scale / sigmc_ch->GetEntries(cut));
    }
    // --- 创建子图所需的直方图 (结束) ---

    // --- 在子图上绘图 (开始) ---
    sub_bkg_h->Draw("HIST");
    if (sigmc == "1") sub_sigmc_h->Draw("HIST, same");
    if (data == "1" || data == "semi") sub_data_h->Draw("elp, same");

    // 设置子图坐标轴标签大小
    sub_bkg_h->GetXaxis()->SetTitleSize(0.06);
    sub_bkg_h->GetXaxis()->SetLabelSize(0.06);
    sub_bkg_h->GetYaxis()->SetTitleSize(0.06);
    sub_bkg_h->GetYaxis()->SetLabelSize(0.06);
    // --- 在子图上绘图 (结束) ---

    // 切换到主画布，完成最终更新
    can->cd();
    can->Update();
    // ======================= 子图（小窗口）部分结束 =======================

    // 保存最终结果（包含主图和子图）
    can->SaveAs("image/gamma.png");
    can->SaveAs("image/gamma.pdf");

    cout << "\n\tDone! Plot with sub-pad saved as 'gamma_combined.png/pdf'." << endl;
}
