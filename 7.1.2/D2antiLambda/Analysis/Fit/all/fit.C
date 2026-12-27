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
#include "IOcheck/get_CocktailMC.C"

using namespace RooFit;

void fit(double nsig_input = 0)
{
		if (nsig_input>=0)	cout << "IO check..." << endl;

		int order = 5;//only 0,1,2,3,4,5
		TString data_type	= "toydata";//toydata,semidata,data

                TString year            = "all";
		TString variable	= "Mmiss2_VF1";
                TString file_type       = "init";
                double  X_axis[3]       = {100,-0.1,0.6};
		TCut cut = "";
		
		int mode = 199;

		double semi = 1;
		if (data_type == "toydata" || data_type=="data")	semi = 1;
		if (data_type == "semidata")	semi = 0.1;
		if (nsig_input>=0)	semi = 1;

		//eff
		double Sig_eff = 0;
                double N_Tag = 0;
                double iN_Tag[3],iSigle_Eff[3],iDouble_Eff[3],iSig_Eff[3];
                int imode[3] = {0,1,3};
                for (int i=0;i<3;i++){
                        iN_Tag[i] = get_STagYields(imode[i]);
                        iSigle_Eff[i] = get_STagEff(imode[i]);
                        iDouble_Eff[i] = get_DTagEff(imode[i]);
                        iSig_Eff[i] = iDouble_Eff[i] / iSigle_Eff[i];
                        N_Tag = N_Tag + iN_Tag[i];
                }
                for (int i=0;i<3;i++){
                        Sig_eff = Sig_eff + iSig_Eff[i]*iN_Tag[i]/N_Tag;
                }

                double BF_int = 0.641;//Lambda --> p pi
		// Nsig / (BF_int*N_Tag*Sig_eff) = Br

		//Global Settings
		setStyle();
		gStyle -> SetTitleXSize(0.06); 

		//define variables 
		RooRealVar RealVar(Form("%s",variable.Data()), Form("%s",variable.Data()), X_axis[1], X_axis[2]);
		TString BranName(Form("%s",variable.Data()));


		//Input
		TChain *data_ch = new TChain(Form("STagMode%d",mode));
                TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/SelROOT";
		if (nsig_input>=0)
			data_ch -> Add("CocktailMC.root");
		else if (data_type=="toydata"){
			get_CocktailMC(0,1,seed_fortoy);
			data_ch -> Add("CocktailMC.root");
		}
		else
               		data_ch -> Add(Form("%s/%s/%s/%s_cut.root",str_dir.Data(),data_type.Data(),year.Data(),file_type.Data()));
                TTree *tree = data_ch -> CopyTree(cut);
		double num_fit = tree -> GetEntries();   //num_fit is total entries of cocktail
		RooDataSet *data = new RooDataSet("data", "data", tree, RooArgSet(RealVar));

		//bkg num 
		TChain *bkg_ch = new TChain(Form("STagMode%d",mode));
		bkg_ch -> Add(Form("%s/bkg/%s/%s_topo.root",str_dir.Data(),year.Data(),file_type.Data()));
		TTree *tree_bkg = bkg_ch -> CopyTree(Form("%s>%f&&%s<%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2]));
                double num_bkg = tree_bkg -> GetEntries() / 40.;
		double num_bkg_err = sqrt(num_bkg) / sqrt(40.);

		//Gauss
		double Mean = 0.56e-3;
                double Mean_err = 0.57e-3;
                double Sigma = 4.86e-3;
                double Sigma_err = 4.67e-3;

		RooRealVar sigma("sigma","sigma",Sigma,0,1); 
        RooRealVar mean("mean","mean",Mean,0,1);
        RooGaussModel gauss("guass","guass",RealVar,mean,sigma);//guass?

		//Prepare Gaussian Constraints
		RooGaussian *sigma_cons = new RooGaussian("sigma_cons","sigma_cons",sigma,RooConst(Sigma),RooConst(Sigma_err));
		
        RooGaussian *mean_cons = new RooGaussian("mean_cons","mean_cons",mean,RooConst(Mean),RooConst(Mean_err));

		//umiss signal pdf
		TFile *file_sig_pdf  = TFile::Open(Form("pdf/sigmc_pdf.root"));
		RooWorkspace* sigmc_w = (RooWorkspace*) file_sig_pdf -> Get(Form("sigmc_w"));
		sigmc_w -> Print();
		RooAbsPdf *SignalPdf = sigmc_w -> pdf(Form("sigmc_pdf"));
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
		file_bkg_pdf = TFile::Open("pdf/bkg_pdf.root");
		bkg_w = (RooWorkspace*) file_bkg_pdf -> Get("bkg_w");
		bkg_w -> Print();
		RooAbsPdf *bkg_Pdf;
		bkg_Pdf = bkg_w -> pdf("bkg_pdf");
		bkg_Pdf -> SetName("bkg_Pdf");
		RooAbsPdf *bkg_Pdf_Conv = new RooFFTConvPdf("bkg_Pdf_Conv","bkg PDF (X) gauss",RealVar,*bkg_Pdf,gauss);



		//total pdf
		RooRealVar Nsig("Nsig", "#sig events", num_fit/10., -50, 0.8*num_fit);
		RooRealVar Nbkg("Nbkg", "#ins events", 2*num_fit/3., 0, 1.3*num_fit);
//		RooRealVar NbkgKL("NbkgKL", "#ins events", num_fit/2., 0, 1.2*num_fit);
//		RooRealVar NbkgNoKL("NbkgNoKL", "#ins events", num_bkgNoKL*semi, 0, 1.2*num_fit);

		RooRealVar Nbkg_onlybkg("Nbkg_onlybkg", "#ins events",num_fit/2., 0, 1.2*num_fit);
//		RooRealVar NbkgKL_onlybkg("NbkgKL_onlybkg", "#ins events",num_fit/2., 0, 1.2*num_fit);
//		RooRealVar NbkgNoKL_onlybkg("NbkgNoKL_onlybkg", "#ins events",num_bkgNoKL*semi, 0, 1.2*num_fit);

		//RooAddPdf sum("sum", "sum", RooArgList(*SignalPdf,*Poly), RooArgList(Nsig,Nbkg));
		//RooAddPdf BKG("BKG","BKG",RooArgList(*Poly),RooArgList(Nbkg_onlybkg));
		RooAddPdf *sum;
		if (nsig_input>=0)	sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf,*bkg_Pdf), RooArgList(Nsig,Nbkg));
	//	else if (data_type=="data" || data_type=="semidata") sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf_Conv,*bkgKL_Pdf_Conv,*bkgNoKL_Pdf), RooArgList(Nsig,NbkgKL,NbkgNoKL));
	//	else    sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf,*bkgKL_Pdf,*bkgNoKL_Pdf), RooArgList(Nsig,NbkgKL,NbkgNoKL));

		//sum = new RooAddPdf("sum", "sum", RooArgList(*SignalPdf_Conv,*bkgKL_Pdf_Conv,*bkgNoKL_Pdf), RooArgList(Nsig,NbkgKL,NbkgNoKL));

		RooAddPdf *BKG = new RooAddPdf("BKG","BKG",RooArgList(*bkg_Pdf),RooArgList(Nbkg_onlybkg));

		// Fit and Draw
		//sum.fitTo(*data, Extended(kTRUE));
                //BKG.fitTo(*data, Extended(kTRUE));


		//Prepare Guassian Constraints
		RooGaussian *Nbkg_cons = new RooGaussian("Nbkg_cons","Nbkg_cons",Nbkg,RooConst(num_bkg*semi),RooConst(num_bkg_err*semi));
		RooGaussian *Nbkg_onlybkg_cons = new RooGaussian("Nbkg_onlybkg_cons","Nbkg_onlybkg_cons",Nbkg_onlybkg,RooConst(num_bkg*semi),RooConst(num_bkg_err*semi));

		//Constraints//and you should add 'ExternalConstraints(cons_list)' in fitTo
		RooArgList cons_list;
		cons_list.add(*Nbkg_cons);
		if (data_type=="data" || data_type=="semidata"){
			cons_list.add(*sigma_cons);
			cons_list.add(*mean_cons);
		}

		RooArgList cons_list_onlybkg;
		cons_list_onlybkg.add(*Nbkg_onlybkg_cons);

		//FCN
		double FCN_sig;
		double FCN_bkg;

		RooFitResult* r = sum->fitTo(*data,ExternalConstraints(cons_list),Extended(kTRUE),RooFit::Save(kTRUE));
		r -> Print("v");
		FCN_sig = r -> minNll();

		RooFitResult* r_bkg = BKG->fitTo(*data,ExternalConstraints(cons_list_onlybkg),Extended(kTRUE),RooFit::Save(kTRUE));
		r_bkg -> Print("v");
		FCN_bkg = r_bkg -> minNll();

		//Calculate the signficance
		Double_t DeltaLL = 2 * fabs( FCN_sig-FCN_bkg );
		Double_t prob = TMath::Prob( DeltaLL, 1 );
		Double_t nSigma = sqrt(2) * TMath::ErfcInverse( prob );

		double nsig = Nsig.getVal();
		double nbkg = Nbkg.getVal();
//		double nbkgKL = NbkgKL.getVal();
//		double nbkgNoKL = NbkgNoKL.getVal();
		RealVar.setRange("all",X_axis[1],X_axis[2]);

		RooPlot* frame = RealVar.frame(X_axis[1],X_axis[2],X_axis[0]);	
		//DataError(RooAbsData::xx) xx = Poisson / SumW2 / None / Auto / Expected
		//data->plotOn(frame, DataError(RooAbsData::Poisson), RooFit::Name("data"), Binning(X_axis[0]), LineWidth(2), MarkerStyle(20), MarkerSize(1));//, MarkerColor(kPink));


		if (nsig_input>=0)
			SignalPdf->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));
		else if (data_type == "data" || data_type == "semidata")
			SignalPdf_Conv->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));
		else	SignalPdf->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));		

