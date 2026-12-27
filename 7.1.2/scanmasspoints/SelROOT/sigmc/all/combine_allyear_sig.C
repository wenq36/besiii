void combine_allyear_sig(){

	TString mode = "199";

	//proportion
	double lumi_data_1011 = 2931.8;
	double lumi_data_2224 = 17343;
	double total_1011=50 ;  //total events of 10-11 W as unit
    double total_2224=150;

	double rate= total_2224 / total_1011; 

	double proportion_1011 = rate*lumi_data_1011 / lumi_data_2224 ;
	double proportion_2224 = lumi_data_2224 / lumi_data_2224 ;

	//TChain
	TChain *ch_1011;
	TChain *ch_2224;
	int nentries_1011;
	int nentries_2224;
	ch_1011 = new TChain(Form("STagMode%s",mode.Data()));
	ch_2224 = new TChain(Form("STagMode%s",mode.Data()));

	ch_1011 -> Add(Form( "../10-11/root/init_cut_*.root"));
	ch_2224 -> Add(Form( "../22-24/root/init_cut_*.root"));

	nentries_1011 = ch_1011 -> GetEntries();
	nentries_2224 = ch_2224 -> GetEntries();


	TRandom3 *r0= new TRandom3();
	r0 -> SetSeed(20001105);

	//TFile
	TFile *ofile_1011 = new TFile("init_cut_1011.root","recreate");
	TTree *tree_1011  = ch_1011 -> CloneTree(0);
	for (int j=0;j<nentries_1011;j++){
		double ran = r0 -> Uniform(1);
		if (ran>proportion_1011)  continue;
		ch_1011 -> GetEvent(j);
		tree_1011 -> Fill();
	}
	tree_1011 -> Write();
        ofile_1011 -> Close();

	TFile *ofile_2224 = new TFile("init_cut_2224.root","recreate");
        TTree *tree_2224  = ch_2224 -> CloneTree(0);
        for (int j=0;j<nentries_2224;j++){
                double ran = r0 -> Uniform(1);
                if (ran>proportion_2224)  continue;
                ch_2224 -> GetEvent(j);
                tree_2224 -> Fill();
        }
        tree_2224 -> Write();
        ofile_2224 -> Close();
	
	
}
