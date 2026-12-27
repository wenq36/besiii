#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <TChain.h>
#include <TFile.h>
#include <TTree.h>
#include <TMath.h>
#include <TH1.h>
#include <TH2.h>
#include <algorithm>
#include "/besfs10/groups/nphy/users/lizhj37/7.1.2/DSTagROOT/SingleTag_mBCdelE_Selection.C"

using namespace std;

typedef std::vector<int> Vint;
typedef std::vector<double> Vdouble;
typedef std::vector<string> Vstring;
const double xmass[5] = {0.000511, 0.105658, 0.139570,0.493677, 0.938272};//0=electron 1=muon 2=pion 3=kaon 4=proton 

double get_Momentum(double *p);
double get_Mass2(double *p);
double get_Mass(double *p);

void scanmasspoints(TString type = "sigmc", TString year = "10-11", TString file_name = "77"){

	TString Ana = "scanmasspoints";
	TString   file_int     = Form("ana_%s.root",file_name.Data());
	//TString   file_int     = Form("ana_*.root");
        TString   file_out = Form("init_cut_%s.root",file_name.Data());

	cout << "\n\ttype: " << type.Data() << "\tyear: " << year.Data() << endl;
	cout << "\tinput  file: " << file_int.Data() << "\n\toutput file: " << file_out.Data() << endl;  

//----------------------------
	bool      mode_set[9]   =
        //0     1       3       200     201     202     203     204     205
        {1,     1,      1,      0,      0,      0,      0,      0,      0       };

	int N_set = 0;
        for (int i=0;i<9;i++){
                if (mode_set[i])        N_set++;
        }

	const int ncomb         = N_set; 
	
	int   mode_all[9]           =
        {0,     1,      3,      200,    201,    202,    203,    204,    205};
	
	int   mode[ncomb];
        int ncomb_i = 0;
        for (int i=0;i<9;i++){
                if (mode_set[i]){
                        mode[ncomb_i]           = mode_all[i];
                        ncomb_i++;
                }
        }

        cout << "--------------->[STagMode]: ";
        for (int i=0;i<ncomb;i++){
                cout << " " << mode[i];
        }
        cout << endl;
//----------------------------
	
	//for input chain //for faster speed to run
	auto activeBranchName = {
        "RunNo",
        "EventNo",
		"ModeNo",
		"indexmc",
        "pdgid",
        "motheridx",
		"STagMode_truth",
        "NumOf*",
        "STag_*",
        "Lambda_*",
        "Proton_*",  
		"LooseTrack_*",             
		"Gamma_*",
		"Pion_*",
		"ID_truth",
		"Num_truth",
//		"Pi0_*",
//		"OmegaToPiPiPi0_*",

        };

	//for output tree //skim the output file
	auto deactiveBranchName = {
                  "NumOf*",
                  "STag_Pi0_*",
				  "STag_p4_Pion*",
                "Gamma_*",
                  "Pion_*",
//                "Pi0_*",
//                "OmegaToPiPiPi0_*",

        };

	//TChain 
	cout << "\n\tStart Reading File\n\tloading..." << endl;
	TString str_dir_lizhj37 = "/besfs10/groups/nphy/users/lizhj37/7.1.2";
        TString str_dir = "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2";
	TChain *ch[ncomb];
	int nentries[ncomb];
	for (int i=0;i<ncomb;i++){
		if (type=="sideband" || type=="toydata")
                        ch[i] = new TChain(Form("STagMode%d",mode[i]));
		else
			ch[i] = new TChain(Form("Sig/STagMode%d",mode[i]));
		if (type == "sigmc")
			ch[i] -> Add(Form("%s/%s/sigmc/%s/job_ana/root/%s",str_dir.Data(),Ana.Data(),year.Data(),file_int.Data()));
		else if (type == "sigmc_phsp")
                        ch[i] -> Add(Form("%s/%s/SigMC_PHSP/%s/job_ana/root/%s",str_dir.Data(),Ana.Data(),year.Data(),file_int.Data()));
		else if (type == "D0ToOmegaG")
			ch[i] -> Add(Form("%s/%s/D0ToOmegaG/%s/job_ana/root/%s",str_dir.Data(),Ana.Data(),year.Data(),file_int.Data()));
		else
			ch[i] -> Add(Form("%s/DSTagROOT/%s/%s/root/%s",str_dir_lizhj37.Data(),type.Data(),year.Data(),file_int.Data()));

		nentries[i] = ch[i] -> GetEntries();
		//cout << nentries[i] << endl;

		// Deactivate branches
		ch[i] -> SetBranchStatus("*", 0);
		// Activate
		for (auto branch : activeBranchName)
                        ch[i] -> SetBranchStatus(branch, 1);

	}
	cout << "\tFinished Reading File" << endl;

	//prepare for reading branch
	const int MAXN = 10000;//最大事例数
	//STag
	double STag_p4_KF[4];
        double STag_BeamE;
	int STagMode_truth;
	double STag_deltaE,STag_mBC;
	double STag_Pi0_UnConMass,STag_Pi0_Chisq;
	double STag_Pi0_Mass,STag_Pi0_Chisq_KF;
	double STag_Ks_Mass_v1,STag_Ks_Chisq_v1,STag_Ks_dl,STag_Ks_dle;
             

	//signal
	int NumOfGoodTrack;
	int NumOfChargeTrack;
//	int NumOfOmegaToPiPiPi0;
//	double OmegaToPiPiPi0_Chisq_KF[MAXN],OmegaToPiPiPi0_pi0Mass[MAXN],OmegaToPiPiPi0_Mass[MAXN];
//	double OmegaToPiPiPi0_p4_KF[MAXN][4];
//	int OmegaToPiPiPi0_Gam1_TrkID[MAXN],OmegaToPiPiPi0_Gam2_TrkID[MAXN];
//
       //gamma
	int NumOfGamma;
	double Gamma_p4[MAXN][4];
	int Gamma_TrkID[MAXN];


    //pi0

//	int NumOfPi0;
//	int Pi0_HighGam_TrkID[MAXN],Pi0_LowGam_TrkID[MAXN];
//	double Pi0_Mass[MAXN],Pi0_Chisq_KF[MAXN];
//	double Pi0_p4_KF[MAXN][4];

//pion
	int NumOfPion;
	int Pion_Charge[MAXN];
//	double Pion_p4[MAXN][4];



//proton
        int NumOfProton;       
        int Proton_Charge[MAXN];
	double Proton_p4[MAXN][4];
	double Proton_Energy[MAXN];
	double Proton_PID[MAXN][5];

//Lambada
        int NumOfLambda;  
        double Lambda_p4_KF[MAXN][4];
        double Lambda_p4[MAXN][4];
		double Lambda_p4_VF1[MAXN][4];
		double Lambda_p4_VF2[MAXN][4];
        double Lambda_dl[MAXN];
        double Lambda_dle[MAXN];
        double Lambda_dlOdle[MAXN];
        double Lambda_Chisq_KF[MAXN];
        double Lambda_Mass[MAXN];
        int    Lambda_Pr_TrkID[MAXN];
        int    Lambda_Pi_TrkID[MAXN];
        int    Lambda_Pr_Charge[MAXN];
        int    Lambda_Pi_Charge[MAXN];
        double Lambda_Chisq_VF1[MAXN];
        double Lambda_Chisq_VF2[MAXN];
        double Lambda_Mass_VF1[MAXN];
        double Lambda_Mass_VF2[MAXN];
        double Lambda_Mass_KF[MAXN];


    //LooseTrack
	int NumOfLooseTrack;
	int LooseTrack_TrkID[MAXN];
	int LooseTrack_Charge[MAXN];
	double LooseTrack_Energy[MAXN];
	double LooseTrack_p4[MAXN][4];

	//for new add branch

	//gamma
	double gamma_OthMax,gamma_OthEg;
//	double omega_Chisq_KF,omega_pi0Mass_KF,omega_Mass_MinChisq,omega_Momentum_KF;
	
	//miss
	double Total_p4[4],Miss_p4_KF[4];
	double Emiss_KF,Pmiss_KF,Umiss_KF,Mmiss2_KF;
	double miss_costheta_KF;
	double Miss_p4[4];
	double Miss_p4_VF1[4];
	double Emiss,Pmiss,Umiss,Mmiss2;
	double miss_costheta;
	double miss_costheta_VF1;
	double Emiss_VF1,Pmiss_VF1,Umiss_VF1,Mmiss2_VF1;
//	double omega_p4_temp[4];
//	double pi0_Chisq_KF;
//	double omega_Mass_MinDelta,omega_pi0Mass,omega_Momentum;
  
//recoil D
  double recoilD_p4_VF1[4];
  double E_recoilD_VF1,P_recoilD_VF1,U_recoilD_VF1,M_recoilD_VF1;

  //recoil Lambda
  double recoilLambda_p4_VF1[4];
  double E_recoilLambda_VF1,P_recoilLambda_VF1,U_recoilLambda_VF1,M_recoilLambda_VF1;

//myproton

	    int    myProton_Charge;
		double myProton_p4[4];
		double myProton_Energy;
		//double myProton_PID[5];
		double myProton_EOP;
		double myProton_Momentum; 

	//myLambda
        double myLambda_dl;
        double myLambda_dle;
        double myLambda_dlOdle;
        double myLambda_Chisq_KF;
        double myLambda_Mass;
        int    myLambda_Pr_TrkID;
        int    myLambda_Pi_TrkID;
        int    myLambda_Pr_Charge;
        int    myLambda_Pi_Charge;
        double myLambda_Chisq_VF1;
        double myLambda_Chisq_VF2;
        double myLambda_Mass_VF1;
        double myLambda_Mass_VF2;
        double myLambda_Mass_KF;

    //select different mass point
    int pdgid[MAXN];
	int indexmc;
	int Mass_Chi;
    //mypion
	    int   myPion_Charge;

	int iyear;
	int itype;

	TRandom3 *r0= new TRandom3();
	r0 -> SetSeed(20001105);
	double ran;
	
	//construct
	TTree *tree[ncomb];
	TList *list = new TList();
	int total_events = 0;
	for (int i=0;i<ncomb;i++){
		cout << "\n\t===>Mode "<<mode[i]<<": Start init cut, construct variable and Fill tree\n\tentries are : " << nentries[i] << " ! oh my god ! too much !" << "\n\tloading...loading...zzzzzz\n" << endl;
		
		//STag
		ch[i] -> SetBranchAddress("STag_BeamE",&STag_BeamE);
                ch[i] -> SetBranchAddress("STag_p4_KF",STag_p4_KF);
		ch[i] -> SetBranchAddress("STagMode_truth",&STagMode_truth);
		ch[i] -> SetBranchAddress("STag_deltaE",&STag_deltaE);
		ch[i] -> SetBranchAddress("STag_mBC",&STag_mBC);
		if (mode[i]==1){
			ch[i] -> SetBranchAddress("STag_Pi0_UnConMass",&STag_Pi0_UnConMass);
			ch[i] -> SetBranchAddress("STag_Pi0_Chisq",&STag_Pi0_Chisq);
		}
		if (mode[i]==201 || mode[i]==203){
			ch[i] -> SetBranchAddress("STag_Pi0_Mass",&STag_Pi0_Mass);
                	ch[i] -> SetBranchAddress("STag_Pi0_Chisq_KF",&STag_Pi0_Chisq_KF);
		}
		if (mode[i]==202 || mode[i]==203 || mode[i]==204){
			ch[i] -> SetBranchAddress("STag_Ks_Mass_v1",&STag_Ks_Mass_v1);
			ch[i] -> SetBranchAddress("STag_Ks_Chisq_v1",&STag_Ks_Chisq_v1);
			ch[i] -> SetBranchAddress("STag_Ks_dl",&STag_Ks_dl);
			ch[i] -> SetBranchAddress("STag_Ks_dle",&STag_Ks_dle);
		}

		//signal
		ch[i] -> SetBranchAddress("NumOfGoodTrack",&NumOfGoodTrack);
		ch[i] -> SetBranchAddress("NumOfChargeTrack",&NumOfChargeTrack);
                ch[i] -> SetBranchAddress("NumOfLambda",&NumOfLambda);						
                ch[i] -> SetBranchAddress("Lambda_p4_KF",Lambda_p4_KF);
                ch[i] -> SetBranchAddress("Lambda_p4",Lambda_p4);
                ch[i] -> SetBranchAddress("Lambda_p4_VF1",Lambda_p4_VF1);
	            ch[i] -> SetBranchAddress("Lambda_p4_VF2",Lambda_p4_VF2);							
                ch[i] -> SetBranchAddress("Lambda_Mass",Lambda_Mass);
                ch[i] -> SetBranchAddress("Lambda_Chisq_KF",Lambda_Chisq_KF);
                ch[i] -> SetBranchAddress("Lambda_dlOdle",Lambda_dlOdle);
                ch[i] -> SetBranchAddress("Lambda_dle",Lambda_dle);
                ch[i] -> SetBranchAddress("Lambda_dl",Lambda_dl);
                ch[i] -> SetBranchAddress("Lambda_Pr_TrkID",Lambda_Pr_TrkID);
                ch[i] -> SetBranchAddress("Lambda_Pi_TrkID",Lambda_Pi_TrkID);
                ch[i] -> SetBranchAddress("Lambda_Pr_Charge",Lambda_Pr_Charge);
                ch[i] -> SetBranchAddress("Lambda_Chisq_VF1",Lambda_Chisq_VF1);
                ch[i] -> SetBranchAddress("Lambda_Chisq_VF2",Lambda_Chisq_VF2);
                ch[i] -> SetBranchAddress("Lambda_Pi_Charge",Lambda_Pi_Charge);
                ch[i] -> SetBranchAddress("Lambda_Mass_VF1",Lambda_Mass_VF1);
                ch[i] -> SetBranchAddress("Lambda_Mass_VF2",Lambda_Mass_VF2);
                ch[i] -> SetBranchAddress("Lambda_Mass_KF",Lambda_Mass_KF);

                ch[i] -> SetBranchAddress("NumOfProton",&NumOfProton);
                ch[i] -> SetBranchAddress("Proton_Charge",Proton_Charge);
		     	ch[i] -> SetBranchAddress("Proton_p4",Proton_p4);	
  	            ch[i] -> SetBranchAddress("Proton_PID",Proton_PID);
		        ch[i] -> SetBranchAddress("Proton_Energy",Proton_Energy);

		ch[i] -> SetBranchAddress("NumOfLooseTrack",&NumOfLooseTrack);
		ch[i] -> SetBranchAddress("LooseTrack_TrkID",LooseTrack_TrkID);	
		ch[i] -> SetBranchAddress("LooseTrack_Charge",LooseTrack_Charge);
		ch[i] -> SetBranchAddress("LooseTrack_Energy",LooseTrack_Energy);
		ch[i] -> SetBranchAddress("LooseTrack_p4",LooseTrack_p4);
		

		ch[i] -> SetBranchAddress("pdgid",pdgid);	
		ch[i] -> SetBranchAddress("indexmc",&indexmc);	
/*
		ch[i] -> SetBranchAddress("NumOfOmegaToPiPiPi0",&NumOfOmegaToPiPiPi0);
		ch[i] -> SetBranchAddress("OmegaToPiPiPi0_Chisq_KF",OmegaToPiPiPi0_Chisq_KF);
		ch[i] -> SetBranchAddress("OmegaToPiPiPi0_pi0Mass",OmegaToPiPiPi0_pi0Mass);
		ch[i] -> SetBranchAddress("OmegaToPiPiPi0_Mass",OmegaToPiPiPi0_Mass);
		ch[i] -> SetBranchAddress("OmegaToPiPiPi0_p4_KF",OmegaToPiPiPi0_p4_KF);
		ch[i] -> SetBranchAddress("OmegaToPiPiPi0_Gam1_TrkID",OmegaToPiPiPi0_Gam1_TrkID);
                ch[i] -> SetBranchAddress("OmegaToPiPiPi0_Gam2_TrkID",OmegaToPiPiPi0_Gam2_TrkID);
*/		ch[i] -> SetBranchAddress("NumOfGamma",&NumOfGamma);
		ch[i] -> SetBranchAddress("Gamma_p4",Gamma_p4);
		ch[i] -> SetBranchAddress("Gamma_TrkID",Gamma_TrkID);
/*		ch[i] -> SetBranchAddress("NumOfPi0",&NumOfPi0);
		ch[i] -> SetBranchAddress("Pi0_HighGam_TrkID",Pi0_HighGam_TrkID);
		ch[i] -> SetBranchAddress("Pi0_LowGam_TrkID",Pi0_LowGam_TrkID);
		ch[i] -> SetBranchAddress("Pi0_Mass",Pi0_Mass);
		ch[i] -> SetBranchAddress("Pi0_Chisq_KF",Pi0_Chisq_KF);
		ch[i] -> SetBranchAddress("Pi0_p4_KF",Pi0_p4_KF);
*///		ch[i] -> SetBranchAddress("NumOfPion",&NumOfPion);
//		ch[i] -> SetBranchAddress("Pion_Charge",Pion_Charge);
//		ch[i] -> SetBranchAddress("Pion_p4",Pion_p4);

		//TTree *tree  = ch[i] -> CloneTree(0);
		tree[i]  = ch[i] -> CloneTree(0);

/*		tree[i]->Branch("gamma_OthMax",&gamma_OthMax,"gamma_OthMax/D");
		tree[i]->Branch("gamma_OthEg",&gamma_OthEg,"gamma_OthEg/D");
		tree[i]->Branch("omega_Chisq_KF",&omega_Chisq_KF,"omega_Chisq_KF/D");
		tree[i]->Branch("omega_pi0Mass_KF",&omega_pi0Mass_KF,"omega_pi0Mass_KF/D");
		tree[i]->Branch("omega_Mass_MinChisq",&omega_Mass_MinChisq,"omega_Mass_MinChisq/D");
		tree[i]->Branch("omega_Momentum_KF",&omega_Momentum_KF,"omega_Momentum_KF/D");
*/		tree[i]->Branch("Emiss_KF",&Emiss_KF,"Emiss_KF/D");
		tree[i]->Branch("Pmiss_KF",&Pmiss_KF,"Pmiss_KF/D");
		tree[i]->Branch("Umiss_KF",&Umiss_KF,"Umiss_KF/D");
		tree[i]->Branch("Mmiss2_KF",&Mmiss2_KF,"Mmiss2_KF/D");
		tree[i]->Branch("miss_costheta_KF",&miss_costheta_KF,"miss_costheta_KF/D");
	    tree[i]->Branch("Emiss_VF1",&Emiss_VF1,"Emiss_VF1/D");
        tree[i]->Branch("Pmiss_VF1",&Pmiss_VF1,"Pmiss_VF1/D");
        tree[i]->Branch("Umiss_VF1",&Umiss_VF1,"Umiss_VF1/D");
        tree[i]->Branch("Mmiss2_VF1",&Mmiss2_VF1,"Mmiss2_VF1/D");
		tree[i]->Branch("miss_costheta_VF1",&miss_costheta_VF1,"miss_costheta_VF1/D");
/*		tree[i]->Branch("omega_Mass_MinDelta",&omega_Mass_MinDelta,"omega_Mass_MinDelta/D");
		tree[i]->Branch("omega_pi0Mass",&omega_pi0Mass,"omega_pi0Mass/D");
		tree[i]->Branch("pi0_Chisq_KF",&pi0_Chisq_KF,"pi0_Chisq_KF/D");
		tree[i]->Branch("omega_Momentum",&omega_Momentum,"omega_Momentum/D");
*/		tree[i]->Branch("Emiss",&Emiss,"Emiss/D");
        tree[i]->Branch("Pmiss",&Pmiss,"Pmiss/D");
        tree[i]->Branch("Umiss",&Umiss,"Umiss/D");
        tree[i]->Branch("Mmiss2",&Mmiss2,"Mmiss2/D");
		tree[i]->Branch("miss_costheta",&miss_costheta,"miss_costheta/D");
                tree[i]->Branch("myLambda_dl",&myLambda_dl,"myLambda_/D");
                tree[i]->Branch("myLambda_dle",&myLambda_dle,"myLambda_dle/D");
                tree[i]->Branch("myLambda_dlOdle",&myLambda_dlOdle,"myLambda_dlOdle/D");
                tree[i]->Branch("myLambda_Chisq_KF",&myLambda_Chisq_KF,"myLambda_Chisq_KF/D");
                tree[i]->Branch("myLambda_Mass",&myLambda_Mass,"myLambda_Mass/D");
                tree[i]->Branch("myLambda_Pr_TrkID",&myLambda_Pr_TrkID,"myLambda_Pr_TrkID/I");
                tree[i]->Branch("myLambda_Pi_TrkID",&myLambda_Pi_TrkID,"myLambda_Pi_TrkID/I");
                tree[i]->Branch("myLambda_Pr_Charge",&myLambda_Pr_Charge,"myLambda_Pr_Charge/I");
                tree[i]->Branch("myLambda_Pi_Charge",&myLambda_Pi_Charge,"myLambda_Pi_Charge/I");
                tree[i]->Branch("myLambda_Chisq_VF1",&myLambda_Chisq_VF1,"myLambda_Chisq_VF1/D");
                tree[i]->Branch("myLambda_Chisq_VF2",&myLambda_Chisq_VF2,"myLambda_Chisq_VF2/D");
                tree[i]->Branch("myLambda_Mass_VF1",&myLambda_Mass_VF1,"myLambda_Mass_VF1/D");
                tree[i]->Branch("myLambda_Mass_VF2",&myLambda_Mass_VF2,"myLambda_Mass_VF2/D");
                tree[i]->Branch("myLambda_Mass_KF",&myLambda_Mass_KF,"myLambda_Mass_KF/D");
                tree[i]->Branch("gamma_OthEg",&gamma_OthEg,"gamma_OthEg/D");

				//proton
		tree[i]->Branch("myProton_Charge",&myProton_Charge,"myProton_Charge/I");
		tree[i]->Branch("myProton_EOP",&myProton_EOP,"myProton_EOP/D");
		tree[i]->Branch("myProton_Energy",&myProton_Energy,"myProton_Energy/D");
	//    tree[i]->Branch("myProton_PID",myProton_PID,"myProton_PID/D");
		tree[i]->Branch("myProton_p4",myProton_p4,"myProton_p4/D");

	    tree[i]->Branch("E_recoilD_VF1",&E_recoilD_VF1,"E_recoilD_VF1/D");
        tree[i]->Branch("P_recoilD_VF1",&P_recoilD_VF1,"P_recoilD_VF1/D");
        tree[i]->Branch("U_recoilD_VF1",&U_recoilD_VF1,"U_recoilD_VF1/D");
        tree[i]->Branch("M_recoilD_VF1",&M_recoilD_VF1,"M_recoilD_VF1/D");

	    tree[i]->Branch("E_recoilLambda_VF1",&E_recoilLambda_VF1,"E_recoilLambda_VF1/D");
        tree[i]->Branch("P_recoilLambda_VF1",&P_recoilLambda_VF1,"P_recoilLambda_VF1/D");
        tree[i]->Branch("U_recoilLambda_VF1",&U_recoilLambda_VF1,"U_recoilLambda_VF1/D");
        tree[i]->Branch("M_recoilLambda_VF1",&M_recoilLambda_VF1,"M_recoilLambda_VF1/D");
           
		tree[i]->Branch("Mass_Chi",&Mass_Chi,"Mass_Chi/I");        
		
		tree[i]->Branch("iyear",&iyear,"iyear/I");
		tree[i]->Branch("itype",&itype,"itype/I");

		int nentries_temp = 0;
		for (int ientry = 0; ientry < nentries[i]; ientry++){

			ch[i] -> GetEvent(ientry);

			if(ientry==Int_t(nentries[i]*0.1)) cout<<"*******************************Mode "<<mode[i]<<" completed 10%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.2)) cout<<"*******************************Mode "<<mode[i]<<" completed 20%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.3)) cout<<"*******************************Mode "<<mode[i]<<" completed 30%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.4)) cout<<"*******************************Mode "<<mode[i]<<" completed 40%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.5)) cout<<"*******************************Mode "<<mode[i]<<" completed 50%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.6)) cout<<"*******************************Mode "<<mode[i]<<" completed 60%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.7)) cout<<"*******************************Mode "<<mode[i]<<" completed 70%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.8)) cout<<"*******************************Mode "<<mode[i]<<" completed 80%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*0.9)) cout<<"*******************************Mode "<<mode[i]<<" completed 90%"<<"**************************************"<<endl;
                	if(ientry==Int_t(nentries[i]*1-1)) cout<<"*******************************Mode "<<mode[i]<<" completed !!!"<<"**************************************"<<endl;


			//warning!!!
			//it has 80x D0D0, but I only want 40x (and I have ran 80x ...)
			//if you rerun D0D0 for 40x, remember to delete the next 4 lines
			//if (type=="D0D0"){
			//	ran = r0 -> Uniform(1);
			//	if (ran > 40./80.)  continue;
			//}

			if (type!="data" && type != "semidata" && type!="sigmc" && type!="sigmc_phsp" && type!="toydata" && type!= "Bhabha" && type!="dimu" && type!="digamma"){
                        //	ran = r0 -> Uniform(1);
                        //	if (ran > 1./40.)  continue; //if you only want 1x ...
                        }

			//iyear
			if 	(year=="10-11")	iyear = 1011;
			else if	(year=="22")	iyear = 22;
			else			iyear = -1;

			//itype
			if 	(type=="sigmc" || type=="sigmc_phsp")		itype = 0;
			else if (type=="D0D0")		itype = 1;
			else if (type=="D+D-")          itype = 2;
			else if (type=="nonDD")		itype = 3;
			else if (type=="RR1S")		itype = 4;
			else if (type=="RR2S")		itype = 5;
			else if (type=="qq")		itype = 6;
			else if (type=="Bhabha")	itype = 7;
			else if (type=="dimu")		itype = 8;
			else if (type=="ditau")		itype = 9;
			else if (type=="digamma")	itype = 10;
			else				itype = 99;

			//only for signal mc
			if (type=="sigmc" || type=="sigmc_phsp"){
				if (STagMode_truth!=mode[i])    continue;
			}

