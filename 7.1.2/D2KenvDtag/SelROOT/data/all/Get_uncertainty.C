#include <string>
#include <vector>
#include <iostream>
#include <TMath.h>
#include <algorithm>
#include <TFile.h>
#include <TTree.h>

#include <TMath.h>
#include "TCut.h"

void Get_uncertainty(){
//========================================================================================
//========================================================================================
	//parameter setting
        TString tree = "STagMode199";


	//TString and TCut//please change your cut
	TString S;
	TString s[100];
        s[0]    = "";
        
	s[1]	= "STag_Chisq<6";
	s[2]	= "M_recoilD<1.870&&M_recoilD>1.861";



	s[99]	= "";


//	ofstream file_efficiency(Form("efficiency_mode%d_%s_%s.txt",mode,year.Data(),type.Data()));
//	file_efficiency << "mass\teff\teff_err" << std::endl;

	
	//


//========================================================================================
//========================================================================================
	cout << "\n\tFinish Create TCut" << endl;

	//Add Root To Chain
        TString str_incs = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/D2KenvDtag/SelROOT/incsmc/all";
	TString str_data = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/D2KenvDtag/SelROOT/data/all";
	TChain *ch_incs = new TChain("STagMode199");
        TChain *ch_data = new TChain("STagMode199");

        ch_data -> Add(Form( "%s/init_cut.root",str_data.Data()));
	ch_incs -> Add(Form( "%s/init_topo*.root",str_incs.Data()));
	cout << "\n\tFinish Add Root To Chain" << endl;	

	//Num
	double num_data[3];
        double num_incs[3];

        for(int i_nocut=0; i_nocut<3; i_nocut++){
             TCut current_cut = ""; 
            for(int i=0; i<100; i++){
                 if(i == i_nocut) continue;
                 current_cut = current_cut && s[i];
		}
        cout<<current_cut<<endl;

            num_data[i_nocut] = ch_data->GetEntries(current_cut);
		}

        for(int i_nocut=0; i_nocut<3; i_nocut++){
             TCut current_cut1 = "";;
            for(int i=0; i<100; i++){
                 if(i == i_nocut) continue;
                 current_cut1 = current_cut1 && s[i];
                }
        cout<<current_cut1<<endl;

            num_incs[i_nocut] = ch_incs->GetEntries(current_cut1);
                }


	cout<< "\n\tFinish Get Num" << endl;

	//cout and save
	double eff_incs;
	double eff_err_incs;
        double eff_data;
	double eff_err_data;

	ofstream file_incs("output/incs.txt");
        ofstream file_data("output/data.txt");
        ofstream file_uncertainty("output/sys_uncertainty.txt");

    file_uncertainty << "\n\tnocut"  << "\teff_incs" <<  "\teff_data"<< "\tuncertainty"<< std::endl;




	for (int i=0;i<3;i++){
		
                                eff_incs = num_incs[0]/num_incs[i];
                                eff_err_incs = sqrt(eff_incs*(1-eff_incs)/num_incs[i]);

                                eff_data = num_data[0]/num_data[i];
                                eff_err_data = sqrt(eff_data*(1-eff_data)/num_data[i]);

			cout << "\n\t" << s[i] << "\tnum_data=" << num_data[i] << "\tefficiency=" << eff_data << "\terr="<< eff_err_data<< endl;
			file_data << "\n\t" << s[i] << "\tnum=" << num_data[i] << "\tefficiency=" << eff_data<< "\terr="<< eff_err_data<< std::endl;

                        cout << "\n\t" << s[i] << "\tnum_incs=" << num_incs[i] << "\tefficiency=" << eff_incs << "\terr="<< eff_err_incs<< endl; 
                        file_incs << "\n\t" << s[i] << "\tnum=" << num_incs[i] << "\tefficiency=" << eff_incs<< "\terr="<< eff_err_incs<< std::endl;

                        file_uncertainty << "\n\t" <<"\t" << s[i] <<"\t" << eff_incs <<"\t"<< eff_data<<"\t"<< (eff_incs-eff_data)/eff_data << std::endl;






		
	}
}
