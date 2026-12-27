void fix_cut(){
	TChain *chain = new TChain ("STagMode199");
	chain->Add("init_cut.root");
   
  	TFile * file = new TFile("init_cut.root","recreate");
	TTree *tree = chain->CopyTree("Emiss_KF>0.35&&NumOfPi0==0&&Mmiss2_KF<0.05&&Mmiss2_KF>-0.05&&Electron_EOP<=1.1&&Electron_EOP>=0.8");

	tree->Write();
  	file->Close();
}


