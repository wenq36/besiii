#ifndef __get_CocktailMC__
#define __get_CocktailMC__

#include <cstdlib>

int seed_fortoy = 20040528;
void get_CocktailMC(double nsig_input = 0, bool FloatSta = 1, int seed = 20050528){

	TString variable        = "Mmiss2_VF1";
	double  X_axis[3]       = {100,-0.1,0.6};//bins,min,max
	RooRealVar Variable(variable, variable, X_axis[1], X_axis[2]);
	double Mmiss2_VF1;

	TRandom3 *r0= new TRandom3();
	r0 -> SetSeed(seed);
	double nsig_input_update;
        if (FloatSta) nsig_input_update = r0 -> Poisson(nsig_input);
        else    nsig_input_update = nsig_input;

	RooRandom::randomGenerator()->SetSeed(seed);
	
	TString pdf_dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/Analysis/Fit/all";
	TFile *file_sigmc_pdf  = TFile::Open(Form("%s/pdf/sigmc_pdf.root",pdf_dir.Data()));
	RooWorkspace* sigmc_w = (RooWorkspace*) file_sigmc_pdf -> Get("sigmc_w");
	RooAbsPdf *sigmcPdf = sigmc_w -> pdf("sigmc_pdf");
	RooDataSet *toy_sig = sigmcPdf -> generate(RooArgSet(Variable), nsig_input_update);
	TFile* file_sig = new TFile("sig.root","RECREATE");
	TTree* tree_sig = new TTree("STagMode199", "");
	tree_sig->Branch("Mmiss2_VF1", &Mmiss2_VF1, "Mmiss2_VF1/D");
	for(int i = 0; i < nsig_input_update; ++i){
		Mmiss2_VF1 = ((RooRealVar*)(toy_sig->get(i)->find(variable)))->getVal();
		tree_sig -> Fill();
	}
	tree_sig -> AutoSave();

	//bkg
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/D2antiLambda/SelROOT";
	TString year = "all";
	TString file_type = "init";
	TChain *bkg_ch = new TChain(Form("STagMode199"));
	bkg_ch -> Add(Form("%s/bkg/%s/%s_topo.root",str_dir.Data(),year.Data(),file_type.Data()));

    double num_bkg = bkg_ch -> GetEntries(Form("%s>%f&&%s<%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2])) / 40.;
	double num_bkg_err = sqrt(num_bkg) / sqrt(40.);
//	double num_bkgKL = bkg_ch -> GetEntries(Form("nPProdBr_KL!=0&&%s>%f&&%s<%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2])) / 40.;
//  double num_bkgKL_err = sqrt(num_bkgKL) / sqrt(40.);

	double num_bkg_update = -1;
        if (FloatSta){
                //num_bkgNoKL_update = r0 -> Gaus(num_bkgNoKL,num_bkgNoKL_err);
                //num_bkgKL_update = r0 -> Gaus(num_bkgKL,num_bkgKL_err);
                num_bkg_update = r0 -> Poisson(num_bkg);
        }
        else{
                num_bkg_update = num_bkg; 
        }




	//NoKL
	TFile *file_bkg_pdf  = TFile::Open(Form("%s/pdf/bkg_pdf.root",pdf_dir.Data()));        
    RooWorkspace* bkg_w = (RooWorkspace*) file_bkg_pdf -> Get("bkg_w");
    RooAbsPdf *bkgPdf = bkg_w -> pdf("bkg_pdf");        
	RooDataSet *toy_bkg = bkgPdf -> generate(RooArgSet(Variable), num_bkg_update);
        TFile* file_bkg = new TFile("bkg.root","RECREATE");
        TTree* tree_bkg = new TTree("STagMode199", "");
        tree_bkg->Branch("Mmiss2_VF1", &Mmiss2_VF1, "Mmiss2_VF1/D");
        for(int i = 0; i < num_bkg; ++i){
                Mmiss2_VF1 = ((RooRealVar*)(toy_bkg->get(i)->find(variable)))->getVal();
                tree_bkg -> Fill();
        }

        tree_bkg -> AutoSave();


	//hadd

	file_sig -> Close();
	file_bkg -> Close();

//	file_bkgNoKL -> Close();
//	file_bkgKL -> Close();
	if (nsig_input>=0)       system(Form("hadd -f CocktailMC.root bkg.root sig.root ")); 
        else                    system(Form("hadd -f CocktailMC.root bkgNoKL.root bkgKL.root"));

	system("rm -f sig.root");
    system("rm -f bkg.root");
system("cd .. && rm -f CocktailMC.root && cp IOcheck/CocktailMC.root .");
//	system("rm -f bkgNoKL.root");
//	system("rm -f bkgKL.root");
	
	cout << "\n\n\n\tSummary of toy MC generation" << endl;
	cout << "\tExpected Nsig: " << nsig_input << "\tUpdated Nsig: " << nsig_input_update << endl;
//	cout << "\tExpected NbkgNoKL: " << num_bkgNoKL << "\tUpdated NbkgNoKL: " << num_bkgNoKL_update << endl;
//	cout << "\tExpected NbkgKL: " << num_bkgKL << "\tUpdated NbkgKL: " << num_bkgKL_update << endl;
	cout << "\tExpected Nbkg: " << num_bkg << "\tUpdated Nbkg: " << num_bkg_update << endl;
	cout << "\n\n\n" << endl;
}

#endif
