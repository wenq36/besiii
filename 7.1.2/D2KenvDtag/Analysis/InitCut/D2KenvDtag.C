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

void D2KenvDtag(TString type = "sigmc", TString year = "10-11", TString file_name = "0"){

	TString Ana = "D2KenvDtag";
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
		"GoodTrack_*",             
		"Gamma_*",
                "Kaon_*",
		"ID_truth",
		"Num_truth",
		"Electron_*",

		

        };

	//for output tree //skim the output file
	auto deactiveBranchName = {
                  "STag_Pi0_*",
				  "STag_p4_Pion*",
                "Gamma_*",
                "Kaon_*",

        	"NumOf*",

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
        int GoodTrack_Charge[MAXN];


       //gamma
	int NumOfGamma;
	double Gamma_p4[MAXN][4];
	int Gamma_TrkID[MAXN];

	//electron
        int NumOfElectron;
        int Electron_Charge[MAXN];
        double Electron_p4[MAXN][4];
	double Electron_EOP;
	double E_Electron,P_Electron;


	//kaon
        int NumOfKaon;
        int Kaon_Charge[MAXN];
        double Kaon_p4[MAXN][4];

              

	//for new add branch

	//gamma
	double gamma_OthMax,gamma_OthEg,gamma_OthEg_half;
        double gamma_tagEg;
	
	//miss
	double Total_p4[4],Miss_p4_KF[4];
        double Emiss_KF,Pmiss_KF,Umiss_KF,Mmiss2_KF;
        double miss_costheta_KF;
  
	//recoil D
  	double recoilD_p4[4];
  	double E_recoilD,P_recoilD,U_recoilD,M_recoilD;

  	double Ke_p4[4];
  	double E_Ke,P_Ke,U_Ke,Mass_Ke;

        double myElectron_p4[4];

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
                ch[i] -> SetBranchAddress("GoodTrack_Charge",GoodTrack_Charge);


		ch[i] -> SetBranchAddress("NumOfGamma",&NumOfGamma);
		ch[i] -> SetBranchAddress("Gamma_p4",Gamma_p4);
		ch[i] -> SetBranchAddress("Gamma_TrkID",Gamma_TrkID);


                ch[i] -> SetBranchAddress("NumOfKaon",&NumOfKaon);
                ch[i] -> SetBranchAddress("Kaon_Charge",Kaon_Charge);
                ch[i] -> SetBranchAddress("Kaon_p4",Kaon_p4);


                ch[i] -> SetBranchAddress("NumOfElectron",&NumOfElectron);
                ch[i] -> SetBranchAddress("Electron_Charge",Electron_Charge);
                ch[i] -> SetBranchAddress("Electron_p4",Electron_p4);

//                ch[i] -> SetBranchAddress("NumOfPi0",&NumOfPi0);





		//TTree *tree  = ch[i] -> CloneTree(0);
		tree[i]  = ch[i] -> CloneTree(0);

                tree[i]->Branch("gamma_OthEg",&gamma_OthEg,"gamma_OthEg/D");
                tree[i]->Branch("gamma_OthEg_half",&gamma_OthEg_half,"gamma_OthEg_half/D");

                tree[i]->Branch("gamma_tagEg",&gamma_tagEg,"gamma_tagEg/D");


                tree[i]->Branch("Electron_EOP",&Electron_EOP,"Electron_EOP/D");

	    	tree[i]->Branch("E_recoilD",&E_recoilD,"E_recoilD/D");
        	tree[i]->Branch("P_recoilD",&P_recoilD,"P_recoilD/D");
        	tree[i]->Branch("U_recoilD",&U_recoilD,"U_recoilD/D");
        	tree[i]->Branch("M_recoilD",&M_recoilD,"M_recoilD/D");
                tree[i]->Branch("miss_costheta_KF",&miss_costheta_KF,"miss_costheta_KF/D");


         	tree[i]->Branch("E_Ke",&E_Ke,"E_Ke/D");
       		tree[i]->Branch("P_Ke",&P_Ke,"P_Ke/D");
        	tree[i]->Branch("U_Ke",&U_Ke,"U_Ke/D");
     //   	tree[i]->Branch("Mass_Ke",&Mass_Ke,"Mass_Ke/D");

                tree[i]->Branch("Emiss_KF",&Emiss_KF,"Emiss_KF/D");
                tree[i]->Branch("Pmiss_KF",&Pmiss_KF,"Pmiss_KF/D");
                tree[i]->Branch("Umiss_KF",&Umiss_KF,"Umiss_KF/D");
                tree[i]->Branch("Mmiss2_KF",&Mmiss2_KF,"Mmiss2_KF/D");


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
i			if (mode[i]<200 && type!="sideband"){
                                if(!(STag_mBC>1.858&&STag_mBC<1.874))    continue;
                        }
			if (mode[i]>=200 && type!="sideband"){
                                if(!(STag_mBC>1.8628&&STag_mBC<1.8788))    continue;
                        }
*/
			//mBC, delE selection of single tag
			if ( !SingleTag_mBCdelE_Selection(mode[i],STag_mBC,STag_deltaE) )	continue;



			//Total_p4[4] = {0.011*2*STag_BeamE,0,0,2*STag_BeamE};
			Total_p4[0] = 0.011*2*STag_BeamE;
			Total_p4[1] = 0;
			Total_p4[2] = 0;
			Total_p4[3] = 2*STag_BeamE;

			//init_cut1

                     if ( !(NumOfGoodTrack==2&&NumOfChargeTrack==2) )    continue;

                      if ( !(NumOfKaon==1&&NumOfElectron==1) )    continue;

                     if ( !(Kaon_Charge[0]+Electron_Charge[0]==0) )    continue;




          //for recoilD_p4_KF
			for (int ii=0;ii<4;ii++){
                                recoilD_p4[ii] = Total_p4[ii] - STag_p4_KF[ii] ;
                        }
			E_recoilD = recoilD_p4[3];
                        P_recoilD = get_Momentum(recoilD_p4);
                        U_recoilD = E_recoilD - P_recoilD;
                        M_recoilD = get_Mass(recoilD_p4); 

			

			 for (int ii=0;ii<4;ii++){
                                myElectron_p4[ii] =  Electron_p4[0][ii] ;
                        }
			
			E_Electron = myElectron_p4[3];
                        P_Electron = get_Momentum(myElectron_p4);
			Electron_EOP=E_Electron/P_Electron;

			
              // for Ke _p4
                        for (int ii=0;ii<4;ii++){
                                Ke_p4[ii] =  Kaon_p4[0][ii] + Electron_p4[0][ii] ;
                        }
	

                        E_Ke = Ke_p4[3];
                        P_Ke = get_Momentum(Ke_p4);
                        U_Ke = E_Ke - P_Ke;
                       // Mass_Ke = get_Mass(Ke_p4);}
                       					


               //for miss_p4
              		for (int ii=0;ii<4;ii++){
                                Miss_p4_KF[ii] = Total_p4[ii] - STag_p4_KF[ii] - Ke_p4[ii];
                        }
                        Emiss_KF = Miss_p4_KF[3];
                        Pmiss_KF = get_Momentum(Miss_p4_KF);
                        Umiss_KF = Emiss_KF - Pmiss_KF;
                        Mmiss2_KF = get_Mass2(Miss_p4_KF);
                        miss_costheta_KF = Miss_p4_KF[2] / Pmiss_KF;

			

			//gamma info
			gamma_OthMax = 0;
			gamma_OthEg = 0;
			for (int ii=0;ii<NumOfGamma;ii++){
				if (Gamma_p4[ii][3]>gamma_OthMax)	gamma_OthMax = Gamma_p4[ii][3];
				gamma_OthEg = gamma_OthEg + Gamma_p4[ii][3];
			}

			gamma_OthEg_half = gamma_OthEg/2.;

			//half gamma of d tag
                       
			gamma_tagEg=0;
			for (int ii=0;ii<NumOfGamma;ii++){
 				double P1dotP2=0;
				double P_gamma=0;
			P_gamma=TMath::Sqrt(Gamma_p4[ii][0]*Gamma_p4[ii][0]+Gamma_p4[ii][1]*Gamma_p4[ii][1]+Gamma_p4[ii][2]*Gamma_p4[ii][2]);
				for(int j=0;j<3;j++){
				P1dotP2+=Gamma_p4[ii][j]*myElectron_p4[j];
					}
			double costheta_e_gamma=P1dotP2/P_gamma/P_Electron;	
			if(costheta_e_gamma<0.9396926208){	                     //costheta20=0.9396926208
                                gamma_tagEg = gamma_tagEg + Gamma_p4[ii][3];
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
                tree[i] -> SetBranchStatus("NumOfPi0", 1);


	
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