/*
			//STag cut
			if (mode[i]==0){
				if(!(STag_deltaE>-0.029&&STag_deltaE<0.027))	continue;
			}
			if (mode[i]==1){
                                if(!(STag_deltaE>-0.069&&STag_deltaE<0.038&&STag_Pi0_UnConMass>0.115&&STag_Pi0_UnConMass<0.15&&STag_Pi0_Chisq<100))    continue;
                        }
			if (mode[i]==3){
                                if(!(STag_deltaE>-0.031&&STag_deltaE<0.028))    continue;
                        }
			if (mode[i]==200){
                                if(!(STag_deltaE>-0.027&&STag_deltaE<0.025))    continue;
                        }
			if (mode[i]==201){
                                if(!(STag_deltaE>-0.062&&STag_deltaE<0.034&&STag_Pi0_Mass>0.115&&STag_Pi0_Mass<0.15&&STag_Pi0_Chisq_KF<100))    continue;
                        }
			if (mode[i]==202){
                                if(!(STag_deltaE>-0.025&&STag_deltaE<0.025&&STag_Ks_Mass_v1>0.487&&STag_Ks_Mass_v1<0.511&&STag_Ks_Chisq_v1<100&&(STag_Ks_dl/STag_Ks_dle>2)))    continue;
                        }
			if (mode[i]==203){
                                if(!(STag_deltaE>-0.073&&STag_deltaE<0.041&&STag_Pi0_Mass>0.115&&STag_Pi0_Mass<0.15&&STag_Pi0_Chisq_KF<100&&STag_Ks_Mass_v1>0.487&&STag_Ks_Mass_v1<0.511&&STag_Ks_Chisq_v1<100&&(STag_Ks_dl/STag_Ks_dle>2)))    continue;
                        }
			if (mode[i]==204){
                                if(!(STag_deltaE>-0.033&&STag_deltaE<0.030&&STag_Ks_Mass_v1>0.487&&STag_Ks_Mass_v1<0.511&&STag_Ks_Chisq_v1<100&&(STag_Ks_dl/STag_Ks_dle>2)))    continue;
                        }
			if (mode[i]==205){
                                if(!(STag_deltaE>-0.023&&STag_deltaE<0.020))    continue;
                        }
			if (mode[i]<200 && type!="sideband"){
                                if(!(STag_mBC>1.858&&STag_mBC<1.874))    continue;
                        }
			if (mode[i]>=200 && type!="sideband"){
                                if(!(STag_mBC>1.8628&&STag_mBC<1.8788))    continue;
                        }
*/
			//mBC, delE selection of single tag
			if ( !SingleTag_mBCdelE_Selection(mode[i],STag_mBC,STag_deltaE) )	continue;

	    //init cut1   
			if ( !(NumOfLambda==1) )	continue;	 

			//select good omega 
