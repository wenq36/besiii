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
  
void get_sigmc_pdf(int mass = 100)
{
    setStyle(); 

    TString mode = "199"; 
    TString year = "all"; 
    TString file_type = "opt_sig.root"; 
    double X_axis[3] = {100, -0.1, 0.6};  //bins,min,max
          
//========================================================================================
//========================================================================================

    //TChain
    TChain *sigmc_ch = new TChain(Form("STagMode%s", mode.Data()));
    TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
    sigmc_ch->Add(Form("%s/sigmc/%s/%s", str_dir.Data(), year.Data(), file_type.Data()));    

    // get data
    TCut cut(Form("Mass_Chi == %d", mass));
    TTree *tree = sigmc_ch->CopyTree(cut);
    RooRealVar Mmiss2_VF1("Mmiss2_VF1", "Mmiss2_VF1", X_axis[1], X_axis[2]);
    RooDataSet *data = new RooDataSet("data", "Mmiss2_VF1", tree, RooArgSet(Mmiss2_VF1));

    // generate pdf
    RooKeysPdf *sigmc_pdf = new RooKeysPdf(Form("sigmc_pdf_%d", mass), "", Mmiss2_VF1, *data, RooKeysPdf::NoMirror, 2);
    sigmc_pdf->SetName(Form("sigmc_pdf_%d", mass));  
    sigmc_pdf->Print();  
    
    //store the pdf in RooWorkspace
    RooWorkspace *sigmc_w = new RooWorkspace(Form("sigmc_w_%d", mass), "sigmc_workspace");
    sigmc_w->import(*sigmc_pdf);
    
    // write to file
    sigmc_w->writeToFile(Form("root/sigmc_pdf_%d.root", mass));

}

//no gaus,only pdf;




