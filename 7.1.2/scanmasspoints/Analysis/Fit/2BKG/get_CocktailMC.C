#ifndef __get_CocktailMC__
#define __get_CocktailMC__

#include <cstdlib>

void get_CocktailMC(double nsig_input = 0, bool FloatSta = 1, int seed = 20001105, int mass =650){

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
	
	TString pdf_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all";
	TFile *file_sigmc_pdf  = TFile::Open(Form("%s/pdf/root/sigmc_pdf_%d.root",pdf_dir.Data(),mass));
	RooWorkspace* sigmc_w = (RooWorkspace*) file_sigmc_pdf -> Get(Form("sigmc_w_%d", mass));
	RooAbsPdf *sigmcPdf = sigmc_w -> pdf(Form("sigmc_pdf_%d", mass));
	RooDataSet *toy_sig = sigmcPdf -> generate(RooArgSet(Variable), nsig_input_update);

	TFile* file_sig = new TFile(Form("sig_%d.root",mass),"RECREATE");
	TTree* tree_sig = new TTree("STagMode199", "");
	tree_sig->Branch("Mmiss2_VF1", &Mmiss2_VF1, "Mmiss2_VF1/D");
	for(int i = 0; i < nsig_input_update; ++i){
		Mmiss2_VF1 = ((RooRealVar*)(toy_sig->get(i)->find(variable)))->getVal();
		tree_sig -> Fill();
	}
	tree_sig -> AutoSave();

	//bkg
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
	TString year = "all";
	TString file_type = "init";
	TChain *bkg_ch = new TChain(Form("STagMode199"));
	bkg_ch -> Add(Form("%s/bkg/%s/%s_topo.root",str_dir.Data(),year.Data(),file_type.Data()));

        double num_qqbkg = bkg_ch -> GetEntries(Form("%s>%f&&%s<%f&&itype==6",variable.Data(),X_axis[1],variable.Data(),X_axis[2])) / 40.;
	double num_qqbkg_err = sqrt(num_qqbkg) / sqrt(40.);
	double num_othbkg = bkg_ch -> GetEntries(Form("itype!=6&&%s>%f&&%s<%f",variable.Data(),X_axis[1],variable.Data(),X_axis[2])) / 40.;
        double num_othbkg_err = sqrt(num_othbkg) / sqrt(40.);

	double num_qqbkg_update = -1;
        double num_othbkg_update = -1;
        if (FloatSta){
                //num_bkgNoKL_update = r0 -> Gaus(num_bkgNoKL,num_bkgNoKL_err);
                //num_bkgKL_update = r0 -> Gaus(num_bkgKL,num_bkgKL_err);
                num_qqbkg_update = r0 -> Poisson(num_qqbkg);
                num_othbkg_update = r0 -> Poisson(num_othbkg);
        }
        else{
                num_qqbkg_update = num_qqbkg; 
                num_othbkg_update = num_othbkg;

        }




	//qq
	TFile *file_qqbkg_pdf  = TFile::Open(Form("%s/pdf/bkgroot/qqbkg_pdf.root",pdf_dir.Data()));        
        RooWorkspace* qqbkg_w = (RooWorkspace*) file_qqbkg_pdf -> Get("qqbkg_w");
        RooAbsPdf *qqbkgPdf = qqbkg_w -> pdf("qqbkg_pdf");        
	RooDataSet *toy_qqbkg = qqbkgPdf -> generate(RooArgSet(Variable), num_qqbkg_update);
	TFile* file_qqbkg = new TFile(Form("qqbkg_%d.root",mass),"RECREATE");
        TTree* tree_qqbkg = new TTree("STagMode199", "");
        tree_qqbkg->Branch("Mmiss2_VF1", &Mmiss2_VF1, "Mmiss2_VF1/D");
        for(int i = 0; i < num_qqbkg_update; ++i){
                Mmiss2_VF1 = ((RooRealVar*)(toy_qqbkg->get(i)->find(variable)))->getVal();
                tree_qqbkg -> Fill();
        }

        tree_qqbkg -> AutoSave();


       //oth
        TFile *file_othbkg_pdf  = TFile::Open(Form("%s/pdf/bkgroot/othbkg_pdf.root",pdf_dir.Data()));
        RooWorkspace* othbkg_w = (RooWorkspace*) file_othbkg_pdf -> Get("othbkg_w");
        RooAbsPdf *othbkgPdf = othbkg_w -> pdf("othbkg_pdf");
        RooDataSet *toy_othbkg = othbkgPdf -> generate(RooArgSet(Variable), num_othbkg_update);
        TFile* file_othbkg = new TFile(Form("othbkg_%d.root",mass),"RECREATE");
        TTree* tree_othbkg = new TTree("STagMode199", "");
        tree_othbkg->Branch("Mmiss2_VF1", &Mmiss2_VF1, "Mmiss2_VF1/D");
        for(int i = 0; i < num_othbkg_update; ++i){
                Mmiss2_VF1 = ((RooRealVar*)(toy_othbkg->get(i)->find(variable)))->getVal();
                tree_othbkg -> Fill();
        }

        tree_othbkg -> AutoSave();



	//hadd

	file_sig -> Close();
//	file_bkg -> Close();

	file_qqbkg -> Close();
	file_othbkg -> Close();

	if (nsig_input>0)       system(Form("hadd -f CocktailMC_%d.root sig_%d.root qqbkg_%d.root othbkg_%d.root ",mass,mass,mass,mass));
	else                    system(Form("hadd -f CocktailMC_%d.root qqbkg_%d.root othbkg_%d.root",mass,mass,mass));
system(Form("rm -f sig_%d.root",mass));
system(Form("rm -f qqbkg_%d.root",mass));
system(Form("rm -f othbkg_%d.root",mass));

//system(Form("cd ../CocktailMC && rm -f CocktailMC_%d.root && cp ../IOcheck/CocktailMC_%d.root .",mass,mass));
//system(Form("rm -f CocktailMC_%d.root",mass));
//	system("rm -f bkgNoKL.root");
//	system("rm -f bkgKL.root");
	
	cout << "\n\n\n\tSummary of toy MC generation" << endl;
	cout << "\tExpected Nsig: " << nsig_input << "\tUpdated Nsig: " << nsig_input_update << endl;
//	cout << "\tExpected NbkgNoKL: " << num_bkgNoKL << "\tUpdated NbkgNoKL: " << num_bkgNoKL_update << endl;
//	cout << "\tExpected NbkgKL: " << num_bkgKL << "\tUpdated NbkgKL: " << num_bkgKL_update << endl;
	cout << "\tExpected Nqqbkg: " << num_qqbkg << "\tUpdated Nqqbkg: " << num_qqbkg_update << endl;
        cout << "\tExpected Nothbkg: " << num_othbkg << "\tUpdated Nothbkg: " << num_othbkg_update << endl;
	cout << "\n\n\n" << endl;
}

#endif
