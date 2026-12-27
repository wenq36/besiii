#include <string>
#include <vector>
#include <iostream>
#include <TMath.h>
#include <algorithm>
#include <TFile.h>
#include <TTree.h>
#include <TMath.h>
#include "TCut.h"
#include "TStyle.h"
#include "TCanvas.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"

TString get_LG(int itype);
//单位，坐标范围，文件名，变量名，变量，cut
void test_arrow(){

	TString mode            = "199";
	TString year            = "all";
	TString file_name 	= "init_cut.root";
	double  X_axis[3]       = {100,-30,80};//bins,Xmin,Xmax
	double  Y_axis[3]       = {0,0,15};//bool(1,0), Ymin,Ymax
	double  Arrow1[4]        = {2,2,0,10};//x1,x2,y1,y2
        double  Arrow2[4]        = {10,10,0,10};//x1,x2,y1,y2

	TString data            = "0"; //0,semi,1
	TString variable        = "myLambda_dlOdle";
        TString xTitle          = "#Lambda_{dl/dle}";
	//xTitle = variable;
        int    isGeV           = 0; //0,1,2
	bool isLog		= 0;

	double bkg_scale	= 40.;
	if (data == "semi")	bkg_scale        = 400.;

	TCut cut = "";
	cut = cut && "myLambda_Chisq_VF1<100";
	cut = cut && "myLambda_Chisq_VF2<100";
	cut = cut && "myLambda_Mass_VF1<1.130&&myLambda_Mass_VF1>1.102";
    //    cut = cut && "myLambda_dlOdle>2";
		
        //cut = cut && "myProton_Charge>0";
	//	cut = cut && "myProton_Charge<0||gamma_OthEg<0.1";
	//	cut = cut && "miss_costheta_VF1>-0.8&&miss_costheta_VF1<0.8";
	//	cut = cut && "STag_Chisq<7";
	//	cut = cut && "M_recoilD_VF1<1.870 && M_recoilD_VF1>1.861";
      
	TCut range_cut = Form("%s>=%f&&%s<=%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2]);
	cut = cut && range_cut;

	//itype: D0D0:1  D+D-:2  nonDD:3  RR1S:4  RR2S:5  qq:6  Bhabha:7  dimu:8  ditau:9  digamma:10
	int itype[] = {1,2,3,4,5,6,9};
	//int itype[] = {1,6,2,5};

	int N_type = sizeof(itype) / sizeof(itype[0]);
	cout << "\n\tNumber Of bkg type you set: "  << N_type << endl;

	//LG
	TString LG[100];
	for (int i=0;i<N_type;i++){
		LG[i] = get_LG(itype[i]);
	}

	//Set Style and Canvas
	TCanvas *can = new TCanvas("can","can",800,600);
        can     -> SetFillColor(0);
        can     -> SetFrameFillColor(0);
        can     -> SetLeftMargin(0.16);
        can     -> SetTopMargin(0.1);
        can     -> SetRightMargin(0.1);
        can     -> SetBottomMargin(0.18);
        can     -> SetLogy(isLog);//1,0
        setStyle();

	cout << "\n\tFinish Set Style and Canvas" << endl;

	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/D2antiLambda/SelROOT/";

	//TChain
	TChain *topo_ch = new TChain(Form("STagMode%s",mode.Data()));
	topo_ch -> Add(Form("%s/bkg/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));

	TChain *sigmc_ch = new TChain(Form("STagMode%s",mode.Data()));
        sigmc_ch -> Add(Form("%s/sigmc/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));

	TChain *data_ch = new TChain(Form("STagMode%s",mode.Data()));
	if (data == "1")	data_ch -> Add(Form("%s/data/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));
	if (data == "semi")        data_ch -> Add(Form("%s/semidata/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));

	cout << "\n\tFinish Add Root To Chain" << endl;

	//TH1D
	TH1D *topo_h[100];
	for (int i=0;i<N_type;i++){
                topo_h[i] = new TH1D(Form("topo_h_%d",i),"", X_axis[0], X_axis[1], X_axis[2]);
                if (i>=7){
                        topo_h[i] -> SetLineColor(i+4);//11-
                        topo_h[i] -> SetFillColor(i+4);
                }
                else {
                        topo_h[i] -> SetLineColor(i+3);//3-9
                        topo_h[i] -> SetFillColor(i+3);
                }
                topo_h[i] -> SetLineWidth(0);
        }
	TH1D * topo_h_else = new TH1D("topo_h_else","", X_axis[0], X_axis[1], X_axis[2]);
        topo_h_else -> SetLineColor(49);
	topo_h_else -> SetFillColor(49);
        topo_h_else -> SetLineWidth(0);

	TH1D *sigmc_h=new TH1D("sigmc_h","", X_axis[0], X_axis[1], X_axis[2]);
	sigmc_h  -> SetLineColor(1);
	sigmc_h  -> SetLineWidth(1);
	sigmc_h  -> SetFillStyle(3344);
	sigmc_h  -> SetFillColor(1);
	sigmc_ch -> Project("sigmc_h",variable,cut);
	if (Y_axis[0] == 1){
                sigmc_h -> SetMinimum(Y_axis[1]);
                sigmc_h -> SetMaximum(Y_axis[2]);
        }

	TH1D *data_h=new TH1D("data_h","", X_axis[0], X_axis[1], X_axis[2]);
        data_h  -> SetLineColor(kBlack);
        data_h  -> SetLineWidth(3);
	if (Y_axis[0] == 1){
        	data_h -> SetMinimum(Y_axis[1]);
        	data_h -> SetMaximum(Y_axis[2]);
        }
	double num_data = 0;
	if (data == "1" || data == "semi"){
                data_ch -> Project("data_h",variable,cut);
                num_data = data_ch -> GetEntries(cut);
        }

	//SelType
	TCut SelType[100];
	for (int i=0; i<N_type;i++){
		SelType[i] = Form("itype==%d",itype[i]);
	}
	TCut SelType_else;
	for (int i=0;i<N_type;i++){
                SelType_else = SelType_else && (!SelType[i]);
        }

	double num[100];
        double num_bkg = 0;
	for (int i=0;i<N_type;i++){
                num[i] = topo_ch -> GetEntries(SelType[i]&&cut)*1.0 / bkg_scale;
                num_bkg += num[i];
                topo_ch -> Project(Form("topo_h_%d",i),variable,SelType[i]&&cut);
        }
        double num_else = topo_ch -> GetEntries(SelType_else&&cut)*1.0 / bkg_scale;
        num_bkg += num_else;
        topo_ch -> Project("topo_h_else",variable,SelType_else&&cut);

        cout << "\n\tFinish Project TChain to TH1D And Get Num" << endl;

	//THStack
	THStack *bkg_h = new THStack();
        if (num_else!=0)	bkg_h -> Add(topo_h_else);
        for (int i=N_type-1;i>=0;i--){
                bkg_h -> Add(topo_h[i]);
        }
	cout << "\n\tFinish Create THStack" << endl;

	//scale
	for (int i=0;i<N_type;i++){
		topo_h[i] -> Scale(1./bkg_scale);
	}
	topo_h_else -> Scale(1./bkg_scale);
	sigmc_h -> Scale(topo_ch -> GetEntries(cut)*1.0 / bkg_scale / sigmc_ch -> GetEntries(cut));//must *1.0

	cout << "\n\tFinish Scale" << endl;

	//Draw
	can     -> cd();
	bkg_h   -> Draw("HIST");
	sigmc_h -> Draw("HIST,same");
	if (data == "1" || data == "semi")      data_h  -> Draw("elp,same");
	if (isGeV==1){
                bkg_h   -> GetXaxis() -> SetTitle(Form("%s(GeV)",xTitle.Data()));
                bkg_h   -> GetYaxis() -> SetTitle(Form("Events / %.fMeV",1000*(X_axis[2]-X_axis[1])/X_axis[0]));
        }
	else if (isGeV==2){
                bkg_h   -> GetXaxis() -> SetTitle(Form("%s(GeV^{2})",xTitle.Data()));
                bkg_h   -> GetYaxis() -> SetTitle(Form("Events / %.fMeV^{2}",1000*(X_axis[2]-X_axis[1])/X_axis[0]));
	}
        else{
                bkg_h   -> GetXaxis() -> SetTitle(Form("%s",xTitle.Data()));
                bkg_h   -> GetYaxis() -> SetTitle(Form("Events / %.2f",(X_axis[2]-X_axis[1])/X_axis[0]));
        }
        bkg_h   -> GetYaxis() -> SetTitleOffset(1.2);
	bkg_h -> GetYaxis() -> SetMaxDigits(4);

	int Max=0;
        if (data == "1" || data == "semi"){
        	if (data_h -> GetMaximum()>Max) Max = data_h -> GetMaximum();
        }
        if (bkg_h -> GetMaximum()>Max) Max = bkg_h -> GetMaximum();
        if (sigmc_h -> GetMaximum()>Max) Max = sigmc_h -> GetMaximum();
        bkg_h -> SetMaximum(1.1*Max);
	if (isLog){	 
		bkg_h -> SetMinimum(0.5);
		bkg_h -> SetMaximum(10*Max);
	}
	

	if (Y_axis[0] == 1){
                bkg_h -> SetMinimum(Y_axis[1]);
                bkg_h -> SetMaximum(Y_axis[2]);
        }

	//TArrow
	if (Y_axis[0] == 1){
                Max = Y_axis[2];
        }
	TArrow *xy1;
        TArrow *xy2;
        if (!isLog){
                xy1 = new TArrow(Arrow1[0],Max/4,Arrow1[0],Max/2,0.015,"<");
                xy2 = new TArrow(Arrow1[1],Max/4,Arrow1[1],Max/2,0.015,"<");
        }
        if (isLog){
                xy1 = new TArrow(Arrow1[0],Max/10,Arrow1[0],Max/2,0.015,"<");
                xy2 = new TArrow(Arrow1[1],Max/10,Arrow1[1],Max/2,0.015,"<");
        }
        xy1 -> SetLineColor(kRed);
        xy1 -> SetLineWidth(3);
        xy2 -> SetLineColor(kRed);
        xy2 -> SetLineWidth(3);

        TArrow *yy1;
        TArrow *yy2;
        if (!isLog){
                yy1 = new TArrow(Arrow2[0],Max/4,Arrow2[0],Max/2,0.015,"<");
                yy2 = new TArrow(Arrow2[1],Max/4,Arrow2[1],Max/2,0.015,"<");
        }
        if (isLog){
                yy1 = new TArrow(Arrow2[0],Max/10,Arrow2[0],Max/2,0.015,"<");
                yy2 = new TArrow(Arrow2[1],Max/10,Arrow2[1],Max/2,0.015,"<");
        }
        yy1 -> SetLineColor(kRed);
        yy1 -> SetLineWidth(3);
        yy2 -> SetLineColor(kRed);
        yy2 -> SetLineWidth(3);

	cout << "\n\tFinish Create TArrow" << endl;

	//legend
	//TLegend *legend = new TLegend(0.17,0.45,0.25,0.89);
	//TLegend *legend = new TLegend(0.47,0.45,0.55,0.89);
	TLegend *legend = new TLegend(0.67,0.45,0.75,0.89);
	if (data  == "1")       legend -> AddEntry("data_h",Form("Data(%.0f)",num_data),"elp");
	if (data == "semi")	legend -> AddEntry("data_h",Form("Semi Data(%.0f)",num_data),"elp");
	legend -> AddEntry("sigmc_h","Signal MC","f");
	for (int i=0;i<N_type;i++){
                legend -> AddEntry(Form("topo_h_%d",i),Form("%s(%.0f)",LG[i].Data(),num[i]),"f");
        }
        if (num_else!=0)	legend -> AddEntry("topo_h_else",Form("other bkg(%.0f)",num_else),"f");
	
	legend -> SetBorderSize(0);
        legend -> SetFillColor(0);
        legend -> SetTextSize(0.035);

        cout << "\n\tFinish Create TLegend" << endl;

	legend  -> Draw();
        xy1     -> Draw();
        xy2     -> Draw();
        yy1     -> Draw();
        yy2     -> Draw();


	//TPaveText *pt = new TPaveText(0.65,0.7,0.65,0.9,"BRNDC");
        TPaveText *pt = new TPaveText(0.25,0.7,0.25,0.9,"BRNDC");
        pt -> SetFillStyle(0);
        pt -> SetBorderSize(0);
        pt -> SetTextAlign(10);
        pt -> SetTextSize(0.04);
        pt -> SetTextColor(kRed);
        if (fabs(Arrow2[0]+999)>1&&fabs(Arrow2[1]+999)>1){
                if (fabs(Arrow2[1]-Arrow2[0])<1e-5)
                        pt -> AddText(Form("Arrow : %.2f,%.2f",Arrow1[0],Arrow2[0]));
                else    pt -> AddText(Form("Arrow : %.3f,%.3f",Arrow2[0],Arrow2[1]));
                pt -> Draw();
        }

        else if (fabs(Arrow1[0]+999)>1&&fabs(Arrow1[1]+999)>1){
                if (fabs(Arrow1[1]-Arrow1[0])<1e-5)
                        pt -> AddText(Form("Arrow : %.2f",Arrow1[0]));
                else    pt -> AddText(Form("Arrow : %.3f,%.3f",Arrow1[0],Arrow1[1]));
                pt -> Draw();
        }

        can -> Update();

        cout << "\n\tFinish Draw TArrow,TLegend,Text" << endl;

	can -> SaveAs("arrow.png");

        cout << "\n\tFinish!!!" << endl;
	

}

TString get_LG(int itype){
	TString LG = "";
	if (itype==1)	LG = "D0D0";
	if (itype==2)   LG = "D+D-";
	if (itype==3)   LG = "nonDD";
	if (itype==4)   LG = "RR1S";
	if (itype==5)   LG = "RR2S";
	if (itype==6)   LG = "qq";
	if (itype==7)   LG = "Bhabha";
	if (itype==8)   LG = "dimu";
	if (itype==9)   LG = "ditau";
	if (itype==10)  LG = "digamma";

	return LG;
}
