#include <iomanip>
#include "TFile.h"
#include "RooWorkspace.h"
#include "TTree.h"
#include "TCanvas.h"
#include "TLorentzVector.h"
#include "TSystem.h"
#include "TCut.h"
#include "TString.h"
#include "TH1F.h"
#include "TLegend.h"
#include "TChain.h"
#include "TGraphAsymmErrors.h"
#include "iostream"
#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"

////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//plese change cut first!!!!


using namespace std;
using namespace RooFit;
  
void get_othbkg_pdf()
{
     	setStyle();

	TString mode            = "199";
	TString year            = "all";
	TString file_type       = "opt_cut.root";
	double  X_axis[3]       = {100,-0.1,0.6};//bins,min,max
      
	//TChain
     	TChain *bkg_ch = new TChain(Form("STagMode%s",mode.Data()));
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
     	bkg_ch -> Add(Form("%s/bkg/%s/%s",str_dir.Data(),year.Data(),file_type.Data()));    

     
     	// get data
     	TCut cut = "itype != 6";
     	TTree *tree = bkg_ch -> CopyTree(cut);
     	RooRealVar Mmiss2_VF1("Mmiss2_VF1", "Mmiss2_VF1", X_axis[1], X_axis[2]);
     	RooDataSet *data = new RooDataSet("data","Mmiss2_VF1", tree, RooArgSet(Mmiss2_VF1));

     	// generate pdf
     	RooKeysPdf *othbkg_pdf = new RooKeysPdf("othbkg_pdf","", Mmiss2_VF1, *data, RooKeysPdf::MirrorLeftAsymRight,1.0);//change mirrorboth
     	othbkg_pdf->SetName("othbkg_pdf");
     	othbkg_pdf->Print();
    
     	//store the pdf in RooWorkspace
     	RooWorkspace *othbkg_w = new RooWorkspace("othbkg_w","othbkg_workspace");
     	othbkg_w -> import(*othbkg_pdf);
     	othbkg_w -> writeToFile("bkgroot/othbkg_pdf.root");

     	// Workspace will remain in memory after macro finishes
     	gDirectory -> Add(othbkg_w) ;

}
//no gaus,only pdf;




