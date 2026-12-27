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

struct MYCUT{

	TString variable;
	TString xTitle;
    TCut cut;
	double X_axis[3];
	double Y_axis[3];
    int isGeV;
	bool isLog;

};

TString get_LG(int itype);

void draw(int mass = 0){

	TString mode            = "199";
	TString year            = "all";
	TString file_name 	    = "init_cut.root";
	TString data            = "semi"; //0,semi,1

	//prepare for output
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints";
	TString output_dir = Form("%s/Analysis/OptCut/draw/image/%d",str_dir.Data(),mass);
	system(Form("mkdir -p %s",output_dir.Data()));

	//double  X_axis[3]       = {100,-0.6,0.6};//bins,Xmin,Xmax
	//double  Y_axis[3]       = {0,0,800};//bool(1,0), Ymin,Ymax
	//TString variable        = "Mmiss2";
    //TString xTitle          = "M^{2}_{miss}";
	//xTitle = variable;
    //int    isGeV            = 2; //0,1,2
	//bool isLog		= 0;

	double bkg_scale	= 40.;
	if (data == "semi")	bkg_scale        = 400.;

	//myCUT
    vector<MYCUT> myCUT;
	myCUT.push_back({"myLambda_Chisq_VF1","#chi^{2}_{VF1}","myLambda_Chisq_VF1<100.0",{100,0,800},{0,0,800},0,0});
	myCUT.push_back({"myLambda_Chisq_VF2","#chi^{2}_{VF2}","myLambda_Chisq_VF2<100.0",{100,0,800},{0,0,800},0,0});
	myCUT.push_back({"myLambda_Mass_VF1","M_{p#pi}","myLambda_Mass_VF1>1.102&&myLambda_Mass_VF1<1.130",{100,1.09,1.14},{0,0,800},1,0});
	myCUT.push_back({"myLambda_dlOdle","#Lambda_{dl/dle}","myLambda_dlOdle>2.0",{100,-30,80},{0,0,800},0,0});
	myCUT.push_back({"gamma_OthEg","E_{#gamma proton}^{oth}","myProton_Charge<0||gamma_OthEg<0.1",{100,0,2},{0,0,800},1,0});
//	myCUT.push_back({"miss_costheta_VF1","cos#theta_{miss}","miss_costheta_VF1>-0.8&&miss_costheta_VF1<0.8",{100,-1,1},{1,0,125},0,0});
	myCUT.push_back({"STag_Chisq","#chi^{2}_{ST}","STag_Chisq<6",{100,0,100},{0,0,800},0,0});
	myCUT.push_back({"M_recoilD_VF1","M^{recoil}_{ST-D^{0}}","M_recoilD_VF1<1.870 && M_recoilD_VF1>1.861",{100,1.84,1.89},{0,0,800},1,0});

	myCUT.push_back({"Mmiss2_VF1","M^{2}_{miss}","",{100,-0.1,0.6},{0,0,800},2,0});
	//myCUT.push_back({varible, xTitle, Tcut, X_axis[3] = {bins,Xmin,Xmax}, Y_axis[3] = {bool(1,0),Ymin,Ymax}, isGeV, isLog});

	const int Ncut = myCUT.size();

    TCut cut_temp[Ncut];
	for (int i = 0; i < Ncut; i++){
		if (i == 0)    cut_temp[i] = myCUT[i].cut;
		else	cut_temp[i] = cut_temp[i-1] && myCUT[i].cut;
	}

	TCut mass_cut = Form("Mass_Chi == %d", mass);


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

	//TChain
	TChain *topo_ch = new TChain(Form("STagMode%s",mode.Data()));
	topo_ch -> Add(Form("%s/SelROOT/bkg/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));

	TChain *sigmc_ch = new TChain(Form("STagMode%s",mode.Data()));
		sigmc_ch -> Add(Form("%s/SelROOT/sigmc/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));

	TChain *data_ch = new TChain(Form("STagMode%s",mode.Data()));
	if (data == "1")	data_ch -> Add(Form("%s/SelROOT/data/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));
	if (data == "semi")        data_ch -> Add(Form("%s/SelROOT/semidata/%s/%s",str_dir.Data(),year.Data(),file_name.Data()));

	cout << "\n\tFinish Add Root To Chain" << endl;

//==========================================================================================================
//==========================================================================================================

    for(int ii = 0; ii < Ncut; ii++){
		

	//arrow set
     double  Arrow[4]        = {-999,-999,-999,-999};
     double  Arrow2[4]        = {-999,-999,-999,-999};

         if (ii == 2){
         Arrow[0] = 1.102, Arrow[1] = 1.102, Arrow[2] = 10, Arrow[3] = 100;
         Arrow2[0] = 1.130, Arrow2[1] = 1.130, Arrow2[2] = 10, Arrow2[3] = 100;}

	 else if (ii == 3)
	 Arrow[0] = 2, Arrow[1] = 2, Arrow[2] = 0, Arrow[3] = 10;

         else if (ii == 4)
         Arrow[0] = 0.1, Arrow[1] = 0.1, Arrow[2] = 20, Arrow[3] = 100;

 else if (ii == 5)
	 Arrow[0] = 6, Arrow[1] = 6, Arrow[2] = 300, Arrow[3] = 600;

         else if (ii == 6){
         Arrow[0] = 1.861, Arrow[1] = 1.861, Arrow[2] = 1, Arrow[3] = 5;
         Arrow2[0] = 1.870, Arrow2[1] = 1.870, Arrow2[2] = 1, Arrow2[3] = 5;}



 else
	 Arrow[0] = -999, Arrow[1] = -999, Arrow[2] = -999, Arrow[3] = -999;




		//parameter setting
		double X_axis[3];
		double Y_axis[3];
		for (int j = 0; j < 3; j++) {
			X_axis[j] = myCUT[ii].X_axis[j];
			Y_axis[j] = myCUT[ii].Y_axis[j];
		}
		TString variable = myCUT[ii].variable;
		TString xTitle   = myCUT[ii].xTitle;
		int  isGeV       = myCUT[ii].isGeV;
		bool isLog		 = myCUT[ii].isLog;

		TCut cut = "";//for other, no mass_cut
		TCut cut_sig = "";//only for sigmc

		//copy cut
		if(ii == 0){
			cut = "";
		}
		else{
			cut = cut_temp[ii-1];
		}

    	TCut range_cut = Form("%s>=%f&&%s<=%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2]);
    	cut = cut && range_cut;
		cut_sig = cut && mass_cut;
		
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
		sigmc_ch -> Project("sigmc_h",variable,cut_sig);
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

		double scale_sig =1.0;
		if (ii==7) scale_sig=0.5;

		for (int i=0;i<N_type;i++){
			topo_h[i] -> Scale(1./bkg_scale);
		}
		topo_h_else -> Scale(1./bkg_scale);
		sigmc_h -> Scale(topo_ch -> GetEntries(cut)*scale_sig / bkg_scale / sigmc_ch -> GetEntries(cut_sig));//must *scale_sig

		cout << "\n\tFinish Scale" << endl;

		//Draw
		can     -> cd();
		bkg_h   -> Draw("HIST");
		sigmc_h -> Draw("HIST,same");
		if (data == "1" || data == "semi")      data_h  -> Draw("elp,same");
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
		double Mmax=Max;
		if (ii==2||ii==4)  Mmax=0.5*Mmax;

		
		TArrow *xy1;
			TArrow *xy2;
			if (!isLog){
					xy1 = new TArrow(Arrow[0],Mmax/4,Arrow[0],Mmax/2,0.015,"<");
					xy2 = new TArrow(Arrow[1],Mmax/4,Arrow[1],Mmax/2,0.015,"<");
			}
			if (isLog){
					xy1 = new TArrow(Arrow[0],Mmax/10,Arrow[0],Mmax/2,0.015,"<");
					xy2 = new TArrow(Arrow[1],Mmax/10,Arrow[1],Mmax/2,0.015,"<");
			}
			xy1 -> SetLineColor(kRed);
			xy1 -> SetLineWidth(3);
			xy2 -> SetLineColor(kRed);
			xy2 -> SetLineWidth(3);

        TArrow *yy1;
        TArrow *yy2;
        if (!isLog){
                yy1 = new TArrow(Arrow2[0],Mmax/4,Arrow2[0],Mmax/2,0.015,"<");
                yy2 = new TArrow(Arrow2[1],Mmax/4,Arrow2[1],Mmax/2,0.015,"<");
        }
        if (isLog){
                yy1 = new TArrow(Arrow2[0],Mmax/10,Arrow2[0],Mmax/2,0.015,"<");
                yy2 = new TArrow(Arrow2[1],Mmax/10,Arrow2[1],Mmax/2,0.015,"<");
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
                        pt -> AddText(Form("Arrow : %.3f,%.3f",Arrow[0],Arrow2[0]));
                else    pt -> AddText(Form("Arrow : %.3f,%.3f",Arrow2[0],Arrow2[1]));
                pt -> Draw();
        }

			else if (fabs(Arrow[0]+999)>1&&fabs(Arrow[1]+999)>1){
					if (fabs(Arrow[1]-Arrow[0])<1e-5)
							pt -> AddText(Form("Arrow : %.2f",Arrow[0]));
					else    pt -> AddText(Form("Arrow : %.3f,%.3f",Arrow[0],Arrow[1]));
					pt -> Draw();
			}

			can -> Update();

			cout << "\n\tFinish Draw TArrow,TLegend,Text" << endl;

		can -> SaveAs(Form("image/%d/%s.pdf",mass,variable.Data()));
		can -> SaveAs(Form("image/%d/%s.png",mass,variable.Data()));
		can -> SaveAs("xxx.png");

			cout << "\n\tFinish!!!" << endl;

		//clear topo_h
		for (int i = 0; i < N_type; i++) {
			delete topo_h[i];
		}
		//clear others
		delete topo_h_else;
		delete sigmc_h;
		delete data_h;
		//clear can
	    delete can;

	}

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
