#ifndef __CINT__
#include "RooGlobalFunc.h"
#endif
#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <math.h>
#include "TMath.h"
#include "TAxis.h"
#include "TCut.h"
#include "TH1F.h"
#include "TH2F.h"
#include "TFile.h"
#include "TTree.h"
#include "TCanvas.h"
#include "TFrame.h"
#include "TNtuple.h"
#include "TPostScript.h"
#include "RooFit.h"
#include "RooRealVar.h"
#include "RooGaussian.h"
#include "RooNovosibirsk.h"
#include "RooCBShape.h"
#include "RooChebychev.h"
#include "RooBreitWigner.h"
#include "RooDataHist.h"
#include "RooDataSet.h"
#include "RooArgusBG.h"
#include "RooArgList.h"
#include "RooAddPdf.h"
#include "RooAbsPdf.h"
#include "RooKeysPdf.h"
#include "RooPlot.h"
#include "RooWorkspace.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"
#include "Yield_and_Eff.C"
#include "get_CocktailMC.C"



using namespace RooFit;

int seed_fortoy = 20040529;

void fit(double nsig_input = -1,int mass =350,bool draw_fit = 1,bool fitzeroseed =0,TString data_type= "semidata",bool UL =0 )
{
		if (nsig_input>=0)	cout << "IO check..." << endl;

		int order = 5;//only 0,1,2,3,4,5
//		TString data_type	= "toydata";//toydata,semidata,data

                TString year            = "all";
		TString variable	= "Mmiss2_VF1";
                TString file_type       = "opt";
                double  X_axis[3]       = {30,-0.1,0.6};
		TCut cut = "";
	        cut="Mmiss2_VF1>-0.1&&Mmiss2_VF1<0.6";	
		int mode = 199;

		double semi = 1;
		if (data_type == "toydata" || data_type=="data")	semi = 1;
		if (data_type == "semidata")	semi = 0.1;
		if (nsig_input>=0)	semi = 1;

		//eff
		double Sig_eff = 0;
                double N_Tag = 0;
                double power = 1e5;
                double iN_Tag[3],iSigle_Eff[3],iDouble_Eff[3],iSig_Eff[3];
                int imode[3] = {0,1,3};
                for (int i=0;i<3;i++){
                        iN_Tag[i] = get_STagYields(imode[i]);
                        iSigle_Eff[i] = get_STagEff(imode[i]);
                        iDouble_Eff[i] = get_DTagEff(imode[i],mass);
                        iSig_Eff[i] = iDouble_Eff[i] / iSigle_Eff[i];
                        N_Tag = N_Tag + iN_Tag[i];
                }
                for (int i=0;i<3;i++){
                        Sig_eff = Sig_eff + iSig_Eff[i]*iN_Tag[i]/N_Tag;
                }

                double BF_int = 0.641;//Lambda --> p pi
                double A = power / (BF_int*N_Tag*Sig_eff);//Nsig * A = Br * power
		// Nsig / (BF_int*N_Tag*Sig_eff) = Br

		//Global Settings
		setStyle();
		gStyle -> SetTitleXSize(0.06); 

		//define variables 
		RooRealVar RealVar(Form("%s",variable.Data()), Form("%s",variable.Data()), X_axis[1], X_axis[2]);
		TString BranName(Form("%s",variable.Data()));


		//Input
		TChain *data_ch = new TChain(Form("STagMode%d",mode));
                TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
				TString pdf_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all";
		if (nsig_input>=0)
			data_ch -> Add(Form("CocktailMC_%d.root",mass));
		else if(fitzeroseed){
			data_ch -> Add(Form("toydata/toydata_%d.root",mass));
		}
		else if (data_type=="toydata"){

			get_CocktailMC(0,1,seed_fortoy,mass);
			data_ch -> Add(Form("CocktailMC_%d.root",mass));
		}
		else
               		data_ch -> Add(Form("%s/%s/%s/opt_cut.root",str_dir.Data(),data_type.Data(),year.Data()));

                TTree *tree = data_ch -> CopyTree(cut);
		double num_fit = tree -> GetEntries();   //num_fit is total entries of cocktail
		RooDataSet *data = new RooDataSet("data", "data", tree, RooArgSet(RealVar));

		//bkg and qq num 
		TChain *bkg_ch = new TChain(Form("STagMode%d",mode));
		bkg_ch -> Add(Form("%s/bkg/%s/opt_cut.root",str_dir.Data(),year.Data()));
		TTree *tree_bkg = bkg_ch -> CopyTree(Form("%s>%f&&%s<%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2]));
                double num_bkg = tree_bkg -> GetEntries() / 40.;
		double num_bkg_err = sqrt(num_bkg) / sqrt(40.);
                TTree *tree_qqbkg = bkg_ch -> CopyTree(Form("%s>%f&&%s<%f&&itype==6",variable.Data(),X_axis[1],variable.Data(),X_axis[2]));
                double num_qqbkg = tree_qqbkg -> GetEntries() / 40.;
                double num_qqbkg_err = sqrt(num_qqbkg) / sqrt(40.);



		//Gauss
/*		double Mean = 0.56e-3;
                double Mean_err = 0.57e-3;
                double Sigma = 4.86e-3;
                double Sigma_err = 4.67e-3;
*/
                double Mean = 0.56e-3;
                double Mean_err = 0.57e-3;
                double Sigma = 4.86e-3;
                double Sigma_err = 4.67e-3;



		RooRealVar sigma("sigma","sigma",Sigma,0,1); 
        RooRealVar mean("mean","mean",Mean,0,1);
        RooGaussModel gauss("gauss","gauss",RealVar,mean,sigma);

		//Prepare Gaussian Constraints
		RooGaussian *sigma_cons = new RooGaussian("sigma_cons","sigma_cons",sigma,RooConst(Sigma),RooConst(Sigma_err));
		
        RooGaussian *mean_cons = new RooGaussian("mean_cons","mean_cons",mean,RooConst(Mean),RooConst(Mean_err));

		//umiss signal pdf
		TFile *file_sig_pdf  = TFile::Open(Form("%s/pdf/root/sigmc_pdf_%d.root",pdf_dir.Data(),mass));
		RooWorkspace* sigmc_w = (RooWorkspace*) file_sig_pdf -> Get(Form("sigmc_w_%d", mass));
		sigmc_w -> Print();
		RooAbsPdf *SignalPdf = sigmc_w -> pdf(Form("sigmc_pdf_%d", mass));
		SignalPdf -> SetName("SignalPdf");
		RooAbsPdf *SignalPdf_Conv = new RooFFTConvPdf("SignalPdf_Conv","SignalPdf (X) gauss",RealVar,*SignalPdf,gauss);
	
		//poly(c0)
		RooRealVar *c0= new RooRealVar("c0", "coefficient #0", 0,0,10);
		RooRealVar *c1= new RooRealVar("c1", "coefficient #1", 0,0,10);
		RooRealVar *c2= new RooRealVar("c2", "coefficient #2", 0,-10,10);
		RooRealVar *c3= new RooRealVar("c3", "coefficient #3", 0,-10,10);
		RooRealVar *c4= new RooRealVar("c4", "coefficient #4", 0,-10,10);
		//RooChebychev *Poly;
		RooAbsPdf *Poly;
		if (order==1)   Poly = new RooChebychev("Poly","background component",RealVar, RooArgList(*c0));
		if (order==2)   Poly = new RooChebychev("Poly","background component",RealVar, RooArgList(*c0,*c1));
                if (order==3)   Poly = new RooChebychev("Poly","background component",RealVar, RooArgList(*c0,*c1,*c2));
                if (order==4)   Poly = new RooChebychev("Poly","background component",RealVar, RooArgList(*c0,*c1,*c2,*c3));
                if (order==5)   Poly = new RooChebychev("Poly","background component",RealVar, RooArgList(*c0,*c1,*c2,*c3,*c4));

    //            TFile *file_bkg_pdf;
	//	RooWorkspace* bkg_w;
	/*	if (order==0){
			file_bkg_pdf = TFile::Open("pdf/bkg_pdf.root");
			bkg_w = (RooWorkspace*) file_bkg_pdf -> Get("bkg_w");
			bkg_w -> Print();
			Poly = bkg_w -> pdf("bkg_pdf");
                        Poly -> SetName("Poly");
                } // not need */

		// bkg
		TFile *file_bkg_pdf;
		RooWorkspace* bkg_w;
		file_bkg_pdf = TFile::Open(Form("%s/pdf/bkgroot/bkg_pdf.root",pdf_dir.Data()));

		bkg_w = (RooWorkspace*) file_bkg_pdf -> Get("bkg_w");
		bkg_w -> Print();
		RooAbsPdf *bkg_Pdf;
		bkg_Pdf = bkg_w -> pdf("bkg_pdf");
		bkg_Pdf -> SetName("bkg_Pdf");
		RooAbsPdf *bkg_Pdf_Conv = new RooFFTConvPdf("bkg_Pdf_Conv","bkg PDF (X) gauss",RealVar,*bkg_Pdf,gauss);

                //qqpdf
                TFile *file_qqbkg_pdf;
                RooWorkspace* qqbkg_w;
                file_qqbkg_pdf = TFile::Open("pdf/bkgroot/qqbkg_pdf.root");
                qqbkg_w = (RooWorkspace*) file_qqbkg_pdf -> Get("qqbkg_w");
                qqbkg_w -> Print();
                RooAbsPdf *qqbkg_Pdf;
                qqbkg_Pdf = qqbkg_w -> pdf("qqbkg_pdf");
                qqbkg_Pdf -> SetName("qqbkg_Pdf");


                //othpdf
                TFile *file_othbkg_pdf;
                RooWorkspace* othbkg_w;
                file_othbkg_pdf = TFile::Open("pdf/bkgroot/othbkg_pdf.root");
                othbkg_w = (RooWorkspace*) file_othbkg_pdf -> Get("othbkg_w");
                othbkg_w -> Print();
                RooAbsPdf *othbkg_Pdf;
                othbkg_Pdf = othbkg_w -> pdf("othbkg_pdf");
                othbkg_Pdf -> SetName("othbkg_Pdf");



              double nsig_min=-20;
              if (data_type=="semidata") nsig_min=0; 

		//total pdf
		RooRealVar Nsig("Nsig", "#sig events", num_fit/30., nsig_min, 0.8*num_fit);
//		RooRealVar Nbkg("Nbkg", "#ins events", num_fit,num_fit/2., 1.8*num_fit);
		RooRealVar Nqqbkg("Nqqbkg", "#ins events", num_qqbkg*semi, 0, 1.2*num_fit);
		RooRealVar Nothbkg("Nothbkg", "#ins events", num_fit/2., 0, 1.2*num_fit);

//		RooRealVar Nbkg_onlybkg("Nbkg_onlybkg", "#ins events",num_fit, num_fit/3., 1.6*num_fit);
		RooRealVar Nqqbkg_onlybkg("Nqqbkg_onlybkg", "#ins events",num_qqbkg*semi, 0, 1.2*num_fit);
		RooRealVar Nothbkg_onlybkg("Nothbkg_onlybkg", "#ins events",num_fit/2., 0, 1.2*num_fit);

		//RooAddPdf sum("sum", "sum", RooArgList(*SignalPdf,*Poly), RooArgList(Nsig,Nbkg));
		//RooAddPdf BKG("BKG","BKG",RooArgList(*Poly),RooArgList(Nbkg_onlybkg));
		RooAddPdf *sum;
	    
//	   if (data_type=="data" || data_type=="semidata") sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf_Conv, *bkg_Pdf), RooArgList(Nsig, Nbkg));
//	   else    sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf,*bkg_Pdf), RooArgList(Nsig,Nbkg));
//
//	   
	   sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf,*qqbkg_Pdf,*othbkg_Pdf), RooArgList(Nsig,Nqqbkg,Nothbkg));
	   RooAddPdf *BKG = new RooAddPdf("BKG","BKG",RooArgList(*qqbkg_Pdf,*othbkg_Pdf),RooArgList(Nqqbkg_onlybkg,Nothbkg_onlybkg));
	 //  
           //test
          // sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf,*bkg_Pdf), RooArgList(Nsig,Nbkg));
          // RooAddPdf *BKG = new RooAddPdf("BKG","BKG",RooArgList(*bkg_Pdf),RooArgList(Nbkg_onlybkg));

		// Fit and Draw
		//sum.fitTo(*data, Extended(kTRUE));
                //BKG.fitTo(*data, Extended(kTRUE));


		//Prepare Guassian Constraints
		RooGaussian *Nqqbkg_cons = new RooGaussian("Nqqbkg_cons","Nqqbkg_cons",Nqqbkg,RooConst(num_qqbkg*semi),RooConst(num_qqbkg_err*semi));
		RooGaussian *Nqqbkg_onlybkg_cons = new RooGaussian("Nqqbkg_onlybkg_cons","Nqqbkg_onlybkg_cons",Nqqbkg_onlybkg,RooConst(num_qqbkg*semi),RooConst(num_qqbkg_err*semi));//num_bkg

		//Constraints//and you should add 'ExternalConstraints(cons_list)' in fitTo
		RooArgList cons_list;
		cons_list.add(*Nqqbkg_cons);
//		if (data_type=="data" || data_type=="semidata"){
//			cons_list.add(*sigma_cons);
//			cons_list.add(*mean_cons);
//		}

		RooArgList cons_list_onlybkg;
		cons_list_onlybkg.add(*Nqqbkg_onlybkg_cons);

		//FCN
		double FCN_sig;
		double FCN_bkg;

		RooFitResult* r = sum->fitTo(*data,ExternalConstraints(cons_list),Extended(kTRUE),RooFit::Save(kTRUE));
//                RooFitResult* r = sum->fitTo(*data,Extended(kTRUE),RooFit::Save(kTRUE));

		r -> Print("v");
		FCN_sig = r -> minNll();

		RooFitResult* r_bkg = BKG->fitTo(*data,ExternalConstraints(cons_list_onlybkg),Extended(kTRUE),RooFit::Save(kTRUE));
//test
//		RooFitResult* r_bkg = BKG->fitTo(*data,Extended(kTRUE),RooFit::Save(kTRUE));
		r_bkg -> Print("v");
		FCN_bkg = r_bkg -> minNll();

		//Calculate the signficance
		Double_t DeltaLL = 2 * fabs( FCN_sig-FCN_bkg );
		Double_t prob = TMath::Prob( DeltaLL, 1 );
		Double_t nSigma = sqrt(2) * TMath::ErfcInverse( prob );

		double nsig = Nsig.getVal();
//		double nbkg = Nbkg.getVal();
		double nqqbkg = Nqqbkg.getVal();
		double nothbkg = Nothbkg.getVal();
		RealVar.setRange("all",X_axis[1],X_axis[2]);

		double nsig_err = sqrt(Nsig.getError()*Nsig.getError());
		double BF = nsig / (BF_int*N_Tag*Sig_eff);
		double BF_err = nsig_err / (BF_int*N_Tag*Sig_eff);	
		double BF_input = nsig_input / (BF_int*N_Tag*Sig_eff);




		if(draw_fit){
		RooPlot* frame = RealVar.frame(X_axis[1],X_axis[2],X_axis[0]);	
		//DataError(RooAbsData::xx) xx = Poisson / SumW2 / None / Auto / Expected
		//data->plotOn(frame, DataError(RooAbsData::Poisson), RooFit::Name("data"), Binning(X_axis[0]), LineWidth(2), MarkerStyle(20), MarkerSize(1));//, MarkerColor(kPink));


		if (nsig_input>=0||fitzeroseed)
			SignalPdf->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));
