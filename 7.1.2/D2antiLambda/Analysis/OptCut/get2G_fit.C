#ifndef __CINT__
#include "RooGlobalFunc.h"
#endif
#include "RooRealVar.h"
#include "RooDataSet.h"
#include "RooGaussian.h"
#include "RooChebychev.h"
#include "RooAddPdf.h"
#include "TCanvas.h"
#include "TAxis.h"
#include "RooPlot.h"
#include "RooFit.h"
#include "RooCurve.h"
#include "RooHist.h"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"
using namespace RooFit ;

void get2G_fit()
{
	TStyle *myStyle = new TStyle("myStyle", "My Style");

    // Customize the style
    myStyle->SetTitleXSize(0.07);
    myStyle->SetTitleYSize(0.06);

    // Apply the style
    gROOT->SetStyle("myStyle");
    gROOT->ForceStyle();

	TString mode 		= "199";
	TString variable    = "myLambda_Mass_VF1";
	TString xTitle      = "M_{p#pi}";
	TString year 		= "all";
	double  Arrow[4]	= {-999,-999,1000,3000};//x1,x2,y1,y2//only use y1,y2

	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/SelROOT";

	// Declare observable x
	double X_axis[3] = {100,1.09,1.14};//xbins,xmin,xmax
	double Xfit_axis[3] = {1.114,1.116,1.118};//最小值，初始值，最大值
	RooRealVar *myLambda_Mass_VF1 = new RooRealVar(variable.Data(),variable.Data(),X_axis[1],X_axis[2]) ;//--wg
	TFile *data_file = new TFile(Form( "%s/sigmc/%s/init_cut.root",str_dir.Data(),year.Data()));//--wg
	TTree *data_tree = (TTree*)data_file -> Get(Form("STagMode%s",mode.Data()));
	RooDataSet *data = new RooDataSet("data","data",data_tree,*myLambda_Mass_VF1);
	RooRealVar *mean1 = new RooRealVar("mean1","mean of gauss1",Xfit_axis[0],Xfit_axis[1],Xfit_axis[2]) ;
	RooRealVar *sigma1 = new RooRealVar("sigma1","width of gaussians",0.0015,0.0005,0.01) ;
	RooRealVar *mean2 = new RooRealVar("mean2","",Xfit_axis[0],Xfit_axis[1],Xfit_axis[2]);
	RooRealVar *sigma2 = new RooRealVar("sigma2","",0.0015,0.001,0.01);
	RooRealVar *sig1frac = new RooRealVar("sig1frac", "fraction", 0.8, 0.4, 1.1);
	RooGaussian *gaus1 = new RooGaussian("gaus1","Signal component 1",*myLambda_Mass_VF1,*mean1,*sigma1) ;
	RooGaussian *gaus2 = new RooGaussian("gaus2","Signal component 2",*myLambda_Mass_VF1,*mean2,*sigma2) ;
	RooAddModel  *sig = new RooAddModel("sig","",RooArgList(*gaus1,*gaus2),*sig1frac) ;
	RooPolynomial *bkg = new RooPolynomial("bkg","background component",*myLambda_Mass_VF1);
	RooRealVar nsig("nsig","nsig",450000,440000,500000);
	RooRealVar nbkg("nbkg","nbkg",0,0,100000);
	RooAddPdf  *model = new RooAddPdf("model","",RooArgList(*bkg,*sig),RooArgList(nbkg,nsig)) ;


	// Fit model to data
	model -> fitTo(*data,Extended(kTRUE)) ;

	// Plot data and PDF overlaid
	RooPlot* xframe = myLambda_Mass_VF1 -> frame(X_axis[1],X_axis[2],X_axis[0]) ;
	data -> plotOn(xframe,RooFit::Name("h_data"),MarkerSize(1)) ;
	model -> plotOn(xframe,RooFit::Name("fit"),RooFit::LineColor(kRed),LineWidth(5)) ;
	// Overlay the background/sig component of model with a dashed line
	model -> plotOn(xframe,RooFit::Name("bkg"),Components(*bkg),LineColor(kViolet),LineStyle(kDashed),LineWidth(3)) ;
	model -> plotOn(xframe,RooFit::Name("sig"),Components(RooArgSet(*sig)),LineStyle(kDashed),LineColor(kGreen),LineWidth(3));

	// Print structure of composite p.d.f.
	model -> Print("t") ;

	TString title = TString::Format("%s (GeV)", xTitle.Data()); // 格式化字符串
	xframe -> SetXTitle(title.Data());
	xframe -> SetYTitle(Form("Events/%.2fMeV",1000*(X_axis[2]-X_axis[1])/X_axis[0]));
	xframe -> GetYaxis() -> SetTitleOffset(1.2);

	RooCurve *curve = (RooCurve*)xframe -> getObject(1);
	RooHist *histo = (RooHist*)xframe -> getHist("h_data");

	TPaveText *pt = new TPaveText(0.15,0.5,0.4,0.90,"BRNDC");
	pt -> SetBorderSize(1);
	pt -> SetFillColor(10);
	pt -> SetTextAlign(12);
	pt -> SetTextSize(0.03);
	//TString Par0  = "D^{-}#rightarrowK^{+}#pi^{-}#pi^{-}(Signal MC)" ;//--?
	TString Par1V = Form("%5.0f", nbkg.getVal() );
	TString Par1E = Form("%3.0f", nbkg.getError() );
	TString Par1  = "N_{bkg} = " + Par1V + " #pm " + Par1E;
	TString Par2V = Form("%5.0f", nsig.getVal());
	TString Par2E = Form("%3.0f", sqrt(nsig.getError()*nsig.getError()));
	TString Par2  = "N_{sig} = " + Par2V + " #pm " + Par2E;

	TString Par3V = Form("%7.2f", (mean1 -> getVal())*1000 );
	double Mean1=(mean1 -> getVal())*1000;
	TString Par3E = Form("%3.2f", mean1 -> getError()*1000 );
	TString Par3  = "#mu_{1} = " + Par3V + " #pm " + Par3E + " MeV" ;
	TString Par4V = Form("%4.2f", sigma1 -> getVal()*1000.00 );
	double Sigma1=sigma1 -> getVal()*1000.00;
	TString Par4E = Form("%4.2f", sigma1 -> getError()*1000.00 );
	TString Par4  = "#sigma_{1} = " + Par4V + " #pm " + Par4E + " MeV" ;
	TString Par7V = Form("%7.2f", (mean2 -> getVal())*1000 );
	double Mean2 = (mean2 -> getVal())*1000;
	TString Par7E = Form("%3.2f", mean2 -> getError()*1000 );
	TString Par7  = "#mu_{2} = " + Par7V + " #pm " + Par7E + " MeV" ;
	TString Par8V = Form("%4.2f", sigma2 -> getVal()*1000.00 );
	double Sigma2 = sigma2 -> getVal()*1000.00;
	TString Par8E = Form("%4.2f", sigma2 -> getError()*1000.00 );
	TString Par8  = "#sigma_{2} = " + Par8V + " #pm " + Par8E + " MeV" ;
	TString Par9V = Form("%4.2f", sig1frac -> getVal());
	double f = sig1frac -> getVal();
	TString Par9E = Form("%4.2f",sig1frac -> getError());
	TString Par9  = "f = " + Par9V + " #pm " + Par9E;
	TString Par10 = Form("#chi^{2}/ndf = %.0f/%.0d", curve -> chiSquare(*histo,7)*(histo -> GetN()-7),histo -> GetN()-7);
	double Mean = f*Mean1+(1-f)*Mean2;
	double Sigma = sqrt(f*Sigma1*Sigma1+(1.0-f)*Sigma2*Sigma2+f*(1.0-f)*(Mean1-Mean2)*(Mean1-Mean2));
 	TString Par11 = Form("mean=%7.2fMeV",Mean);
	TString Par12 = Form("sigma=%4.2fMeV",Sigma);
	TString Par13V = Form("%4.2f",Mean-3*Sigma);
	TString Par13E = Form("%4.2f",Mean+3*Sigma);
	TString Par13 = "cut="+Par13V+"MeV~"+Par13E+"MeV";

	TText *text;
	//text = pt->AddText(Par0);
	text = pt->AddText(Par1);
	text = pt->AddText(Par2);
	text = pt->AddText(Par3);
	text = pt->AddText(Par4);
	text = pt->AddText(Par7);
	text = pt->AddText(Par8); 
	text = pt->AddText(Par9);
	//text = pt->AddText(Par10);
	//text = pt->AddText(Par11);
	//text = pt->AddText(Par12);
	//text = pt->AddText(Par13);

	ofstream file_output(Form("%s_%s.txt",variable.Data(),year.Data()));
        /*
	    file_output << Par0  << std::endl;
        file_output << Par1  << std::endl;
        file_output << Par2  << std::endl;
        file_output << Par3  << std::endl;
        file_output << Par4  << std::endl;
        file_output << Par7  << std::endl;
        file_output << Par8  << std::endl;
        file_output << Par9  << std::endl;
        */
		file_output << Par11  << std::endl;
        file_output << Par12  << std::endl;
        file_output << Par13  << std::endl;


	cout << Par11  << std::endl;
	cout << Par12  << std::endl;
	cout << Par13  << std::endl;

	TArrow *xy1 = new TArrow((Mean-3*Sigma)/1000,Arrow[2],(Mean-3*Sigma)/1000,Arrow[3],0.015,"<");
	xy1->SetLineColor(kBlue);
	xy1->SetLineWidth(3);
	TArrow *xy2 = new TArrow((Mean+3*Sigma)/1000,Arrow[2],(Mean+3*Sigma)/1000,Arrow[3],0.015,"<");
	xy2->SetLineColor(kBlue);
	xy2->SetLineWidth(3);

	TCanvas* Canvas = new  TCanvas( "Canvas", "D mass", 800, 600 );
    	setPad();
    	Canvas->SetTopMargin(0.1);
    	Canvas->SetRightMargin(0.1);
    	Canvas->SetLeftMargin(0.15);
    	Canvas->SetBottomMargin(0.18);
	Canvas->SetFillColor(0);
	Canvas->SetFrameFillColor(0);
	xframe->Draw();

	TLegend *legend = new TLegend(0.65,0.65,0.88,0.88,NULL,"brNDC");
    	legend->AddEntry(xframe->findObject("h_data"), "Signal MC","lep");
    	legend->AddEntry(xframe->findObject("fit"), "Fit result","lp");
    	legend->AddEntry(xframe->findObject("sig"), "2G sig","lp");
    	legend->AddEntry(xframe->findObject("bkg"), "Poly bkg","lp");
    	legend->SetFillColor(0);
    	legend->SetBorderSize(0);
    	legend->SetLineColor(1);
    	legend->SetLineStyle(1);
    	legend->SetLineWidth(1);
    	legend->SetFillStyle(1001);
    	legend->Draw();

	pt->Draw();
	xy1->Draw();
	xy2->Draw();
	Canvas->Update();
	Canvas -> SaveAs(Form("image/%s.png",variable.Data()));
//	Canvas->SaveAs(Form("png/myLambda_Mass_VF1_%s.png",year.Data()));
//	Canvas->SaveAs(Form("eps/myLambda_Mass_VF1_%s.eps",year.Data()));
	Canvas->SaveAs("xxx.png");
}