/*			int GoodOmega_index = -1;
			double MinChisq = 1e8;
			for (int ii=0;ii<NumOfOmegaToPiPiPi0;ii++){
				if (OmegaToPiPiPi0_Chisq_KF[ii] < MinChisq){
					MinChisq = OmegaToPiPiPi0_Chisq_KF[ii];
					GoodOmega_index = ii;

					omega_Chisq_KF = OmegaToPiPiPi0_Chisq_KF[ii];
					omega_pi0Mass_KF = OmegaToPiPiPi0_pi0Mass[ii];
					omega_Mass_MinChisq = OmegaToPiPiPi0_Mass[ii];
					omega_Momentum_KF = get_Momentum(OmegaToPiPiPi0_p4_KF[ii]);
				}
			}
*/

			//Total_p4[4] = {0.011*2*STag_BeamE,0,0,2*STag_BeamE};
			Total_p4[0] = 0.011*2*STag_BeamE;
			Total_p4[1] = 0;
			Total_p4[2] = 0;
			Total_p4[3] = 2*STag_BeamE;

            //miss information
			//for KF
			for (int ii=0;ii<4;ii++){
                                Miss_p4_KF[ii] = Total_p4[ii] - STag_p4_KF[ii] - Lambda_p4_KF[0][ii];
                        }
			Emiss_KF = Miss_p4_KF[3];
			Pmiss_KF = get_Momentum(Miss_p4_KF);
			Umiss_KF = Emiss_KF - Pmiss_KF;
			Mmiss2_KF = get_Mass2(Miss_p4_KF);
			miss_costheta_KF = Miss_p4_KF[2] / Pmiss_KF;	
			
            //for miss
			for (int ii=0;ii<4;ii++){
                                Miss_p4[ii] = Total_p4[ii] - STag_p4_KF[ii] - Lambda_p4[0][ii];
                        }
			Emiss = Miss_p4[3];
                        Pmiss = get_Momentum(Miss_p4);
                        Umiss = Emiss - Pmiss;
                        Mmiss2 = get_Mass2(Miss_p4);
			miss_costheta = Miss_p4[2] / Pmiss;				

            //for VF
			for (int ii=0;ii<4;ii++){
                                Miss_p4_VF1[ii] = Total_p4[ii] - STag_p4_KF[ii] - Lambda_p4_VF1[0][ii];
                        }
			Emiss_VF1 = Miss_p4_VF1[3];
                        Pmiss_VF1 = get_Momentum(Miss_p4_VF1);
                        Umiss_VF1 = Emiss_VF1 - Pmiss_VF1;
                        Mmiss2_VF1 = get_Mass2(Miss_p4_VF1);
			miss_costheta_VF1 = Miss_p4_VF1[2] / Pmiss_VF1;

          //for recoilD_p4 VF1
			for (int ii=0;ii<4;ii++){
                                recoilD_p4_VF1[ii] = Total_p4[ii] - STag_p4_KF[ii] ;
                        }
			E_recoilD_VF1 = recoilD_p4_VF1[3];
                        P_recoilD_VF1 = get_Momentum(recoilD_p4_VF1);
                        U_recoilD_VF1 = E_recoilD_VF1 - P_recoilD_VF1;
                        M_recoilD_VF1 = get_Mass(recoilD_p4_VF1); 
			

                    //for recoilLambda_p4 VF1
			for (int ii=0;ii<4;ii++){
				recoilLambda_p4_VF1[ii] = Total_p4[ii] - STag_p4_KF[ii] +  Miss_p4_VF1[ii] ;
		}
        E_recoilLambda_VF1 = recoilLambda_p4_VF1[3];
		P_recoilLambda_VF1 = get_Momentum(recoilLambda_p4_VF1);
		U_recoilLambda_VF1 = E_recoilLambda_VF1 - P_recoilLambda_VF1;
		M_recoilLambda_VF1 = get_Mass(recoilLambda_p4_VF1); 		
             
		


        //myLambda
        myLambda_dl=Lambda_dl[0];
        myLambda_dle=Lambda_dle[0];
        myLambda_dlOdle=Lambda_dlOdle[0];
        myLambda_Chisq_KF=Lambda_Chisq_KF[0];
        myLambda_Mass=Lambda_Mass[0];
        myLambda_Pr_TrkID=Lambda_Pr_TrkID[0];
        myLambda_Pi_TrkID=Lambda_Pi_TrkID[0];
        myLambda_Pr_Charge=Lambda_Pr_Charge[0];
        myLambda_Pi_Charge=Lambda_Pi_Charge[0];
        myLambda_Chisq_VF1=Lambda_Chisq_VF1[0];
        myLambda_Chisq_VF2=Lambda_Chisq_VF2[0];
        myLambda_Mass_VF1=Lambda_Mass_VF1[0];
        myLambda_Mass_VF2=Lambda_Mass_VF2[0];
        myLambda_Mass_KF=Lambda_Mass_KF[0]; 
		        

            //select myProton
			int GoodProton_index = -1;
			for(int ii=0;ii<NumOfLooseTrack;ii++){
				if (LooseTrack_TrkID[ii] == Lambda_Pr_TrkID[0])
				GoodProton_index = ii;
			}

			for(int ii=0;ii<4;ii++){
			         myProton_p4[ii] = LooseTrack_p4[GoodProton_index][ii];
			}
			myProton_Charge = LooseTrack_Charge[GoodProton_index];
			myProton_Energy = LooseTrack_Energy[GoodProton_index];
			myProton_EOP = myProton_Energy / myProton_Momentum;
			myProton_Momentum = get_Momentum(myProton_p4);



           //select myPion
			int GoodPion_index = -1;
			for(int ii=0;ii<NumOfLooseTrack;ii++){
				if (LooseTrack_TrkID[ii] == Lambda_Pi_TrkID[0])
				GoodPion_index = ii;
			}

			myPion_Charge = LooseTrack_Charge[GoodPion_index];


			//init cut2   
			if ( !((myPion_Charge+myProton_Charge)==0) )	continue;	 
       
			//select good omega (no KF fit for omega)
	/*		int GoodPi0_index = -1;
			double MinDelta = 1e8;
			double Pi0_MinChisq = 1e8;
			for (int ii=0;ii<NumOfPi0;ii++){
				for (int jj=0;jj<4;jj++)	omega_p4_temp[jj] = Pion_p4[0][jj] + Pion_p4[1][jj] + Pi0_p4_KF[ii][jj];
				double omega_Mass_temp = get_Mass(omega_p4_temp);
				double omega_pi0Mass_temp = Pi0_Mass[ii];
				//double DeltaMass = sqrt(pow(omega_Mass_temp-0.78266,2) + pow(omega_pi0Mass_temp-0.1349768,2));
				//if (DeltaMass<MinDelta){
				//	MinDelta = DeltaMass;
				if (Pi0_Chisq_KF[ii]<Pi0_MinChisq){
					Pi0_MinChisq = Pi0_Chisq_KF[ii];
					GoodPi0_index = ii;

					omega_Mass_MinDelta = omega_Mass_temp;
					omega_pi0Mass = omega_pi0Mass_temp;
					pi0_Chisq_KF = Pi0_Chisq_KF[ii];
					omega_Momentum = get_Momentum(omega_p4_temp);
				}
			}*/
	

			//gamma info
			gamma_OthMax = 0;
			gamma_OthEg = 0;
			for (int ii=0;ii<NumOfGamma;ii++){
//				if (Gamma_TrkID[ii]==OmegaToPiPiPi0_Gam1_TrkID[GoodOmega_index] || Gamma_TrkID[ii]==OmegaToPiPiPi0_Gam2_TrkID[GoodOmega_index])		continue;
				if (Gamma_p4[ii][3]>gamma_OthMax)	gamma_OthMax = Gamma_p4[ii][3];
				gamma_OthEg = gamma_OthEg + Gamma_p4[ii][3];
			}

			//select mass points

			for (int ii = 0; ii < indexmc; ii++) {
				if (pdgid[ii] >= 999990000 && pdgid[ii] <= 999990740) {
					Mass_Chi = pdgid[ii] - 999990000;
				}
			}
			


			
			//some loose cuts

			tree[i] -> Fill();
			nentries_temp++;
			total_events++;
		}//end ientry for
	
		//drop STag_*... prepare for merge diff modes and skim
		for (auto branch : deactiveBranchName)
                        tree[i] -> SetBranchStatus(branch, 0);
		tree[i] -> SetBranchStatus("STag_Chisq", 1);
		tree[i] -> SetBranchStatus("STag_Mass", 1);