//		SignalPdf_Conv->plotOn(frame, RooFit::Name("SignalPdf"), RooFit::Normalization(nsig,RooAbsReal::NumEvent), LineColor(kGreen),LineWidth(4));

		sum->plotOn(frame, RooFit::Name("fit"), RooFit::Normalization(nsig+nbkg,RooAbsReal::NumEvent), LineColor(kRed), LineWidth(4), LineStyle(9));
		//Poly->plotOn(frame, RooFit::Name("Poly"), RooFit::Normalization(nbkg,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));


		if (nsig_input>=0)
		bkg_Pdf->plotOn(frame, RooFit::Name("bkg_Pdf"), RooFit::Normalization(nbkg,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));
//                else if (data_type == "data" || data_type == "semidata")
//			bkgKL_Pdf_Conv->plotOn(frame, RooFit::Name("bkgKL_Pdf"), RooFit::Normalization(nbkgKL,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));
//		else	bkgKL_Pdf->plotOn(frame, RooFit::Name("bkgKL_Pdf"), RooFit::Normalization(nbkgKL,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));

////		bkgKL_Pdf_Conv->plotOn(frame, RooFit::Name("bkgKL_Pdf"), RooFit::Normalization(nbkgKL,RooAbsReal::NumEvent), LineStyle(8), LineColor(kBlue),LineWidth(4));

