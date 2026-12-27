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
		cut = cut && "myProton_Charge<0||gamma_OthEg<0.1";
		cut = cut && "miss_costheta_VF1>-0.8&&miss_costheta_VF1<0.8";
		cut = cut && "STag_Chisq<6";
	//	cut = cut && "M_recoilD_VF1<1.870 && M_recoilD_VF1>1.861";
        return cut;
}

void scan_M_recoilD(int mode = 199){
	TString 	Ana = "D2antiLambda";
	TString         year = "all";	
	TString		variable = "M_recoilD_VF1";
	TString 	x_title = "M^{recoilD}_{ST-D^{0}} (GeV)";
	TString         y_title = "M^{recoilD}_{ST-D^{0}} (GeV)";

	//const int 	n = 45;
	//double		begin = 0.1;
	//double 		step = 0.02;
	const int       n1 = 14;
        const int       n2 = 14;
        double          begin1 = 1.866;
        double          begin2 = 1.852;
        double          step = 0.001;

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
        can     -> SetRightMargin(0.2);
        can     -> SetBottomMargin(0.18);
        can     -> SetLogy(0);//1,0
	setStyle();


	cout << "\n\tFinish Set Style and Canvas" << endl;

	//Add Root To Chain And Copy Tree
	TString str_dir = Form("/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/%s/SelROOT",Ana.Data());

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
	double S[n1][n2] = {}, B[n1][n2] = {};
	double x1[n1] = {0}, x2[n2] = {0}, FOM[n1][n2] = {};
	double opt1 = -999, opt2 = -999,FOM_max = 0, FOM_min = 999;
	double opt1_temp = begin1, opt2_temp = begin2;
	cout << "\n\t--------------------------" << endl;
	for (int i1=0;i1<n1;i1++){
		x1[i1] = opt1_temp;
		opt2_temp = begin2;
		for (int i2=0;i2<n2;i2++){
			x2[i2] = opt2_temp;
			S[i1][i2] = 1. / gen_MC * (sigmc_ch->GetEntries(Form("(%s<%f)&&(%s>%f)&&(%s)",variable.Data(),opt1_temp,variable.Data(),opt2_temp,cut.Data())));
			B[i1][i2] = 1. / bkg_times * (bkgmc_ch->GetEntries(Form("(%s<%f)&&(%s>%f)&&(%s)",variable.Data(),opt1_temp,variable.Data(),opt2_temp,cut.Data())));
			FOM[i1][i2] = S[i1][i2] / (1.5 + sqrt(B[i1][i2]));
			if (FOM[i1][i2] > FOM_max){
                                FOM_max = FOM[i1][i2];
                                opt1 = opt1_temp;
                                opt2 = opt2_temp;
                        }

			opt2_temp += step;
			cout << "\t" <<  x1[i1] << "," << x2[i2] << " : " <<FOM[i1][i2] << endl;
		}

		opt1_temp += step;
	}
	cout << "\n\tcut optimization : " << opt1 << "," << opt2 << endl;
	cout << "\t--------------------------" << endl;

	//TGraph2D
	TGraph2D *opt_g = new TGraph2D();
        int k = 0;
        for (int i1=0;i1<n1;i1++){
                for (int i2=0;i2<n2;i2++){
                        opt_g -> SetPoint(k,x1[i1],x2[i2],FOM[i1][i2]);
                        k++;
                }
        }
	gStyle->SetPalette(57);//1
	opt_g -> SetTitle(Form(";%s;%s;FOM",x_title.Data(),y_title.Data()));
	opt_g -> Draw("colz");//surf1,CONT,colz

	can     -> Update();
        opt_g -> GetXaxis() -> SetTitleOffset(1.2);
        opt_g -> GetYaxis() -> SetTitleOffset(1.2);
        opt_g -> GetZaxis() -> SetTitleOffset(1.2);

	cout << "\n\tFinish Create TGraph2D" << endl;
	
	//TArrow and TPaveText
	TArrow *xy1 = new TArrow(opt1,opt2,opt1,opt2,0.025,">");
        xy1 -> SetLineColor(kBlack);
        xy1 -> SetLineWidth(4);
        TArrow *xy2 = new TArrow(opt1,opt2,opt1,opt2,0.025,"<");
        xy2 -> SetLineColor(kBlack);
        xy2 -> SetLineWidth(4);

	TPaveText *pt = new TPaveText(0.2,0.7,0.2,0.9,"BRNDC");
        pt -> SetFillStyle(0);
        pt -> SetBorderSize(0);
        pt -> SetTextAlign(10);
        pt -> SetTextSize(0.04);
        pt -> SetTextColor(kBlack);
        pt -> AddText(Form("M^{recoil}_{ST-D^{0}} cut : [%.3f,%.3f]",opt2,opt1));

	xy1     -> Draw();
        xy2     -> Draw();
        pt      -> Draw();

        cout << "\n\tFinish Create TArrow and TPaveText" << endl;

        can     -> Update();

        can -> SaveAs("MrecoilDFOMscan.png");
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
