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

struct TOPO{
	int itopo[100];
	TString LG;
};
//sigmc,topo文件名，文件位置，变量名，单位，变量，范围，箭头，cut,topo类
void gammahalf_draw(){

	TString year            = "all";
	TString topo_file_name	= "init_topo*.root";  
	TString othe_file_name 	= "init_cut.root"; //data,sigmc
	double  X_axis[3]       = {100,0,0.2};//bins,Xmin,Xmax
	double  Y_axis[3]       = {0,0,40};//bool(1,0), Ymin,Ymax
	double  Arrow[4]        = {-999,-999,-999,-999};//x1,x2,y1,y2 // -999=nothing
	TString sigmc           = "0";//1
	TString data            = "1";//0,semi,1
	TString variable        = "gamma_OthEg_half";//gamma_OthEg,gamma_OthEg_half,gamma_tagEg;
        TString xTitle          = "E_{#gamma}^{other} half";
	//xTitle = variable;
        int    isGeV           	= 1; //0,1,2
	bool isLog		= 0;
	TString LG_position	= "L"; //L,R

	double bkg_scale	= 40.;
	if (data == "semi")	bkg_scale = 400.;

	//cut
	TCut cut = "";
//	    cut = cut && "M_recoilD<1.870 && M_recoilD>1.861";
//	    cut = cut && "STag_Chisq<6";

	TCut range_cut = Form("%s>=%f&&%s<=%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2]);
	cut = cut && range_cut;

	//---------------------------------------------------topo tag
	
	TString topo_tag = "iDcyTr";

	//itype: D0D0:1  D+D-:2  nonDD:3  RR1S:4  RR2S:5  qq:6  Bhabha:7  dimu:8  ditau:9  digamma:10
	//other: see topo output txt

	TOPO topo[] = {
	//  	  itopo  	LG    // itopo must end with -1
	//	{ {},           "" },
		{ {0,5,11,1,6,15,-1},	"D^{0}#rightarrowl^{+}#bar{#nu}_{l}K^{-}" },

   
	};

	//---------------------------------------------------------------------

	int N_type = sizeof(topo) / sizeof(topo[0]);
	cout << "\n\tNumber Of bkg type you set: "  << N_type << endl;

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

	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/D2KenvDtag/SelROOT";

	//TChain
	TChain *topo_ch = new TChain("STagMode199");
	topo_ch -> Add(Form("%s/incsmc/%s/%s",str_dir.Data(),year.Data(),topo_file_name.Data()));
//	topo_ch -> Add(Form("%s",topo_file_name.Data()));

	TChain *sigmc_ch = new TChain("STagMode199");
        if (sigmc == "1")	sigmc_ch -> Add(Form("%s/sigmc/%s/%s",str_dir.Data(),year.Data(),othe_file_name.Data()));

	TChain *data_ch = new TChain("STagMode199");
	if (data == "1")	data_ch -> Add(Form("%s/data/%s/%s",str_dir.Data(),year.Data(),othe_file_name.Data()));
	if (data == "semi")        data_ch -> Add(Form("%s/semidata/%s/%s",str_dir.Data(),year.Data(),othe_file_name.Data()));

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
	if (sigmc == "1")	sigmc_ch -> Project("sigmc_h",variable,cut);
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
		SelType[i] = "0";
		for (int j=0;j<100;j++){
			if (topo[i].itopo[j]<0)	break;
			SelType[i] = SelType[i] || Form("%s==%d",topo_tag.Data(),topo[i].itopo[j]);
		}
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
                topo_h[i] -> Scale(num_data/num_bkg/bkg_scale);
        }
        topo_h_else -> Scale(num_data/num_bkg/bkg_scale);
	if (sigmc == "1")	sigmc_h -> Scale(topo_ch -> GetEntries(cut)*1.0 / bkg_scale / sigmc_ch -> GetEntries(cut));//must *1.0

	cout << "\n\tFinish Scale" << endl;

	//Draw
	can     -> cd();
	bkg_h   -> Draw("HIST");
	if (sigmc == "1")	sigmc_h -> Draw("HIST,same");
	if (data == "1" || data == "semi")      	data_h  -> Draw("elp,same");
	if (isGeV==1){
                bkg_h   -> GetXaxis() -> SetTitle(Form("%s(GeV)",xTitle.Data()));
                bkg_h   -> GetYaxis() -> SetTitle(Form("Events / %.1fMeV",1000*(X_axis[2]-X_axis[1])/X_axis[0]));
        }
	else if (isGeV==2){
                bkg_h   -> GetXaxis() -> SetTitle(Form("%s(GeV^{2})",xTitle.Data()));
                bkg_h   -> GetYaxis() -> SetTitle(Form("Events / %.fMeV^{2}",1000000*(X_axis[2]-X_axis[1])/X_axis[0]));
	}
        else{
                bkg_h   -> GetXaxis() -> SetTitle(Form("%s",xTitle.Data()));
                bkg_h   -> GetYaxis() -> SetTitle(Form("Events / %.2f",(X_axis[2]-X_axis[1])/X_axis[0]));
        }
        bkg_h   -> GetYaxis() -> SetTitleOffset(1.2);

	int Max=0;
        if (data == "1" || data == "semi"){
        	if (data_h -> GetMaximum()>Max) Max = data_h -> GetMaximum();
        }
        if (bkg_h -> GetMaximum()>Max) Max = bkg_h -> GetMaximum();
        if (sigmc == "1" && sigmc_h -> GetMaximum()>Max) Max = sigmc_h -> GetMaximum();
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
                xy1 = new TArrow(Arrow[0],Max/4,Arrow[0],Max/2,0.015,"<");
                xy2 = new TArrow(Arrow[1],Max/4,Arrow[1],Max/2,0.015,"<");
        }
        if (isLog){
                xy1 = new TArrow(Arrow[0],Max/10,Arrow[0],Max/2,0.015,"<");
                xy2 = new TArrow(Arrow[1],Max/10,Arrow[1],Max/2,0.015,"<");
        }
	if (Arrow[2]!=-999 && Arrow[3]!=-999){
		xy1 = new TArrow(Arrow[0],Arrow[2],Arrow[0],Arrow[3],0.015,"<");
                xy2 = new TArrow(Arrow[1],Arrow[2],Arrow[1],Arrow[3],0.015,"<");
	}

        xy1 -> SetLineColor(kRed);
        xy1 -> SetLineWidth(3);
        xy2 -> SetLineColor(kRed);
        xy2 -> SetLineWidth(3);
	cout << "\n\tFinish Create TArrow" << endl;

	//legend
	int N_type_lg = N_type;
	if (num_else!=0)	N_type_lg++;
	if (sigmc == "1")	N_type_lg++;
	if (data  == "1")	N_type_lg++;
	TLegend *legend;
	if (LG_position=="L")	legend = new TLegend(0.20,0.89-N_type_lg*0.05,0.28,0.89); //y 0.45-0.89
	if (LG_position=="R")	legend = new TLegend(0.67,0.89-N_type_lg*0.05,0.75,0.89);
	//TLegend *legend = new TLegend(0.47,0.45,0.55,0.89);
	
	if (data  == "1")       legend -> AddEntry("data_h",Form("Data(%.0f)",num_data),"elp");
	if (data  == "semi")       legend -> AddEntry("data_h",Form("Semi Data(%.0f)",num_data),"elp");
	if (sigmc == "1")	legend -> AddEntry("sigmc_h","Signal MC","f");
	for (int i=0;i<N_type;i++){
                legend -> AddEntry(Form("topo_h_%d",i),Form("%s(%.0f)",topo[i].LG.Data(),num[i]),"f");
        }
        if (num_else!=0)	legend -> AddEntry("topo_h_else",Form("other bkg(%.0f)",num_else),"f");
	
	legend -> SetBorderSize(0);
        legend -> SetFillColor(0);
        legend -> SetTextSize(0.035);

        cout << "\n\tFinish Create TLegend" << endl;

	legend  -> Draw();
        xy1     -> Draw();
        xy2     -> Draw();

	//text
	TPaveText *pt;
	if (LG_position=="L")	pt = new TPaveText(0.63,0.7,0.63,0.9,"BRNDC");
        if (LG_position=="R")	pt = new TPaveText(0.25,0.7,0.25,0.9,"BRNDC");
        pt -> SetFillStyle(0);
        pt -> SetBorderSize(0);
        pt -> SetTextAlign(10);
        pt -> SetTextSize(0.04);
        pt -> SetTextColor(kRed);
        //if (fabs(Arrow[0]+999)>1&&fabs(Arrow[1]+999)>1){
        if (Arrow[0]!=-999 || Arrow[1]!=-999){
                //if (fabs(Arrow[1]-Arrow[0])<1e-5)
                if (Arrow[0]==Arrow[1])
                        pt -> AddText(Form("Arrow : %.1f",Arrow[0]));
		else if (Arrow[1]==-999)
                        pt -> AddText(Form("Arrow : %.1f",Arrow[0]));
		else if (Arrow[0]==-999)
                        pt -> AddText(Form("Arrow : %.1f",Arrow[1]));
		
                else    pt -> AddText(Form("Arrow : %.3f,%.3f",Arrow[0],Arrow[1]));
                pt -> Draw();
        }

        can -> Update();

        cout << "\n\tFinish Draw TArrow,TLegend,Text" << endl;

        TPad *subpad = new TPad("subpad", "subpad", 0.25, 0.2, 0.85, 0.7);
        subpad->SetFillColor(0);
        subpad->SetBorderMode(0);
        subpad->SetFrameFillStyle(0);
        subpad->SetFrameBorderMode(0);
        subpad->Draw();
        subpad->cd();

        double sub_Xmin = 0.02;
        double sub_Xmax = 0.2;

        TH1D *sub_data_h = new TH1D("sub_data_h", "", 50, sub_Xmin, sub_Xmax);
        TH1D *sub_sigmc_h = new TH1D("sub_sigmc_h", "", 50, sub_Xmin, sub_Xmax);
        TH1D *sub_topo_h[100];
        for (int i=0;i<N_type;i++){
                sub_topo_h[i] = new TH1D(Form("sub_topo_h_%d",i), "", 50, sub_Xmin, sub_Xmax);
                sub_topo_h[i] -> SetLineColor(topo_h[i]->GetLineColor());
                sub_topo_h[i] -> SetFillColor(topo_h[i]->GetFillColor());
                sub_topo_h[i] -> SetLineWidth(0);
        }
        TH1D *sub_topo_h_else = new TH1D("sub_topo_h_else", "", 50, sub_Xmin, sub_Xmax);
        sub_topo_h_else -> SetLineColor(topo_h_else->GetLineColor());
        sub_topo_h_else -> SetFillColor(topo_h_else->GetFillColor());
        sub_topo_h_else -> SetLineWidth(0);

        TCut sub_cut = cut && Form("%s>=%f&&%s<=%f", variable.Data(), sub_Xmin, variable.Data(), sub_Xmax);
        if (data == "1" || data == "semi"){
                data_ch -> Project("sub_data_h", variable, sub_cut);
        }

        if (sigmc == "1"){
                sigmc_ch -> Project("sub_sigmc_h", variable, sub_cut);
                sub_sigmc_h -> SetLineColor(1);
                sub_sigmc_h -> SetLineWidth(1);
                sub_sigmc_h -> SetFillStyle(3344);
                sub_sigmc_h -> SetFillColor(1);
        }

        for (int i=0;i<N_type;i++){
                topo_ch -> Project(Form("sub_topo_h_%d",i), variable, SelType[i]&&sub_cut);
        }
        topo_ch -> Project("sub_topo_h_else", variable, SelType_else&&sub_cut);


        THStack *sub_bkg_h = new THStack();
        if (num_else!=0) sub_bkg_h -> Add(sub_topo_h_else);
        for (int i=N_type-1;i>=0;i--){
                sub_bkg_h -> Add(sub_topo_h[i]);
        }

        for (int i=0;i<N_type;i++){
               sub_topo_h[i] -> Scale(num_data/num_bkg/bkg_scale);
        }
        sub_topo_h_else -> Scale(num_data/num_bkg/bkg_scale);
        if (sigmc == "1")       sub_sigmc_h -> Scale(topo_ch -> GetEntries(cut)*1.0 / bkg_scale / sigmc_ch -> GetEntries(cut));

        sub_bkg_h -> Draw("HIST");

        int Max_sub=0;
        if (data == "1" || data == "semi"){
                if (sub_data_h -> GetMaximum()>Max_sub) Max_sub = sub_data_h -> GetMaximum();
        }
        if (sub_bkg_h -> GetMaximum()>Max) Max_sub = sub_bkg_h -> GetMaximum();
        if (sigmc == "1" && sub_sigmc_h -> GetMaximum()>Max_sub) Max_sub =sub_sigmc_h -> GetMaximum();
        sub_bkg_h -> SetMaximum(1.1*Max_sub);
        if (sigmc == "1") sub_sigmc_h -> Draw("HIST,same");
        if (data == "1" || data == "semi") sub_data_h -> Draw("elp,same");

        sub_bkg_h -> GetXaxis() -> SetTitleSize(0.06);
        sub_bkg_h -> GetXaxis() -> SetLabelSize(0.06);
        sub_bkg_h -> GetYaxis() -> SetTitleSize(0.06);
        sub_bkg_h -> GetYaxis() -> SetLabelSize(0.06);

       TPaveText *pt_sub;
        pt_sub = new TPaveText(0.63,0.7,0.63,0.9,"BRNDC");
        pt_sub -> SetFillStyle(0);
        pt_sub -> SetBorderSize(0);
        pt_sub -> SetTextAlign(10);
        pt_sub -> SetTextSize(0.06);
        pt_sub -> SetTextColor(kBlack);

        pt_sub -> AddText("range:0.02,0.2");
                pt_sub -> Draw();



        can->cd();
        can -> Update();



	//can -> SaveAs(Form("image/%s_%s.pdf",topo_tag.Data(),variable.Data()));
	//can -> SaveAs(Form("image/%s_%s.png",topo_tag.Data(),variable.Data()));
	can -> SaveAs("image/gammahalf.png");
        can -> SaveAs("image/gammahalf.pdf");


        cout << "\n\tFinish!!!" << endl;
	

}