//		bkgNoKL_Pdf->plotOn(frame, RooFit::Name("bkgNoKL_Pdf"), RooFit::Normalization(nbkgNoKL,RooAbsReal::NumEvent), LineStyle(3), LineColor(kPink),LineWidth(4));
		data->plotOn(frame, DataError(RooAbsData::Poisson), RooFit::Name("data"), Binning(X_axis[0]), LineWidth(2), MarkerStyle(20), MarkerSize(1));//, MarkerColor(kPink));

		////sum->plotOn(frame, RooFit::Name("line"), RooFit::Normalization(0,RooAbsReal::NumEvent), LineColor(kBlack), LineWidth(1));

		//Nsig_MC plot
		double BF_plot = 2e-4;
		double Nsig_plot = BF_plot * (BF_int*N_Tag*Sig_eff);
		if (data_type == "data" || data_type == "semidata")
			SignalPdf_Conv->plotOn(frame, RooFit::Name("SigMC"), RooFit::Normalization(Nsig_plot,RooAbsReal::NumEvent), LineColor(kOrange),LineWidth(4),LineStyle(6));

		frame -> GetXaxis() -> SetTitle("M_{miss}^{2} (GeV^{2}/#it{c}^{4})");
		frame -> GetYaxis() -> SetTitle(Form("Events / %.2f (GeV^{2}/#it{c}^{4})",(X_axis[2]-X_axis[1])/X_axis[0]));
		frame -> GetYaxis() -> SetTitleOffset(1);
		frame -> GetYaxis() -> SetMaxDigits(3);
    		//frame -> GetXaxis() -> CenterTitle();
    		//frame -> GetYaxis() -> CenterTitle();
    		double Max = frame -> GetMaximum();
		frame -> SetMaximum(2.3*Max);
		//frame -> SetMinimum(0.5);

    		RooCurve *curve = (RooCurve*)frame->getObject(1);
    		RooHist *histo = (RooHist*)frame->getHist("data");
    		//TString Par = Form("#chi^{2}/ndf = %.0f/%.0d", curve->chiSquare(*histo,5)*(histo->GetN()-5),histo->GetN()-5); //3rd Cheby
    		//TString Par = Form("#chi^{2}/ndf = %.0f/%.0d", curve->chiSquare(*histo,4)*(histo->GetN()-4),histo->GetN()-4); //2nd Poly
		//TString Par = Form("#chi^{2}/ndf = %.0f/%.0d", curve -> chiSquare(*histo,4)*(histo -> GetN()-4),histo -> GetN()-4); //1st Poly//describe fit

		//Draw
		TCanvas *can = new TCanvas("can","umiss",800,600);
		setPad();
		frame -> Draw();

		TString data_lg = "";
		if (data_type=="toydata")	data_lg = "Toy Data";
		if (data_type=="semidata")       data_lg = "Semi Data";
		if (data_type=="data")       data_lg = "Data";
		if (nsig_input>=0)		data_lg = "Cocktail MC";
		TLegend * legend = new TLegend(0.15,0.5,0.5,0.88,NULL,"brNDC");//0.20,0.55,0.43,0.88
		legend -> AddEntry(frame->findObject("data"), Form("%s",data_lg.Data()),"lep");
		legend -> AddEntry(frame->findObject("fit"), "Total fit","l");
		legend -> AddEntry(frame->findObject("SignalPdf"), "Signal","l");
		//legend -> AddEntry(frame->findObject("Poly"), "Background","l");
		legend -> AddEntry(frame->findObject("bkg_Pdf"), "background","l");