//		else if (data_type == "data" || data_type == "semidata")
//			SignalPdf_Conv->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));
		else	SignalPdf->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));		

//		SignalPdf_Conv->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));

		sum->plotOn(frame, RooFit::Name("fit"), RooFit::Normalization(nsig+nqqbkg+nothbkg,RooAbsReal::NumEvent), LineColor(kRed), LineWidth(4), LineStyle(9));
		//Poly->plotOn(frame, RooFit::Name("Poly"), RooFit::Normalization(nbkg,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));

		qqbkg_Pdf->plotOn(frame, RooFit::Name("qqbkg_Pdf"), RooFit::Normalization(nqqbkg,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));
                othbkg_Pdf->plotOn(frame, RooFit::Name("othbkg_Pdf"), RooFit::Normalization(nothbkg,RooAbsReal::NumEvent), LineStyle(3), LineColor(kPink),LineWidth(4));


//                else if (data_type == "data" || data_type == "semidata")
//			bkgKL_Pdf_Conv->plotOn(frame, RooFit::Name("bkgKL_Pdf"), RooFit::Normalization(nbkgKL,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));
//		else	bkgKL_Pdf->plotOn(frame, RooFit::Name("bkgKL_Pdf"), RooFit::Normalization(nbkgKL,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));

////		bkgKL_Pdf_Conv->plotOn(frame, RooFit::Name("bkgKL_Pdf"), RooFit::Normalization(nbkgKL,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));