//		tree[i] -> SetBranchStatus("OmegaToPiPiPi0_Pim_p4", 1);
	
		list -> Add(tree[i]);
		cout << "\n\tMode "<< mode[i] <<" Finish Fill "<< nentries_temp  <<" Events In New Tree" << endl;

	}//end mode for
	
	cout << "\n\t====>merge tree ..." << endl;
	TTree* mergedTree = nullptr;
	if (total_events == 0)	mergedTree = new TTree("", "");
	else	mergedTree = TTree::MergeTrees(list);
        mergedTree -> SetName("STagMode199");

	cout << "\n\t====>write tree ..." << endl;
	TString output_dir = Form("%s/%s/SelROOT/%s/%s/root",str_dir.Data(),Ana.Data(),type.Data(),year.Data());
	system(Form("mkdir -p %s",output_dir.Data()));
	TFile *ofile = new TFile(Form("%s/%s",output_dir.Data(),file_out.Data()),"recreate");
	mergedTree -> Write();
	//for (int i=0;i<ncomb;i++){
	//      tree[i] -> Write();
	//}
	ofile->Close();
	cout << "\n\tFinish Write new file" << endl;

}

double get_Momentum(double *p){
        return TMath::Sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2]);
}

double get_Mass2(double *p){
        return (p[3]*p[3]-get_Momentum(p)*get_Momentum(p));
}
double get_Mass(double *p){
	if ((p[3]*p[3]-get_Momentum(p)*get_Momentum(p))>=0)
        	return sqrt(p[3]*p[3]-get_Momentum(p)*get_Momentum(p));
	else	return -1;
}