//		legend -> AddEntry(frame->findObject("bkgNoKL_Pdf"), "Non-K^{0}_{L} background","l");
		if (data_type == "data" || data_type == "semidata")
			legend -> AddEntry(frame->findObject("SigMC"), "Signal shape","l");
		legend -> SetFillColor(0);
		legend -> SetBorderSize(0);
		legend -> SetLineColor(1);
		legend -> SetLineStyle(1);
		legend -> SetLineWidth(1);
		legend -> SetFillStyle(1001);
		legend -> SetTextSize(0.04);
		legend -> Draw();

    		TPaveText *pt = new TPaveText(0.17,0.4,0.17,0.5,"BRNDC");
    		pt->SetBorderSize(0);
   	 	pt->SetFillColor(10);
    		pt->SetTextAlign(12);
    		pt->SetTextColor(1);
    		pt->SetTextSize(0.04);

		TString Par0  = "J/#psi#rightarrowD^{-}#mu^{+}#nu_{#mu}(full data)" ;
		TString Par1V = Form("%3.0f", Nsig.getVal());                
		TString Par1E = Form("%3.0f", sqrt(Nsig.getError()*Nsig.getError()));
                TString Par1  = "N_{sig}=" + Par1V + " #pm" + Par1E;
		TString Par2V = Form("%3.0f", Nbkg.getVal() );
                TString Par2E = Form("%3.0f", Nbkg.getError() );
                TString Par2  = "N_{bkg}=" + Par2V + " #pm" + Par2E;

		TString Par4 = Form("significance : %5.2f #sigma",nSigma);
                TString Par5 = Form("FCN_sig = %5.2f",FCN_sig);
                TString Par6 = Form("FCN_bkg = %5.2f",FCN_bkg);
                TString Par7 = Form("prob = %5.10f",prob);

		double nsig_err = sqrt(Nsig.getError()*Nsig.getError());
		double BF = nsig / (BF_int*N_Tag*Sig_eff);
		double BF_err = nsig_err / (BF_int*N_Tag*Sig_eff);
	
		double BF_input = nsig_input / (BF_int*N_Tag*Sig_eff);

    		TText *text;
    		//text = pt -> AddText(Par);
		//text = pt -> AddText(Par0);
		text = pt -> AddText(Par1);
		//text = pt -> AddText(Par2);
		//text = pt -> AddText(Par3);
		//text = pt -> AddText(Par4);
		//text = pt -> AddText(Par5);
		//text = pt -> AddText(Par6);
		//text = pt -> AddText(Par7);
    		pt   -> Draw();

		//index text
		TPaveText *pt_inx = new TPaveText(0.2,0.3,0.2,0.3,"BRNDC");
                pt_inx->SetBorderSize(0);
                pt_inx->SetFillColor(10);
                pt_inx->SetTextAlign(12);
                pt_inx->SetTextColor(1);
                pt_inx->SetTextSize(0.04);
		//pt_inx->AddText("(a)"); //here is (a)
		//pt_inx->Draw();
		

		//sub frame
	/*	double sub_Xmax = 0.2;
		RooPlot* frame2 = (RooPlot*)frame->Clone();
                frame2 -> GetXaxis() -> SetTitleSize(0);
                frame2 -> GetYaxis() -> SetTitleSize(0);
		frame2 -> GetXaxis() -> SetLabelSize(0.1);
		frame2 -> GetYaxis() -> SetLabelSize(0.1);
                frame2 -> GetXaxis() -> SetRangeUser(X_axis[1], sub_Xmax);
		double bin = frame2 -> getHist("data") -> getNominalBinWidth();
		double Max2 = frame2 -> getHist("data") -> getFitRangeNEvt(sub_Xmax-bin,sub_Xmax);
                //frame2 -> SetMaximum(Max2+1.5*sqrt(Max2));
                frame2 -> SetMaximum(49);
		frame2 -> SetMinimum(-5);
		frame2 -> getHist("data") -> SetMarkerSize(0.4);
		frame2 -> getCurve("fit") -> SetLineWidth(3);
		frame2 -> getCurve("SignalPdf") -> SetLineWidth(3);
		frame2 -> getCurve("bkg_Pdf") -> SetLineWidth(3);
//		frame2 -> getCurve("bkgNoKL_Pdf") -> SetLineWidth(3);
		if (data_type == "data" || data_type == "semidata"){
			frame2 -> getCurve("SigMC") -> SetLineWidth(0);
			SignalPdf_Conv->plotOn(frame2, RooFit::Name("SigMC2"), RooFit::Normalization(Nsig_plot,RooAbsReal::NumEvent), LineColor(kOrange),LineWidth(3),LineStyle(6));
		} */

		//subpad
	/*	TPad *subPad = new TPad("subPad", "subPad", 0.5, 0.5, 0.89, 0.87);
                subPad->SetBorderMode(0);
                subPad->SetBorderSize(0);
                subPad->SetFrameFillColor(0);
                subPad->SetFrameBorderMode(0);
                subPad->SetFillColor(0);
		subPad->SetLeftMargin(0.1);         // pad left margin  for writing Y title
                subPad->SetBottomMargin(0.1);       // pad bottom margin for writing X title
                subPad->SetRightMargin(0.05);       // pad right margin  for writing Y title
                subPad->SetTopMargin(0.05);
                subPad->Draw();
                subPad->cd();
                frame2 -> Draw();
		
		TLine* line = new TLine(X_axis[1],0,sub_Xmax,0);
                line -> SetLineWidth(1);
                line -> Draw();

		can -> SetLeftMargin(0.13);
		can -> SetRightMargin(0.1);
		can -> SetTopMargin(0.1);
		can -> SetBottomMargin(0.18);*/
		//can     -> SetLogy(1);
		can -> Update();
		system("mkdir -p image");
		if (nsig_input>=0){
			can -> SaveAs(Form("image/IOfit_%.2e.pdf",BF_input));
			can -> SaveAs(Form("image/IOfit_%.2e.png",BF_input));
		}
		else{
			can -> SaveAs(Form("image/fit_%s.pdf",data_type.Data()));
			can -> SaveAs(Form("image/fit_%s.png",data_type.Data()));
		}
		can -> SaveAs("xxx.png");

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
			std::ofstream file("output_IO.txt", std::ios::app);
			file << BF_input << " " << BF << " " << BF_err << " " << nSigma << std::endl;
		}
		else{
			std::ofstream file(Form("output/output_fit_%s.txt",data_type.Data()));
			file << "Nsig: " << nsig << " +/- " << nsig_err << endl;
                	file << "BF: " << BF << " +/- " << BF_err << endl;
                	file << "Significance: " << nSigma << endl;
		}

	cout << "Expected bkg number from MC: " << num_bkg*semi << endl;

		if (nsig_input>=0){
			file_sig_pdf -> Close();
			file_bkg_pdf -> Close();
		}


}