//		bkgNoKL_Pdf->plotOn(frame, RooFit::Name("bkgNoKL_Pdf"), RooFit::Normalization(nbkgNoKL,RooAbsReal::NumEvent), LineStyle(3), LineColor(kPink),LineWidth(4));
		data->plotOn(frame, DataError(RooAbsData::Poisson), RooFit::Name("data"), Binning(X_axis[0]), LineWidth(2), MarkerStyle(20), MarkerSize(1));//, MarkerColor(kPink));

		////sum->plotOn(frame, RooFit::Name("line"), RooFit::Normalization(0,RooAbsReal::NumEvent), LineColor(kBlack), LineWidth(1));

		//Nsig_MC plot
		double BF_plot = 1e-5;
		if (mass == 0) BF_plot = 3.0e-6;
		if (mass == 50) BF_plot = 2.8e-6;
		if (mass == 100) BF_plot = 3.0e-6;
		if (mass == 150) BF_plot = 3.3e-6;
		if (mass == 200) BF_plot = 3.0e-6;
		if (mass == 250) BF_plot = 3.5e-6;
		if (mass == 300) BF_plot = 3.6e-6;
		if (mass == 350) BF_plot = 3.5e-6;
		if (mass == 400) BF_plot = 4.2e-6;
		if (mass == 450) BF_plot = 4.7e-6;
		if (mass == 500) BF_plot = 4.4e-6;
		if (mass == 550) BF_plot = 6.7e-6;
		if (mass == 600) BF_plot = 6.1e-6;
		if (mass == 650) BF_plot = 1.1e-5;
		if (mass == 700) BF_plot = 1.3e-5;

    double Nsig_plot = BF_plot * (BF_int*N_Tag*Sig_eff)*semi;
  //  if (data_type == "data" || data_type == "semidata")
   //     SignalPdf_Conv->plotOn(frame, RooFit::Name("SigMC"), RooFit::Normalization(Nsig_plot,RooAbsReal::NumEvent), LineColor(kOrange),LineWidth(4),LineStyle(6));
//	if (data_type == "toydata")
		SignalPdf->plotOn(frame, RooFit::Name("SigMC"), RooFit::Normalization(Nsig_plot, RooAbsReal::NumEvent), LineColor(kOrange), LineWidth(4), LineStyle(6));
    frame -> GetXaxis() -> SetTitle("M_{miss}^{2} (GeV^{2}/#it{c}^{4})");
    frame -> GetYaxis() -> SetTitle(Form("Events / %.2f (GeV^{2}/#it{c}^{4})",(X_axis[2]-X_axis[1])/X_axis[0]));
    frame -> GetYaxis() -> SetTitleOffset(1);
    frame -> GetYaxis() -> SetMaxDigits(3);
    double Max = frame -> GetMaximum();
    frame -> SetMaximum(1.5*Max);
    //frame -> SetMinimum(0.5);
    RooCurve *curve = (RooCurve*)frame->getObject(1);
    RooHist *histo = (RooHist*)frame->getHist("data");

    //Draw
    TCanvas *can = new TCanvas("can","umiss",800,600);
    setPad();
    frame -> Draw();

	// Draw signal MC histogram
 /*   TCut cut_opt = Form("Mass_Chi==%d", mass);

	TChain *sigmc_ch = new TChain(Form("STagMode%d",mode));
	sigmc_ch -> Add(Form("%s/sigmc/%s/%s_sig.root",str_dir.Data(),year.Data(),file_type.Data()));
	TH1D *sigmc_h = new TH1D("sigmc_h", "", X_axis[0], X_axis[1], X_axis[2]);
	//sigmc_h->SetLineColor(kBlue);
	sigmc_h->SetLineWidth(0);
	//sigmc_h->SetFillStyle(3001); 
	sigmc_h->SetFillColor(kYellow);	
	sigmc_ch->Project("sigmc_h", variable, cut_opt);

	// Scale Signal MC to match the fit plot
	double scale_factor = frame->GetMaximum() / (sigmc_h->GetMaximum() * 1.2);
	sigmc_h->Scale(scale_factor);

	// Create a new pad for the right Y-axis
	can->cd();
//	TGaxis *axis = new TGaxis(X_axis[2], 0, X_axis[2], frame->GetMaximum(), 0, sigmc_h->GetMaximum() / (scale_factor * 1.2), 510, "+L");
	axis->SetLineColor(1);
	axis->SetLabelColor(1);
	axis->SetTitleColor(1);
	axis->SetTitle("Signal MC Events");
	axis->SetTitleOffset(1.2);
//	axis->Draw();*/

	// Draw Signal MC histogram
