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

/*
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
}*/

void plot_MbcrecoilD(int mode = 199){
	TString 	Ana = "scanmasspoints";
	TString         year = "all";	
	TString		variable1 = "M_recoilD_VF1";
    TString		variable2 = "STag_mBC";
	TString 	x_title = "M^{recoilD}_{ST-D^{0}} (GeV)";
	TString         y_title = "STag_{mBC} (GeV)";

	//const int 	n = 45;
	//double		begin = 0.1;
	//double 		step = 0.02;
	const int       n1 = 30;
    const int       n2 = 14;
        double          begin1 = 1.85;
        double          begin2 = 1.859;
        double          step = 0.001;

	cout << "\n\tmode: " << mode << "\tyear: " << year.Data() << endl;

//	TString cut = "1";
  //      cut = cut && get_SignalCut(mode);
 //       cout << "\n\tcut: " << cut << endl;
	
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
	TString str_dir = Form("/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/%s/SelROOT",Ana.Data());

	TChain *bkgmc_ch = new TChain(Form("STagMode%d",mode));
        bkgmc_ch -> Add(Form("%s/bkg/%s/init_cut.root",str_dir.Data(),year.Data()));

	//FOM
	double M[n1] = {0}, R[n2] = {0}, NUM[n1][n2] = {};
//	double opt1 = -999, opt2 = -999,NUM_max = 0, NUM_min = 999;
	double opt1_temp = begin1, opt2_temp = begin2;
	cout << "\n\t--------------------------" << endl;
	for (int i1=0;i1<n1;i1++){
		M[i1] = opt1_temp;
		opt2_temp = begin2;
		for (int i2=0;i2<n2;i2++){
			R[i2] = opt2_temp;
//nocut
			NUM[i1][i2] = 1. / bkg_times * (bkgmc_ch->GetEntries(Form("(%s<%f)&&(%s>%f)",variable1.Data(),opt1_temp,variable2.Data(),opt2_temp)));
//  for cut
//  NUM[i1][i2] = 1. / bkg_times * (bkgmc_ch->GetEntries(Form("(%s<%f)&&(%s>%f)&&(%s)",variable1.Data(),opt1_temp,variable2.Data(),opt2_temp,cut.Data())));

/*			if (FOM[i1][i2] > FOM_max){
                                FOM_max = FOM[i1][i2];
                                opt1 = opt1_temp;
                                opt2 = opt2_temp;
                        }*/
			opt2_temp += step;
			cout << "\tmBC:" <<  M[i1] << ",recoilD:" << R[i2] << " ,num: " <<NUM[i1][i2] << endl;
		}

		opt1_temp += step;
	}

	//TGraph2D
	TGraph2D *opt_g = new TGraph2D();
        int k = 0;
        for (int i1=0;i1<n1;i1++){
                for (int i2=0;i2<n2;i2++){
                        opt_g -> SetPoint(k,M[i1],R[i2],NUM[i1][i2]);
                        k++;
                }
        }
	gStyle->SetPalette(57);//1
	opt_g -> SetTitle(Form(";%s;%s;NUM",x_title.Data(),y_title.Data()));
	opt_g -> Draw("colz");//surf1,CONT,colz

	can     -> Update();
        opt_g -> GetXaxis() -> SetTitleOffset(1.2);
        opt_g -> GetYaxis() -> SetTitleOffset(1.2);
        opt_g -> GetZaxis() -> SetTitleOffset(1.2);

	cout << "\n\tFinish Create TGraph2D" << endl;
	
	//TArrow and TPaveText
/*	TArrow *xy1 = new TArrow(opt1,opt2,opt1,opt2,0.025,">");
        xy1 -> SetLineColor(kBlack);
        xy1 -> SetLineWidth(4);
        TArrow *xy2 = new TArrow(opt1,opt2,opt1,opt2,0.025,"<");
        xy2 -> SetLineColor(kBlack);
        xy2 -> SetLineWidth(4);
*/

	TPaveText *pt = new TPaveText(0.2,0.7,0.2,0.9,"BRNDC");
        pt -> SetFillStyle(0);
        pt -> SetBorderSize(0);
        pt -> SetTextAlign(10);
        pt -> SetTextSize(0.04);
        pt -> SetTextColor(kBlack);
 //       pt -> AddText(Form("M^{recoil}_{ST-D^{0}} cut : [%.3f,%.3f]",opt2,opt1));

//	xy1     -> Draw();
//        xy2     -> Draw();
        pt      -> Draw();

        cout << "\n\tFinish Create TArrow and TPaveText" << endl;

        can     -> Update();

        can -> SaveAs("mbc&recoilD.png");
        can -> SaveAs("image/mbc&recoilD.png");
        can -> SaveAs("image/mbc&recoilD.pdf");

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
