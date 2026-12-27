#include <string>
#include <vector>
#include <iostream>
#include <TMath.h>
#include <algorithm>
#include <TFile.h>
#include <TTree.h>
#include <TMath.h>
#include "TROOT.h"
#include "TFile.h"
#include "TTree.h"
#include "TBrowser.h"
#include "TH1F.h"
#include "TH2F.h"
#include "TGraph.h"
#include "TMath.h"
#include "TRandom.h"
#include "math.h"
#include "TCut.h"
#include "TStyle.h"
#include "TCanvas.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"

TString get_DecayMode(int mode);

TCut get_SignalCut(int mode){
        TCut cut = "";
        cut = cut && "myLambda_Chisq_VF1<100";
		cut = cut && "myLambda_Chisq_VF2<100";
        cut = cut && "myLambda_Mass_VF1<1.130&&myLambda_Mass_VF1>1.102";
        cut = cut && "myLambda_dlOdle>2";
		
        //cut = cut && "myProton_Charge>0";
		//cut = cut && "myProton_Charge<0||gamma_OthEg<0.1";
		cut = cut && "miss_costheta_VF1>-0.8&&miss_costheta_VF1<0.8";
		cut = cut && "STag_Chisq<6";
		cut = cut && "M_recoilD_VF1<1.870 && M_recoilD_VF1>1.861";
        return cut;
}

