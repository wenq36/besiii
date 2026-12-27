#include <string>
#include <vector>
#include <iostream>
#include <TMath.h>
#include <algorithm>
#include <TFile.h>
#include <TTree.h>
#include <TMath.h>
#include "TCut.h"

void Get_Efficiency_multimass(int mode = 3, TString year = "all"){
//========================================================================================
//========================================================================================
	//parameter setting
	TString tree = "199";
	TString type = "sigmc";//sigmc,bkg
	//TString year = "18";//09,12,18,19

	cout << "\n\tRunning tree : " << tree.Data() << ", year = " << year.Data() << ", type = " << type.Data() << endl;

	//TString and TCut//please change your cut
	TString S;
	TString s[100];
//        s[0]    = "After DSTag and Init Cut";
        
	s[1]	= "myLambda_Chisq_VF1<100";
	s[2]	= "myLambda_Chisq_VF2<100";
	s[3]	= "myLambda_Mass_VF1<1.130&&myLambda_Mass_VF1>1.102";

    s[4]    = "myLambda_dlOdle>2";
    s[5]    = "myProton_Charge<0||gamma_OthEg<0.1";	


//	s[6]	= "miss_costheta_VF1>-0.8&&miss_costheta_VF1<0.8";

	s[6]	= "STag_Chisq<6";

	s[99]	= "M_recoilD_VF1<1.870 && M_recoilD_VF1>1.861";


	ofstream file_efficiency(Form("efficiency_mode%d_%s_%s.txt",mode,year.Data(),type.Data()));
	file_efficiency << "mass\teff\teff_err" << std::endl;

	for(int ii=0;ii<15;ii++){
		int mass=50*ii ;
	//	if(mass==750)  mass =740 ; //please change ii<16



		s[0] = "Mass_Chi == " + std::to_string(mass);
	
	//
	TCut cut[100];
	cut[0] =  s[0] ;
	for (int i=1;i<100;i++){
		cut[i] = cut[i-1] && s[i];
	}
	TCut mode_cut = Form("ModeNo==%d",mode);
//========================================================================================
//========================================================================================
	cout << "\n\tFinish Create TCut" << endl;

	//Add Root To Chain
	TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/SelROOT";
	TChain *ch = new TChain(Form("STagMode%s",tree.Data()));
	ch -> Add(Form( "%s/%s/%s/init_cut.root",str_dir.Data(),type.Data(),year.Data() ));
	cout << "\n\tFinish Add Root To Chain" << endl;	

	//Num
	double num_all;
	double lumi_data_1011 = 2931.8;
        double lumi_data_22 = 17343;
	double gen_peryear = 1500000;
	double BF_0 = 0.03947, BF_1  = 0.144, BF_3 = 0.0822;
	double BF_all = BF_0 + BF_1 + BF_3;
	if (mode==0)	gen_peryear = gen_peryear * BF_0 / BF_all;
	if (mode==1)    gen_peryear = gen_peryear * BF_1 / BF_all;
	if (mode==3)    gen_peryear = gen_peryear * BF_3 / BF_all;
	if (type == "sigmc"){
		if (year == "all")	num_all = gen_peryear*lumi_data_1011/lumi_data_22 + gen_peryear;
		else 			num_all = gen_peryear;
	}
	double num[100];
	for (int i=0;i<100;i++){
		num[i] = ch->GetEntries(cut[i]&&mode_cut);
	}

	cout << "\n\tFinish Get Num" << endl;

	//cout and save
	double eff, eff_err;
	ofstream file_output(Form("eff/mode%d_%s_%s_%d.txt",mode,year.Data(),type.Data(),mass));
	ofstream file_copy(Form("eff/copy/copy_mode%d_%s_%s_%d.txt",mode,year.Data(),type.Data(),mass));
	for (int i=0;i<100;i++){
		if (s[i] != ""){
			cout << "\n\t" << s[i] << "\n\tnum=" << num[i] << "\tefficiency=" << num[i]/num_all << endl;
			file_output << "\n\t" << s[i] << "\n\tnum=" << num[i] << "\tefficiency=" << num[i]/num_all << std::endl;
			TString copy = Form("%.5f%%",100*num[i]/num_all);
			//TString copy = Form("%e",num[i]/num_all);
			file_copy << copy << std::endl;
			if (i==99){
				eff = num[i]/num_all;
                                eff_err = sqrt(eff*(1-eff)/num_all);
			}
		}
	}
  file_efficiency << mass << "\t" << eff << "\t" << eff_err << std::endl;
	cout << "\n\t[final efficiency]: " << eff << " +/- " << eff_err << std::endl;
}
}