//	sigmc_h->Draw("HIST SAME");

	frame->Draw("SAME");

    TString data_lg = "";
    if (data_type=="toydata")    data_lg = "Toy Data";
    if (data_type=="semidata")       data_lg = "Semi Data";
    if (data_type=="data")       data_lg = "Data";
    if (nsig_input>=0)        data_lg = "Cocktail MC";

    TLegend* legend = nullptr;
    legend = new TLegend(0.15,0.9,0.4,0.65,NULL,"brNDC");

    legend -> AddEntry(frame->findObject("data"), Form("%s",data_lg.Data()),"lep");
    legend -> AddEntry(frame->findObject("fit"), "Total fit","l");
    legend -> AddEntry(frame->findObject("SignalPdf"), "Signal","l");
    legend -> AddEntry(frame->findObject("qqbkg_Pdf"), "q#bar{q} background","l");
    legend -> AddEntry(frame->findObject("othbkg_Pdf"), "oth background","l");
//    legend -> AddEntry(sigmc_h, "SigMC shape", "f");
//    if (data_type == "data" || data_type == "semidata")
        legend -> AddEntry(frame->findObject("SigMC"), "Signal shape","l");
    legend -> SetFillColor(0);
    legend -> SetBorderSize(0);
    legend -> SetLineColor(1);
    legend -> SetLineStyle(1);
    legend -> SetLineWidth(1);
    legend -> SetFillStyle(1001);
    legend -> SetTextSize(0.03);
    legend -> Draw();

    TPaveText *pt = nullptr;
    pt = new TPaveText(0.60, 0.9, 0.85, 0.7,"BRNDC");

    pt->SetBorderSize(0);
    pt->SetFillColor(10);
    pt->SetTextAlign(12);
    pt->SetTextColor(1);
    pt->SetTextSize(0.05);
    TString Par0  = "J/#psi#rightarrowD^{-}#mu^{+}#nu_{#mu}(full data)" ;
    TString Par1V = Form("%3.0f", Nsig.getVal());                
    TString Par1E = Form("%3.0f", sqrt(Nsig.getError()*Nsig.getError()));
    TString Par1  = "N_{sig}=" + Par1V + " #pm" + Par1E;
 //   TString Par2V = Form("%3.0f", Nbkg.getVal() );
 //   TString Par2E = Form("%3.0f", Nbkg.getError() );
 //   TString Par2  = "N_{bkg}=" + Par2V + " #pm" + Par2E;
    TString Par4 = Form("significance : %5.2f #sigma",nSigma);
    TString Par5 = Form("FCN_sig = %5.2f",FCN_sig);
    TString Par6 = Form("FCN_bkg = %5.2f",FCN_bkg);
    TString Par7 = Form("prob = %5.10f",prob);

	TString Par8 = Form("M_{#chi}: %d MeV",mass);

    TText *text;
    text = pt -> AddText(Par1);
	text = pt -> AddText(Par8);
    pt   -> Draw();
    //index text
    TPaveText *pt_inx = new TPaveText(0.2,0.3,0.2,0.3,"BRNDC");
    pt_inx->SetBorderSize(0);
    pt_inx->SetFillColor(10);
    pt_inx->SetTextAlign(12);
    pt_inx->SetTextColor(1);
    pt_inx->SetTextSize(0.04);
    can -> Update();
    system("mkdir -p image");
		if (nsig_input>=0){
			can -> SaveAs(Form("image/IOfit_mass%d_%.2e.pdf",mass,BF_input));
			can -> SaveAs(Form("image/IOfit_mass%d_%.2e.png",mass,BF_input));
		}
		else{
			can -> SaveAs(Form("image/fit_%s_mass%d.pdf",data_type.Data(),mass));
			can -> SaveAs(Form("image/fit_%s_mass%d.png",data_type.Data(),mass));
		}
		can -> SaveAs("xxx.png");}//end of draw fit

		



		cout << FCN_sig << endl;
		cout << FCN_bkg << endl;
		cout << DeltaLL << endl;
                cout << prob << endl;
		cout << "\t---------------------" << endl;
		cout << "\tNsig: " << nsig << " +/- " << nsig_err << endl;
		cout << "\tBF: " << BF << " +/- " << BF_err << endl;
                cout << "\tSignificance: " << nSigma << endl;
		cout << "\t---------------------" << endl;
	

		if (nsig_input>=0){

            std::ofstream file(Form("output/output_IO_%d.txt", mass), std::ios::app);
			file << BF_input << " " << BF << " " << BF_err << " " << nSigma << std::endl;
		}
		else{
			std::ofstream file(Form("output/output_fit_%s_mass%d.txt",data_type.Data(),mass));
			file << "Nsig: " << nsig << " +/- " << nsig_err << endl;
                	file << "BF: " << BF << " +/- " << BF_err << endl;
                	file << "Significance: " << nSigma << endl;
		}

	cout << "Expected bkg number from MC: " << num_bkg*semi << endl;

		if (nsig_input>=0){
			file_sig_pdf -> Close();
			file_bkg_pdf -> Close();
		}

		system("mkdir -p .txt_temp");
		std::ofstream file_nsig(Form(".txt_temp/%d.txt",mass)); //for generate zero toy data
		file_nsig << nsig << endl;

          // UL
                 if(UL==1){

                double y_Max = 5;
                double sigma_r = 0.1;  // uncertainty for change
                TString s_power = "10^{-5}";


		#define BIN 0.1
                #define NBIN 1050
                

                RooDataSet *toydata = nullptr;

                if (data_type == "data" || data_type == "semidata"){

		TChain *toydata_ch = new TChain(Form("STagMode%d",mode));
                toydata_ch -> Add(Form("%s/toydata/toydata_%d.root",pdf_dir.Data(),mass));
                TTree *toytree = toydata_ch -> CopyTree(cut);
                double num_toy = toytree -> GetEntries();
                toydata = new RooDataSet("toydata", "toydata", toytree, RooArgSet(RealVar));
				num_fit = num_toy;
}
                
               else  toydata = new RooDataSet("toydata", "toydata", tree, RooArgSet(RealVar));


		RooRealVar Nsig_toy("Nsig_toy", "#sig events", num_fit/30., nsig_min, 0.8*num_fit);
//		RooRealVar Nbkg_toy("Nbkg", "#ins events", num_fit,num_fit/2., 1.8*num_fit);
		RooRealVar Nqqbkg_toy("Nqqbkg_toy", "#ins events", num_fit/2., 0, 1.2*num_fit);
		RooRealVar Nothbkg_toy("Nothbkg_toy", "#ins events", num_qqbkg*semi, 0, 1.2*num_fit);

		RooAddPdf *sum_toy = new RooAddPdf("sum_toy", "sum_toy", RooArgList(*SignalPdf,*qqbkg_Pdf,*othbkg_Pdf), RooArgList(Nsig_toy,Nqqbkg_toy,Nothbkg_toy));
//                RooAddPdf  *sum_toy = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf,*bkg_Pdf), RooArgList(Nsig_toy,Nbkg_toy));


		//Scan likelihood
		Double_t stepSize = BIN; Int_t nstep = NBIN;
		Double_t stepSize_semi = BIN*semi;
                Double_t loglikelihood[NBIN], loglikelihood_min = 1e8;
                Double_t likelihood[NBIN], signalNo[NBIN],signalNo_semi[NBIN],branchNo[NBIN],branchNo_semi[NBIN];
                Double_t likelihood_fit[NBIN];
                Double_t signalNo_smear[NBIN];
                Double_t likelihood_smear[NBIN] = {0},likelihood_smear_max = -1;


		//+-1sigma, +-2sigma
		Double_t likelihood_p1[NBIN] = {0},likelihood_p1_max = -1;
		Double_t likelihood_m1[NBIN] = {0},likelihood_m1_max = -1;
		Double_t likelihood_p2[NBIN] = {0},likelihood_p2_max = -1;
		Double_t likelihood_m2[NBIN] = {0},likelihood_m2_max = -1;

		//unblind
		Double_t Uloglikelihood[NBIN], Uloglikelihood_min = 1e8;
                Double_t Ulikelihood[NBIN];
                Double_t Ulikelihood_fit[NBIN];
                Double_t UsignalNo_smear[NBIN];
                Double_t Ulikelihood_smear[NBIN] = {0},Ulikelihood_smear_max = -1;

                bool offset = false;
                double offsetValue = 0.;


		//get nsignal,likelihood //expect
		for (int i=0;i<nstep;i++){
                        double nsignal = i * stepSize;
                        Nsig_toy.setVal(nsignal);
                        Nsig_toy.setConstant();
//                        RooFitResult* r = sum_toy->fitTo(*toydata,Extended(kTRUE),RooFit::Save(kTRUE));
                      RooFitResult* r = sum_toy->fitTo(*toydata,ExternalConstraints(cons_list),Extended(kTRUE),RooFit::Save(kTRUE));
                        r->Print("v");
                        signalNo[i] = nsignal;
                        branchNo[i] = signalNo[i] * A;
                        if(!offset){//only when i=0;
                                offsetValue = r->minNll();
                                offset = true;
                        }
			//double loglikelihood = r->minNll() - offsetValue;
			loglikelihood[i] = r->minNll();
                        if (loglikelihood[i]<loglikelihood_min) loglikelihood_min = loglikelihood[i];
                }
                //loglikelihood_min = offsetValue;
                                for (int i=0;i<nstep;i++){
                        likelihood[i] = exp(-(loglikelihood[i]-loglikelihood_min));//actually,this is L/L0;
                        cout<<"i="<<i<<", signalNo "<<signalNo[i]<<" likelihood "<<likelihood[i]<<endl;
                }

        

		//get nsignal,likelihood //unblind
	        double find_maxll=0;
                int maxi;
		if (data_type!="toydata"){
		for (int i=0;i<nstep;i++){
                        double nsignal = i * stepSize_semi;
                        Nsig.setVal(nsignal);
                        Nsig.setConstant();
//                        RooFitResult* r_semi = sum->fitTo(*data,Extended(kTRUE),RooFit::Save(kTRUE));
			RooFitResult* r_semi = sum->fitTo(*data,ExternalConstraints(cons_list),Extended(kTRUE),RooFit::Save(kTRUE));
                        r_semi->Print("v");
			signalNo_semi[i] = nsignal;
			branchNo_semi[i] = signalNo_semi[i] * A / semi;
                        if(!offset){//only when i=0;
                                offsetValue = r_semi->minNll();
                                offset = true;
                        }

                        //double loglikelihood = r->minNll() - offsetValue;
                        Uloglikelihood[i] = r_semi->minNll();
                        if (Uloglikelihood[i]<Uloglikelihood_min) Uloglikelihood_min = Uloglikelihood[i];
                }
                //loglikelihood_min = offsetValue;
                for (int i=0;i<nstep;i++){
                        Ulikelihood[i] = exp(-(Uloglikelihood[i]-Uloglikelihood_min));//actually,this is L/L0;
                      if(Ulikelihood[i]>find_maxll){
                     find_maxll =Ulikelihood[i];
                     maxi=i;
                           }
                        cout<<"i="<<i<<", signalNo "<<signalNo_semi[i]<<" Ulikelihood "<<Ulikelihood[i]<<endl;
                }
		}

		//Draw
		TCanvas *can2 = new TCanvas("can2","can2",800,600);
                can2     -> SetFillColor(0);
                can2     -> SetFrameFillColor(0);
                gStyle  -> SetPadColor(0);
                gStyle  -> SetCanvasColor(0);
                gStyle  -> SetOptStat(0);
                can2     -> SetLeftMargin(0.16);
                can2     -> SetTopMargin(0.1);
                can2     -> SetRightMargin(0.1);
                can2     -> SetBottomMargin(0.18);
                setStyle();

		can2 -> cd();
		TGraph* g = new TGraph(nstep, branchNo, likelihood);
                g -> SetName("g_l_br");

		TGraph* Ug = new TGraph(nstep, branchNo_semi, Ulikelihood);
                Ug -> SetName("Ug_l_br");

		//*****************fit with a gaus********************
		TF1 *f_gaus = new TF1("f_gaus","gaus",0.0,branchNo[NBIN-1]);
                g -> Fit("f_gaus","N");
                double Amp_L = f_gaus -> GetParameter(0);
                double mean_L = f_gaus -> GetParameter(1);
                double sigma_L = f_gaus -> GetParameter(2);
                cout<<"f_gaus->GetParameter(0) = "<<f_gaus->GetParameter(0)<<endl;
                cout<<"f_gaus->GetParameter(1) = "<<f_gaus->GetParameter(1)<<endl;
                cout<<"f_gaus->GetParameter(2) = "<<f_gaus->GetParameter(2)<<endl;
                for (int i=0;i<nstep;i++){
                        likelihood_fit[i] = f_gaus -> Eval(branchNo[i]);
                        //likelihood_fit[i] = f_gaus -> Eval(i);
                        }
                TGraph* g_fit = new TGraph(nstep, branchNo, likelihood_fit);
                //TGraph* g_fit = new TGraph(nstep, signalNo, likelihood_fit);
                g_fit -> SetName("g_f_br");

		//fit unblind
		TF1 *Uf_gaus = new TF1("Uf_gaus","gaus",0.0,branchNo_semi[NBIN-1]);
                Ug -> Fit("Uf_gaus","N");
                double UAmp_L = Uf_gaus -> GetParameter(0);
                double Umean_L = Uf_gaus -> GetParameter(1);
                double Usigma_L = Uf_gaus -> GetParameter(2);
                cout<<"Uf_gaus->GetParameter(0) = "<<Uf_gaus->GetParameter(0)<<endl;
                cout<<"Uf_gaus->GetParameter(1) = "<<Uf_gaus->GetParameter(1)<<endl;
                cout<<"Uf_gaus->GetParameter(2) = "<<Uf_gaus->GetParameter(2)<<endl;
                for (int i=0;i<nstep;i++){
                        Ulikelihood_fit[i] = Uf_gaus -> Eval(branchNo_semi[i]);
			}
                TGraph* Ug_fit = new TGraph(nstep, branchNo_semi, Ulikelihood_fit);
		Ug_fit -> SetName("Ug_f_br");

		//-*******convoluted with a gaussian with changing sigma*******
		TF1* gauss_DIY=new TF1("gauss_DIY","[0]*exp(-0.5*((x/[5]*[3]-[1])/[2])**2)*(1/((sqrt(2*3.1415926))*[5]*[4]))*exp(-0.5*((x-[5])/([5]*[4]))**2)",0,1);
                //x:eff; [3]:Br input;[4]:sigma from sys;[5]:normal eff
                gauss_DIY->SetParameter(0,Amp_L);
                gauss_DIY->SetParameter(1,mean_L);
                gauss_DIY->SetParameter(2,sigma_L);
                gauss_DIY->SetParameter(4,sigma_r);
                gauss_DIY->SetParameter(5,Sig_eff);

		for (int i=0;i<nstep;i++){
			gauss_DIY->SetParameter(3,branchNo[i]);
                        double inter = 10000;
                        for(int j=1;j<inter;j++){
				likelihood_smear[i] += gauss_DIY -> Eval(j*1./inter)*(1./inter);//!!!*(1./inter)
			}
			if (likelihood_smear[i] > likelihood_smear_max) likelihood_smear_max = likelihood_smear[i];
		}
	
		likelihood_smear_max = likelihood_smear[0];
		for (int i=0;i<nstep;i++){
			likelihood_smear[i] = likelihood_smear[i] / likelihood_smear_max;
		}

		for(Int_t i=0; i<nstep; i++) {
                        cout<<"i="<<i<<", signalNo "<<signalNo[i]<<" likelihood_smear "<<likelihood_smear[i]<<endl;
                }
		TGraph* g_smear = new TGraph(nstep, branchNo, likelihood_smear);
		g_smear -> SetName("g_s_br");

		//expect +1sigma
                gauss_DIY->SetParameter(1,mean_L+sigma_L);
		for (int i=0;i<nstep;i++){
                        gauss_DIY->SetParameter(3,branchNo[i]);
                        double inter = 10000;
                        for(int j=1;j<inter;j++){
                                likelihood_p1[i] += gauss_DIY -> Eval(j*1./inter)*(1./inter);//!!!*(1./inter)
                        }
                        if (likelihood_p1[i] > likelihood_p1_max) likelihood_p1_max = likelihood_p1[i];
                }

                likelihood_p1_max = likelihood_p1[0];
                for (int i=0;i<nstep;i++){
                        likelihood_p1[i] = likelihood_p1[i] / likelihood_p1_max;
                }

                for(Int_t i=0; i<nstep; i++) {
                        cout<<"i="<<i<<", signalNo "<<signalNo[i]<<" likelihood_p1 "<<likelihood_p1[i]<<endl;
                }
                TGraph* g_p1 = new TGraph(nstep, branchNo, likelihood_p1);
                g_p1 -> SetName("g_p1_br");

		//expect -1sigma
		gauss_DIY->SetParameter(1,mean_L-sigma_L);
                for (int i=0;i<nstep;i++){
                        gauss_DIY->SetParameter(3,branchNo[i]);
                        double inter = 10000;
                        for(int j=1;j<inter;j++){
                                likelihood_m1[i] += gauss_DIY -> Eval(j*1./inter)*(1./inter);//!!!*(1./inter)
                        }
                        if (likelihood_m1[i] > likelihood_m1_max) likelihood_m1_max = likelihood_m1[i];
                }

                likelihood_m1_max = likelihood_m1[0];
                for (int i=0;i<nstep;i++){
                        likelihood_m1[i] = likelihood_m1[i] / likelihood_m1_max;
                }

                for(Int_t i=0; i<nstep; i++) {
                        cout<<"i="<<i<<", signalNo "<<signalNo[i]<<" likelihood_m1 "<<likelihood_m1[i]<<endl;
                }
                TGraph* g_m1 = new TGraph(nstep, branchNo, likelihood_m1);
                g_m1 -> SetName("g_m1_br");

		//expect +2 sigma
		gauss_DIY->SetParameter(1,mean_L+2*sigma_L);
                for (int i=0;i<nstep;i++){
                        gauss_DIY->SetParameter(3,branchNo[i]);
                        double inter = 10000;
                        for(int j=1;j<inter;j++){
                                likelihood_p2[i] += gauss_DIY -> Eval(j*1./inter)*(1./inter);//!!!*(1./inter)
                        }
                        if (likelihood_p2[i] > likelihood_p2_max) likelihood_p2_max = likelihood_p2[i];
                }

                likelihood_p2_max = likelihood_p2[0];
                for (int i=0;i<nstep;i++){
                        likelihood_p2[i] = likelihood_p2[i] / likelihood_p2_max;
                }

                for(Int_t i=0; i<nstep; i++) {
                        cout<<"i="<<i<<", signalNo "<<signalNo[i]<<" likelihood_p2 "<<likelihood_p2[i]<<endl;
                }
                TGraph* g_p2 = new TGraph(nstep, branchNo, likelihood_p2);
                g_p2 -> SetName("g_p2_br");

		//expect -2 sigma
		gauss_DIY->SetParameter(1,mean_L-2*sigma_L);
                for (int i=0;i<nstep;i++){
                        gauss_DIY->SetParameter(3,branchNo[i]);
                        double inter = 10000;
                        for(int j=1;j<inter;j++){
                                likelihood_m2[i] += gauss_DIY -> Eval(j*1./inter)*(1./inter);//!!!*(1./inter)
                        }
                        if (likelihood_m2[i] > likelihood_m2_max) likelihood_m2_max = likelihood_m2[i];
                }

                likelihood_m2_max = likelihood_m2[0];
                for (int i=0;i<nstep;i++){
                        likelihood_m2[i] = likelihood_m2[i] / likelihood_m2_max;
                }

                for(Int_t i=0; i<nstep; i++) {
                        cout<<"i="<<i<<", signalNo "<<signalNo[i]<<" likelihood_m2 "<<likelihood_m2[i]<<endl;
                }
                TGraph* g_m2 = new TGraph(nstep, branchNo, likelihood_m2);
                g_m2 -> SetName("g_m2_br");
		

		//unblind
		if (data_type!="toydata"){
		gauss_DIY->SetParameter(0,UAmp_L);
                gauss_DIY->SetParameter(1,Umean_L);
                gauss_DIY->SetParameter(2,Usigma_L);
                gauss_DIY->SetParameter(4,sigma_r);
                gauss_DIY->SetParameter(5,Sig_eff);

                for (int i=0;i<nstep;i++){
                        gauss_DIY->SetParameter(3,branchNo_semi[i]);
                        double inter = 10000;
                        for(int j=1;j<inter;j++){
                                Ulikelihood_smear[i] += gauss_DIY -> Eval(j*1./inter)*(1./inter);//!!!*(1./inter)
                        }
                        if (Ulikelihood_smear[i] > Ulikelihood_smear_max) Ulikelihood_smear_max = Ulikelihood_smear[i];
                }

                Ulikelihood_smear_max = Ulikelihood_smear[0];
                for (int i=0;i<nstep;i++){
                        Ulikelihood_smear[i] = Ulikelihood_smear[i] / Ulikelihood_smear_max;
                }

                for(Int_t i=0; i<nstep; i++) {
                        cout<<"i="<<i<<", signalNo "<<signalNo_semi[i]<<" Ulikelihood_smear "<<Ulikelihood_smear[i]<<endl;
                }
		}
                TGraph* Ug_smear = new TGraph(nstep, branchNo_semi, Ulikelihood_smear);
                Ug_smear -> SetName("Ug_s_br");

		
		//not need init line, fit line
/*		g -> GetXaxis() -> SetTitle(Form("#it{B(D^{0}#rightarrow#omega#gamma')} (#times%s)",s_power.Data()));
                g -> GetYaxis() -> SetTitle("L/L_{0}");
		//g->GetXaxis()->CenterTitle();
		//g->GetYaxis()->CenterTitle();
		g->GetYaxis()->SetTitleOffset(1.1);
                g->GetXaxis()->SetTitleOffset(1.1);
                g->SetLineColor(0);
                g->SetLineStyle(2);
                g->SetLineWidth(0);
                g->SetMaximum(y_Max);
		double y_Min = -1*y_Max/7.;
		g->SetMinimum(y_Min);
                //g->GetXaxis()->SetRangeUser(0,branchNo_semi[nstep-1]);
		//g->Draw("AC");
*/
/*
		g_fit->SetLineColor(kRed);
                g_fit->SetLineStyle(8);
                g_fit->SetLineWidth(2);
                //g_fit->Draw("same,L");
                
                g_smear -> SetLineColor(kBlue);
                g_smear -> SetLineWidth(1);
                //g_smear -> Draw("same,L");//L//AB
*/

		//new draw line
		g_smear->SetLineColor(kBlack);
                g_smear->SetLineStyle(2);
                g_smear->SetLineWidth(2);
		//g_smear->Draw("L,same");

		g_p2->SetLineColor(kGreen);
                g_p2->SetLineStyle(6);
                g_p2->SetLineWidth(2);
                //g_p2 -> SetFillStyle(3001);
                //g_p2 -> SetFillColor(kGreen);
                //g_p2->Draw("L,same");
	
		g_p1->SetLineColor(kBlue);
                g_p1->SetLineStyle(4);
                g_p1->SetLineWidth(2);
		//g_p1 -> SetFillStyle(3444);
                //g_p1 -> SetFillColor(kBlue);
                //g_p1->Draw("L,same");
	
		g_m1->SetLineColor(kBlue);
                g_m1->SetLineStyle(4);
                g_m1->SetLineWidth(2);
		//g_m1 -> SetFillStyle(3444);
                //g_m1 -> SetFillColor(kGreen);
                //g_m1->Draw("L,same");

		g_m2->SetLineColor(kGreen);
                g_m2->SetLineStyle(6);
                g_m2->SetLineWidth(2);
		//g_m2 -> SetFillStyle(3444);
                //g_m2 -> SetFillColor(kWhite);
                //g_m2->Draw("L,same");

		//g_smear->Draw("L,same");

		Ug_smear->SetLineColor(kRed);
                Ug_smear->SetLineStyle(4);
                Ug_smear->SetLineWidth(3);
                //if (data_type!="0")	Ug_smear->Draw("L,same");

		TMultiGraph *G_all = new TMultiGraph();
		G_all -> Add(g_p2,"AC");
		G_all -> Add(g_p1,"AC");
		G_all -> Add(g_m1,"AC");
		G_all -> Add(g_m2,"AC");
		G_all -> Add(g_smear,"AC");
		if (data_type!="toydata") G_all -> Add(Ug_smear,"AC");

		G_all -> GetXaxis() -> SetTitle(Form("#Chi :%dMeV #it{B(D^{0}#rightarrow#bar{#Lambda^{0}}#Chi)} (#times%s)",mass,s_power.Data()));
                G_all -> GetYaxis() -> SetTitle("L/L_{0}");
		G_all->GetYaxis()->SetTitleOffset(1.1);
                G_all->GetXaxis()->SetTitleOffset(1.1);
                G_all->SetMaximum(y_Max);
                double y_Min = -1*y_Max/7.;
                G_all->SetMinimum(y_Min);
		G_all->GetXaxis()->SetLimits(0,G_all->GetXaxis()->GetXmax());		

		G_all -> Draw("A");

		//Fill

                
                //get upper limit
                Double_t prob = 0.9000;
                Double_t nsig_limit = 0, lsum = 0;
                for(Int_t i=0; i<nstep; i++)    lsum += likelihood_smear[i];
		Double_t persent = lsum*prob;
                Double_t persentemp(0);
                for(Int_t i=0; i<nstep; i++){
                        persentemp += likelihood_smear[i];
                        if(persentemp>persent){
                                nsig_limit = signalNo[i];
                                break;
                        }
                }
		cout<< "\n\tupper limit nsig (expect) is : " << nsig_limit  <<endl;
                double limit = nsig_limit*A/power;
                cout<< "\n\tupper limit (expect) is : " << limit  <<endl;
                cout<<"maxi=:"<<maxi<<endl;
                cout<<"max_nsig=:"<<signalNo_semi[maxi]<<endl;

		//get upper limit +1 sigma
		Double_t nsig_limit_p1 = 0, lsum_p1 = 0;
                for(Int_t i=0; i<nstep; i++)    lsum_p1 += likelihood_p1[i];
                Double_t persent_p1 = lsum_p1*prob;
                Double_t persentemp_p1(0);
                for(Int_t i=0; i<nstep; i++){
                        persentemp_p1 += likelihood_p1[i];
                        if(persentemp_p1>persent_p1){
                                nsig_limit_p1 = signalNo[i];
                                break;
                        }
                }
                cout<< "\n\tupper limit nsig (p1) is : " << nsig_limit_p1  <<endl;
                double limit_p1 = nsig_limit_p1*A/power;
                cout<< "\n\tupper limit (p1) is : " << limit_p1  <<endl;
		
		//get upper limit -1 sigma
		Double_t nsig_limit_m1 = 0, lsum_m1 = 0;
                for(Int_t i=0; i<nstep; i++)    lsum_m1 += likelihood_m1[i];
                Double_t persent_m1 = lsum_m1*prob;
                Double_t persentemp_m1(0);
                for(Int_t i=0; i<nstep; i++){
                        persentemp_m1 += likelihood_m1[i];
                        if(persentemp_m1>persent_m1){
                                nsig_limit_m1 = signalNo[i];
                                break;
                        }
                }
                cout<< "\n\tupper limit nsig (m1) is : " << nsig_limit_m1  <<endl;
                double limit_m1 = nsig_limit_m1*A/power;
                cout<< "\n\tupper limit (m1) is : " << limit_m1  <<endl;

		//get upper limit +2 sigma
		Double_t nsig_limit_p2 = 0, lsum_p2 = 0;
                for(Int_t i=0; i<nstep; i++)    lsum_p2 += likelihood_p2[i];
                Double_t persent_p2 = lsum_p2*prob;
                Double_t persentemp_p2(0);
                for(Int_t i=0; i<nstep; i++){
                        persentemp_p2 += likelihood_p2[i];
                        if(persentemp_p2>persent_p2){
                                nsig_limit_p2 = signalNo[i];
                                break;
                        }
                }
                cout<< "\n\tupper limit nsig (p2) is : " << nsig_limit_p2  <<endl;
                double limit_p2 = nsig_limit_p2*A/power;
                cout<< "\n\tupper limit (p2) is : " << limit_p2  <<endl;

		//get upper limit -2 sigma
		Double_t nsig_limit_m2 = 0, lsum_m2 = 0;
                for(Int_t i=0; i<nstep; i++)    lsum_m2 += likelihood_m2[i];
                Double_t persent_m2 = lsum_m2*prob;
                Double_t persentemp_m2(0);
                for(Int_t i=0; i<nstep; i++){
                        persentemp_m2 += likelihood_m2[i];
                        if(persentemp_m2>persent_m2){
                                nsig_limit_m2 = signalNo[i];
                                break;
                        }
                }
                cout<< "\n\tupper limit nsig (m2) is : " << nsig_limit_m2  <<endl;
                double limit_m2 = nsig_limit_m2*A/power;
                cout<< "\n\tupper limit (m2) is : " << limit_m2  <<endl;

		////get upper limit (data_type)
		Double_t nsig_limit_unb = 0, lsum_unb = 0;
                for(Int_t i=0; i<nstep; i++)    lsum_unb += Ulikelihood_smear[i];
                Double_t persent_unb = lsum_unb*prob;
                Double_t persentemp_unb(0);
                for(Int_t i=0; i<nstep; i++){
                        persentemp_unb += Ulikelihood_smear[i];
                        if(persentemp_unb>persent_unb){
                                nsig_limit_unb = signalNo_semi[i];
                                break;
                        }
                }
                cout<< "\n\tupper limit nsig (unblind) is : " << nsig_limit_unb  <<endl;
                double limit_unb = nsig_limit_unb*A/power/semi;
                cout<< "\n\tupper limit (unblind) is : " << limit_unb  <<endl;

/*		//not need fill
		const int Ns = int(nsig_limit/BIN);
                double Ls[NBIN]={0};
                for (int i=0;i<Ns;i++){
                        Ls[i] = likelihood_smear[i];
                }
                TGraph* gs_smear = new TGraph(NBIN, branchNo, Ls);
                gs_smear -> SetLineColor(kBlue);
                gs_smear -> SetLineWidth(1);
                gs_smear -> SetFillStyle(3444);
                gs_smear -> SetFillColor(kGray);
		gs_smear -> GetXaxis() -> SetTitle(Form("#it{B(D^{0}#rightarrow#omega#gamma')} (#times%s)",s_power.Data()));
                gs_smear -> GetYaxis() -> SetTitle("L/L_{max}");
		//gs_smear->GetXaxis()->CenterTitle();
		//gs_smear->GetYaxis()->CenterTitle();
		gs_smear->GetYaxis()->SetTitleOffset(1.1);
                gs_smear->GetXaxis()->SetTitleOffset(1.1);

		gs_smear -> Draw("AB");
                g_fit    -> Draw("L,same");
                g        -> Draw("L,same");
                g_smear  -> Draw("L,same");
*/
		TLegend *legend2 = new TLegend(0.55,0.55,0.87,0.88,NULL,"brNDC");
                //legend2->AddEntry(g, "Initial curve","l");
                //legend2->AddEntry(g, "Fake Data","l");
                //legend2->AddEntry(g_fit, "Fit curve","l");
                //legend2->AddEntry(g_smear, "Convoluted curve","l");
                legend2->AddEntry(g_smear, "Expected UL","l");
		legend2->AddEntry(g_p1, "Expected UL #pm1#sigma","l");
		legend2->AddEntry(g_p2, "Expected UL #pm2#sigma","l");
		if (data_type=="data")	legend2->AddEntry(Ug_smear, "Observed UL","l");
		if (data_type=="semidata")    legend2->AddEntry(Ug_smear, "Observed UL (Semi)","l");
                legend2->SetFillColor(0);
                legend2->SetTextSize(0.04);
                legend2->SetBorderSize(0);
                legend2->SetLineStyle(1);
                legend2->SetLineWidth(1);
                legend2->SetFillStyle(1001);
                legend2->Draw();

		//box
		TBox* box1 = new TBox(power*limit_m1,y_Min,power*limit_p1,0);
                box1 -> SetFillStyle(3003);//3003
                box1 -> SetFillColor(kBlue);
                TBox* box2 = new TBox(power*limit_m2,y_Min,power*limit_p2,0);
                box2 -> SetFillStyle(3003);//3003
                box2 -> SetFillColor(kGreen);
                box2 -> Draw();
                box1 -> Draw();

		TLine* xy = new TLine(power*limit,y_Min,power*limit,0);
                xy->SetLineColor(kBlack);
                xy->SetLineWidth(2);
                xy->SetLineStyle(2);
                xy->Draw();

		TLine* xy_p1 = new TLine(power*limit_p1,y_Min,power*limit_p1,0);
                xy_p1->SetLineColor(kBlue);
                xy_p1->SetLineWidth(2);
                xy_p1->SetLineStyle(4);
                xy_p1->Draw();

		TLine* xy_m1 = new TLine(power*limit_m1,y_Min,power*limit_m1,0);
                xy_m1->SetLineColor(kBlue);
                xy_m1->SetLineWidth(2);
                xy_m1->SetLineStyle(4);
                xy_m1->Draw();

		TLine* xy_p2 = new TLine(power*limit_p2,y_Min,power*limit_p2,0);
                xy_p2->SetLineColor(kGreen);
                xy_p2->SetLineWidth(2);
                xy_p2->SetLineStyle(6);
                xy_p2->Draw();

		TLine* xy_m2 = new TLine(power*limit_m2,y_Min,power*limit_m2,0);
                xy_m2->SetLineColor(kGreen);
                xy_m2->SetLineWidth(2);
                xy_m2->SetLineStyle(6);
                xy_m2->Draw();

		TLine* xy_unb = new TLine(power*limit_unb,y_Min,power*limit_unb,0);
                xy_unb->SetLineColor(kRed);
                xy_unb->SetLineWidth(3);
                xy_unb->SetLineStyle(4);
                if (data_type!="toydata")       xy_unb->Draw();

		TLine* line0 = new TLine(0,0,branchNo[nstep-1],0);
		line0->Draw();

		//not need text
		//TH1F* h = new TH1F();
                //h -> SetLineColor(0);
                TPaveText *pt = new TPaveText(0.6,0.22,0.6,0.22,"BRNDC");
                pt -> SetFillStyle(0);
                pt -> SetBorderSize(0);
                pt -> SetTextAlign(10);
                pt -> SetTextSize(0.04);
                pt -> SetTextColor(kBlack);
                pt -> Draw();
                char str[200];
		sprintf(str,"UL at 90%% C.L.");
		pt -> AddText(str);

		
		can2 -> Update();
		can2 -> SaveAs(Form("UL/image/UL_%s_%d.pdf",data_type.Data(),mass));
                can2 -> SaveAs(Form("UL/image/UL_%s_%d.png",data_type.Data(),mass));
                can2 -> SaveAs("xxx.png");

		cout << "D yields: " << N_Tag << endl;
		cout << "Sig Eff: " << Sig_eff << endl;

		std::ofstream file(Form("UL/output/output_UL_%s_%d.txt",data_type.Data(),mass));
                file << "Expected UL: " << limit << " (Nsig UL: " << nsig_limit << ")" << std::endl;
                file << "+1 sigma UL: " << limit_p1 << " (Nsig UL: " << nsig_limit_p1 << ")" << std::endl;
                file << "-1 sigma UL: " << limit_m1 << " (Nsig UL: " << nsig_limit_m1 << ")" << std::endl;
                file << "+2 sigma UL: " << limit_p2 << " (Nsig UL: " << nsig_limit_p2 << ")" << std::endl;
                file << "-2 sigma UL: " << limit_m2 << " (Nsig UL: " << nsig_limit_m2 << ")" << std::endl;
                file << "Observed UL: " << limit_unb << " (Nsig UL: " << nsig_limit_unb << ")" << std::endl;


		

}


}