void scan_gamma_OthEg(int mode = 199){
	TString         year = "all";	
	TString		variable = "gamma_OthEg";
	TString 	x_title = "E_{oth.#gamma}^{total} (GeV)";

	const int 	n = 20;
	double		begin = 0.02;
	double 		step = 0.01;

	cout << "\n\tmode: " << mode << "\tyear: " << year.Data() << endl;

	TString cut = "1";
        cut = cut && get_SignalCut(mode);
        cout << "\n\tcut: " << cut << endl;
	
        double bkg_times = 40.;

	//Set Style and Canvas
        TCanvas *can = new TCanvas("can","can",800,600);
        can     -> SetFillColor(0);
        can     -> SetFrameFillColor(0);
        gStyle  -> SetPadColor(0);
        gStyle  -> SetCanvasColor(0);
        gStyle  -> SetOptStat(0);
        can     -> SetLeftMargin(0.16);
        can     -> SetTopMargin(0.1);
        can     -> SetRightMargin(0.1);
        can     -> SetBottomMargin(0.18);
        can     -> SetLogy(0);//1,0
	setStyle();


	cout << "\n\tFinish Set Style and Canvas" << endl;

	//Add Root To Chain And Copy Tree
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/SelROOT/";

	TChain *sigmc_ch = new TChain(Form("STagMode%d",mode));
	sigmc_ch -> Add(Form("%s/sigmc/%s/init_cut.root",str_dir.Data(),year.Data()));
	TChain *bkgmc_ch = new TChain(Form("STagMode%d",mode));
        bkgmc_ch -> Add(Form("%s/bkg/%s/init_cut.root",str_dir.Data(),year.Data()));

	//Signal MC gen
	double lumi_data_1011 = 2931.8;
        double lumi_data_2224 = 17343;
        double gen_1011 = 500000;
        double gen_2224 = 1500000;
        double gen_all = gen_2224*lumi_data_1011/lumi_data_2224 + gen_2224;
        double gen_MC = -1;

        if (year == "10-11")    gen_MC = gen_1011;
        if (year == "22-24")    gen_MC = gen_2224;
        if (year == "all")    gen_MC = gen_all;

	//FOM
	double S[n] = {0}, B[n] = {0};
	double x[n] = {0}, FOM[n] = {0};
	double opt = -999, FOM_max = 0, FOM_min = 999;
	double opt_temp = begin;
	cout << "\n\t--------------------------" << endl;
	for (int i=0;i<n;i++){
		x[i] = opt_temp;
		S[i] = 1. / gen_MC * (sigmc_ch->GetEntries(Form("(%s<%f)&&(%s)",variable.Data(),opt_temp,cut.Data())));
		B[i] = 1. / bkg_times * (bkgmc_ch->GetEntries(Form("(%s<%f)&&(%s)",variable.Data(),opt_temp,cut.Data())));
		FOM[i] = S[i] / (1.5 + sqrt(B[i]));
		if (FOM[i] > FOM_max){
			FOM_max = FOM[i];
			opt = opt_temp;
		}
		if (FOM[i] < FOM_min){
                        FOM_min = FOM[i];
                }
		opt_temp += step;
		cout << "\t" << variable << "<" << x[i] << " : " <<FOM[i] << endl;
	}
	cout << "\n\tcut optimization : " << opt << endl;
	cout << "\t--------------------------" << endl;

	//TGraph
	TGraph *opt_g = new TGraph(n,x,FOM);
	opt_g -> SetName("opt_g");
	//opt_g -> SetLineColor(2);
	opt_g -> SetLineWidth(2);
        //opt_g -> GetXaxis() -> SetTitle(Form("%s",variable.Data()));
        opt_g -> GetXaxis() -> SetTitle(Form("%s",x_title.Data()));
	opt_g -> GetYaxis() -> SetTitle(Form("FOM"));
	opt_g -> GetYaxis() -> SetTitleOffset(1.2);
	opt_g -> GetYaxis() -> SetMaxDigits(3);
	opt_g -> SetMarkerColor(4);
        opt_g -> SetMarkerStyle(20);
        opt_g -> SetMarkerSize(1);
        opt_g -> SetMarkerColor(kBlack);
        //opt_g -> SetMinimum(0);
        cout << "\n\tFinish Create TGraph" << endl;

	//TArrow
	TArrow *xy1 = new TArrow(opt,FOM_min,opt,FOM_max-0.1*(FOM_max-FOM_min),0.025,">");
	xy1 -> SetLineColor(kBlue);
        xy1 -> SetLineWidth(4);

	TPaveText *pt = new TPaveText(0.2,0.7,0.2,0.9,"BRNDC");
	pt -> SetFillStyle(0);
        pt -> SetBorderSize(0);
        pt -> SetTextAlign(10);
        pt -> SetTextSize(0.04);
	pt -> SetTextColor(kBlue);
	//pt -> AddText(get_DecayMode(mode));
	pt -> AddText(Form("arrow : %.2f",opt));

	cout << "\n\tFinish Create TArrow and TPaveText" << endl;

	opt_g   -> Draw("APL");
	xy1     -> Draw();
	pt      -> Draw();
	
	can     -> Update();
	can -> SaveAs("gammaFOMscan.png");
	can -> SaveAs(Form("image/FOM_%s.png",variable.Data()));
	can -> SaveAs(Form("image/FOM_%s.pdf",variable.Data()));

	

}

TString get_DecayMode(int mode){
        TString Par = "";
        if (mode==0)
                Par = "D^{0}#rightarrowK^{-}#pi^{+}";
        if (mode==1)
                Par = "D^{0}#rightarrowK^{-}#pi^{+}#pi^{0}";
        if (mode==3)
                Par = "D^{0}#rightarrowK^{-}#pi^{+}#pi^{+}#pi^{-}";
        if (mode==200)
                Par = "D^{+}#rightarrowK^{-}#pi^{+}#pi^{+}";
        if (mode==201)
                Par = "D^{+}#rightarrowK^{-}#pi^{+}#pi^{+}#pi^{0}";
        if (mode==202)
                Par = "D^{+}#rightarrowK_{S}#pi^{+}";
        if (mode==203)
                Par = "D^{+}#rightarrowK_{S}#pi^{+}#pi^{0}";
        if (mode==204)
                Par = "D^{+}#rightarrowK_{S}#pi^{+}#pi^{+}#pi^{-}";
        if (mode==205)
                Par = "D^{+}#rightarrowK^{+}K^{-}#pi^{+}";

        return Par;
}
