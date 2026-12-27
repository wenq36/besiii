void fix_cut(){
	TChain *chain = new TChain ("Events");
	chain->Add("all_incs.root");
   
  	TFile * file = new TFile("fix_cut.root","recreate");
	TTree *tree = chain->CopyTree("PrPi_Chisq_v1<100&&PrPi_Chisq_v2<100&&PrPi_Mass_v1<1.130&&PrPi_Mass_v1>1.102&&PrPi_dlOdle>2");

	tree->Write();
  	file->Close();
}


