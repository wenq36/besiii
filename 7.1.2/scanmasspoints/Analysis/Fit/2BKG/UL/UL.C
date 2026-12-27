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
#include "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/Yield_and_Eff.C"

using namespace RooFit;

void UL(int mass =400,TString unblind  = "semidata"){

        //unblind=   toydata,semidata,data
		double y_Max = 5;
                int mode = 199;
		double sigma_r = 0.1;  // uncertainty for change
		double power = 1e5;
        	TString s_power = "10^{-5}";

		int order = 5;//only 0,2,3,4,5
		

		TString year            = "all";
                TString variable        = "Mmiss2_VF1";
                TString file_type       = "init";
                double  X_axis[3]       = {30,-0.1,0.6};
                TCut cut = "";
                cut="Mmiss2_VF1>-0.1&&Mmiss2_VF1<0.6";

		//scan bin,nbin //BIN*NBIN=80
		#define BIN 0.1
                #define NBIN 1050
                
		double semi = 1;
                if (unblind == "semidata")    semi = 0.1;

		double Sig_eff = 0;
		double N_Tag = 0;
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

		double BF_int = 0.641;//lambda->pi p
		double A = power / (BF_int*N_Tag*Sig_eff);//Nsig * A = Br * power

		//define variables
		RooRealVar RealVar(Form("%s",variable.Data()), Form("%s",variable.Data()), X_axis[1], X_axis[2]);
                TString BranName(Form("%s",variable.Data()));

		//Input
		TChain *toydata_ch = new TChain(Form("STagMode%d",mode));
                TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
                TString fit_dir ="/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/";

                toydata_ch -> Add(Form("%s/toydata/toydata_%d.root",fit_dir.Data(),mass));
                TTree *toytree = toydata_ch -> CopyTree(cut);
                double num_fit = toytree -> GetEntries();
                RooDataSet *toydata = new RooDataSet("toydata", "toydata", toytree, RooArgSet(RealVar));

		//real data
		TChain *data_ch = new TChain(Form("STagMode%d",mode));
		TTree *tree;
		double num_data;
		RooDataSet *data;
		if (unblind!="toydata"){
			data_ch -> Add(Form("%s/%s/%s/opt_cut.root",str_dir.Data(),unblind.Data(),year.Data()));
			tree = data_ch -> CopyTree(cut);
			num_data = tree -> GetEntries();
			data = new RooDataSet("data", "data", tree, RooArgSet(RealVar));
//			num_fit  = num_data;
			//
		}

		//NoKL num
		//TChain *bkg_ch = new TChain(Form("STagMode%d",mode));
                //bkg_ch -> Add(Form("%s/bkg/%s/%s_topo.root",str_dir.Data(),year.Data(),file_type.Data()));
                //TTree *tree_bkgNoKL = bkg_ch -> CopyTree(Form("nPProdBr_KL==0&&%s>%f&&%s<%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2]));
                //double num_bkgNoKL = tree_bkgNoKL -> GetEntries() / 40.;
                //double num_bkgNoKL_err = sqrt(num_bkgNoKL) / 40.;
                //
                TChain *bkg_ch = new TChain(Form("STagMode%d",mode));
                bkg_ch -> Add(Form("%s/bkg/%s/init_topo.root",str_dir.Data(),year.Data()));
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
                RooGaussModel gauss("guass","guass",RealVar,mean,sigma);

		//Prepare Gaussian Constraints
		RooGaussian *sigma_cons = new RooGaussian("sigma_cons","sigma_cons",sigma,RooConst(Sigma),RooConst(Sigma_err));
                RooGaussian *mean_cons = new RooGaussian("mean_cons","mean_cons",mean,RooConst(Mean),RooConst(Mean_err));

		//umiss signal pdf
		TFile *file_sig_pdf  = TFile::Open(Form("%s/pdf/root/sigmc_pdf_%d.root", fit_dir.Data(),mass));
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

		TFile *file_bkg_pdf;
                RooWorkspace* bkg_w;
                if (order==0){
			file_bkg_pdf = TFile::Open(Form("%s/pdf/bkg_pdf.root",fit_dir.Data()));
                        bkg_w = (RooWorkspace*) file_bkg_pdf -> Get("bkg_w");
                        bkg_w -> Print();
			Poly = bkg_w -> pdf("bkg_pdf");
                        Poly -> SetName("Poly");
		} // not need

		//bkg
		//TFile *file_bkg_pdf;
                //RooWorkspace* bkg_w;
                file_bkg_pdf = TFile::Open(Form("%s/pdf/bkg_pdf.root",fit_dir.Data()));
                bkg_w = (RooWorkspace*) file_bkg_pdf -> Get("bkg_w");
                bkg_w -> Print();
                RooAbsPdf *bkg_Pdf;
                bkg_Pdf = bkg_w -> pdf("bkg_pdf");
                bkg_Pdf -> SetName("bkg_Pdf");
		RooAbsPdf *bkg_Pdf_Conv = new RooFFTConvPdf("bkg_Pdf_Conv","bkg PDF (X) gauss",RealVar,*bkg_Pdf,gauss);
/*
		//non-KL bkg
		TFile *file_bkgNoKL_pdf;
                RooWorkspace* bkgNoKL_w;
                file_bkgNoKL_pdf = TFile::Open("pdf/bkgNoKL_pdf.root");
                bkgNoKL_w = (RooWorkspace*) file_bkgNoKL_pdf -> Get("bkgNoKL_w");
                bkgNoKL_w -> Print();
                RooAbsPdf *bkgNoKL_Pdf;
                bkgNoKL_Pdf = bkgNoKL_w -> pdf("bkgNoKL_pdf");
                bkgNoKL_Pdf -> SetName("bkgNoKL_Pdf");
*/

		//total pdf
		RooRealVar Nsig("Nsig", "#sig events", num_fit/30., -20, 0.8*num_fit);
                RooRealVar Nbkg("Nbkg", "#ins events", num_fit, num_fit/2., 1.8*num_fit);

                RooRealVar Nsig_semi("Nsig_semi", "#sig events", num_data/30., 0, 0.8*num_data);
                RooRealVar Nbkg_semi("Nbkg_semi", "#ins events", num_data, num_data/2., 1.8*num_data);

		//RooRealVar NbkgKL("NbkgKL", "#ins events", num_fit/2., 0, 1.2*num_fit);
                //RooRealVar NbkgNoKL("NbkgNoKL", "#ins events", num_bkgNoKL, 0, 1.2*num_fit);

		//RooRealVar NbkgNoKL_semi("NbkgNoKL_semi", "#ins events", num_bkgNoKL*semi, 0, 1.2*num_fit);

		//RooAddPdf sum("sum", "sum", RooArgList(*SignalPdf,*Poly), RooArgList(Nsig,Nbkg));
		RooAddPdf sum("sum", "sum", RooArgList(*SignalPdf,*bkg_Pdf), RooArgList(Nsig,Nbkg));
		RooAddPdf sum_semi("sum_semi", "sum_semi", RooArgList(*SignalPdf,*bkg_Pdf), RooArgList(Nsig_semi,Nbkg_semi));

		//Fit
		//sum.fitTo(*toydata, Extended(kTRUE));

		//Prepare Guassian Constraints
		//RooGaussian *NbkgNoKL_cons = new RooGaussian("NbkgNoKL_cons","NbkgNoKL_cons",NbkgNoKL,RooConst(num_bkgNoKL),RooConst(num_bkgNoKL_err));
		//RooGaussian *NbkgNoKL_cons_semi = new RooGaussian("NbkgNoKL_cons_semi","NbkgNoKL_cons_semi",NbkgNoKL_semi,RooConst(num_bkgNoKL*semi),RooConst(num_bkgNoKL_err*semi));
                 RooGaussian *Nbkg_cons = new RooGaussian("Nbkg_cons","Nbkg_cons",Nbkg_semi,RooConst(num_bkg*semi),RooConst(num_bkg_err*semi));
		//Constraints//and you should add 'ExternalConstraints(cons_list)' in fitTo
		RooArgList cons_list;
               // cons_list.add(*NbkgNoKL_cons);
		RooArgList cons_list_semi;
		//cons_list_semi.add(*NbkgNoKL_cons_semi);
		cons_list_semi.add(*sigma_cons);
		cons_list_semi.add(*mean_cons);
                cons_list_semi.add(*Nbkg_cons);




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
                        Nsig.setVal(nsignal);
                        Nsig.setConstant();
                        RooFitResult* r = sum.fitTo(*toydata,ExternalConstraints(cons_list),Extended(kTRUE),RooFit::Save(kTRUE));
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
		//
	        double find_maxll=0;
                int maxi;
		if (unblind!="toydata"){
		for (int i=0;i<nstep;i++){
                        double nsignal = i * stepSize_semi;
                        Nsig_semi.setVal(nsignal);
                        Nsig_semi.setConstant();
                        RooFitResult* r_semi = sum_semi.fitTo(*data,ExternalConstraints(cons_list_semi),Extended(kTRUE),RooFit::Save(kTRUE));
	//		RooFitResult* r = sum.fitTo(*data,ExternalConstraints(cons_list),Extended(kTRUE),RooFit::Save(kTRUE));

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
                setStyle();

		can -> cd();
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
		if (unblind!="toydata"){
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
                //if (unblind!="0")	Ug_smear->Draw("L,same");

		TMultiGraph *G_all = new TMultiGraph();
		G_all -> Add(g_p2,"AC");
		G_all -> Add(g_p1,"AC");
		G_all -> Add(g_m1,"AC");
		G_all -> Add(g_m2,"AC");
		G_all -> Add(g_smear,"AC");
		if (unblind!="toydata") G_all -> Add(Ug_smear,"AC");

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

		////get upper limit (unblind)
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
		TLegend *legend = new TLegend(0.55,0.55,0.87,0.88,NULL,"brNDC");
                //legend->AddEntry(g, "Initial curve","l");
                //legend->AddEntry(g, "Fake Data","l");
                //legend->AddEntry(g_fit, "Fit curve","l");
                //legend->AddEntry(g_smear, "Convoluted curve","l");
                legend->AddEntry(g_smear, "Expected UL","l");
		legend->AddEntry(g_p1, "Expected UL #pm1#sigma","l");
		legend->AddEntry(g_p2, "Expected UL #pm2#sigma","l");
		if (unblind=="data")	legend->AddEntry(Ug_smear, "Observed UL","l");
		if (unblind=="semidata")    legend->AddEntry(Ug_smear, "Observed UL (Semi)","l");
                legend->SetFillColor(0);
                legend->SetTextSize(0.04);
                legend->SetBorderSize(0);
                legend->SetLineStyle(1);
                legend->SetLineWidth(1);
                legend->SetFillStyle(1001);
                legend->Draw();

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
                if (unblind!="toydata")       xy_unb->Draw();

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

		
		can -> Update();
		can -> SaveAs(Form("image/UL_%s_%d.pdf",unblind.Data(),mass));
                can -> SaveAs(Form("image/UL_%s_%d.png",unblind.Data(),mass));
                can -> SaveAs("xxx.png");

		cout << "D yields: " << N_Tag << endl;
		cout << "Sig Eff: " << Sig_eff << endl;

		std::ofstream file(Form("output/output_UL_%s_%d.txt",unblind.Data(),mass));
                file << "Expected UL: " << limit << " (Nsig UL: " << nsig_limit << ")" << std::endl;
                file << "+1 sigma UL: " << limit_p1 << " (Nsig UL: " << nsig_limit_p1 << ")" << std::endl;
                file << "-1 sigma UL: " << limit_m1 << " (Nsig UL: " << nsig_limit_m1 << ")" << std::endl;
                file << "+2 sigma UL: " << limit_p2 << " (Nsig UL: " << nsig_limit_p2 << ")" << std::endl;
                file << "-2 sigma UL: " << limit_m2 << " (Nsig UL: " << nsig_limit_m2 << ")" << std::endl;
                file << "Observed UL: " << limit_unb << " (Nsig UL: " << nsig_limit_unb << ")" << std::endl;

}
