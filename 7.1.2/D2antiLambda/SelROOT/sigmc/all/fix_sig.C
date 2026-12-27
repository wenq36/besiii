void fix_sig(){
	TChain *chain = new TChain ("STagMode199");
	chain->Add("init_cut.root");
   
  	TFile * file = new TFile("fix_sig.root","recreate");
	TTree *tree = chain->CopyTree("myLambda_Chisq_VF1<100&&myLambda_Chisq_VF2<100");

	tree->Write();
  	file->Close();
}

