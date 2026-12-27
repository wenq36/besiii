void fix_cut(){
	TChain *chain = new TChain ("STagMode199");
	chain->Add("init_cut.root");
   
  	TFile * file = new TFile("fix_cut.root","recreate");
	TTree *tree = chain->CopyTree("myLambda_Chisq_VF1<100&&myLambda_Chisq_VF2<100&&myLambda_Mass_VF1<1.130&&myLambda_Mass_VF1>1.102&&myLambda_dlOdle>2&&(myProton_Charge<0||gamma_OthEg<0.1)&&miss_costheta_VF1>-0.8&&miss_costheta_VF1<0.8&&STag_Chisq<6&&M_recoilD_VF1<1.870 && M_recoilD_VF1>1.861");

	tree->Write();
  	file->Close();
}


