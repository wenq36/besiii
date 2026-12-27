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

using namespace RooFit;

/////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//please change and do how_to_get_pdf first!!!!
//please change your cut.root first!!!!!

void check_bkg_pdf()
{
		TString mode            = "199";
        	TString year            = "all";
		TString file_type       = "opt_cut.root";
		double  X_axis[3]       = {100,-0.1,0.6};
		
		//Global Settings
		setStyle();
	
		//define variables
		RooRealVar Mmiss2_VF1("Mmiss2_VF1", "Mmiss2_VF1", X_axis[1], X_axis[2]);
		TString BranName("Mmiss2_VF1");

		//input
                TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
		TFile *file = new TFile(Form("%s/bkg/%s/%s",str_dir.Data(),year.Data(),file_type.Data()));

		//for tets
	//	file = new TFile("/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT/semidata/all/opt_cut.root");

		TTree *tree = dynamic_cast<TTree*>( file -> Get(Form("STagMode%s",mode.Data())) );
		RooDataSet *data = new RooDataSet("data", "data", tree, RooArgSet(Mmiss2_VF1));

		//umiss signal pdf
		TFile *file_sig_pdf  = TFile::Open("bkgroot/bkg_pdf.root");//umiss distribution pdf
		RooWorkspace* bkg_w = (RooWorkspace*) file_sig_pdf -> Get("bkg_w");
		bkg_w -> Print();
		RooAbsPdf *SignalPdf = bkg_w -> pdf("bkg_pdf");
		SignalPdf -> SetName("SignalPdf");


		// ************************************* Fit and Draw *******************************************
                SignalPdf->fitTo(*data, Extended(kTRUE));


		RooPlot* frame = Mmiss2_VF1.frame();
		data -> plotOn(frame, RooFit::Name("data"), Binning(X_axis[0]), LineWidth(2), MarkerStyle(20), MarkerSize(1.25));//, MarkerColor(kPink));
		SignalPdf->plotOn(frame, RooFit::Name("fit"), LineColor(kRed), LineWidth(5));

		frame -> GetXaxis()-> SetTitle("M_{miss}^{2} (GeV^{2})");
		frame -> GetYaxis()-> SetTitle(Form("Events/%.2fMeV^{2}",1000*(X_axis[2]-X_axis[1])/X_axis[0]));
		frame -> GetYaxis()-> SetTitleOffset(1);
    		//frame-> GetXaxis()-> CenterTitle();
    		//frame-> GetYaxis()-> CenterTitle();
		//frame-> SetMaximum(100);

    		RooCurve *curve = (RooCurve*)frame -> getObject(1);
    		RooHist *histo = (RooHist*)frame -> getHist("data");

		TCanvas *can = new TCanvas("can","umiss",800,600);
		setPad();
		frame -> Draw();
		TLegend *legend = new TLegend(0.20,0.65,0.43,0.88,NULL,"brNDC");
		legend -> AddEntry(frame -> findObject("data"), "Background MC","lep");
		legend -> AddEntry(frame -> findObject("fit"), "Background PDF","lp");
		legend -> SetFillColor(0);
		legend -> SetBorderSize(0);
		legend -> SetLineColor(1);
		legend -> SetLineStyle(1);
		legend -> SetLineWidth(1);
		legend -> SetFillStyle(1001);
		legend -> Draw();

		can -> SetLeftMargin(0.13);
		can -> SetRightMargin(0.1);
		can -> SetTopMargin(0.1);
		can -> SetBottomMargin(0.18);
		can -> Update();
		can -> SaveAs("image/bkg.png");
		can -> SaveAs("image/bkg.pdf");
		//can->SaveAs("umissfitting.eps");
}

