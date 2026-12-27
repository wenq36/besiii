void check(){
	
	TString Ana = "D2antiLambda";

	TString year = "all";
	TString mode = "199";

	//---------------------------------
	bool type_set[13] = 
	//sig	d0	dp	nond	rr1s	rr2s	qq	ee	mumu	tau	gg	semidata data
	{0,	1,	1,	1,	1,	1,	1,     	0,      0,      1,      0,     	0,	 0};

	TString type_all[13] = 
	{"sigmc","D0D0","D+D-","nonDD","RR1S","RR2S","qq","Bhabha","dimu","ditau","digamma","semidata","data"};

	int N_type = 0;
	for (int i=0;i<13;i++){
                if (type_set[i])        N_type++;
        }

	const int ntype         = N_type;
	TString type[ntype];
	int ntype_i = 0;
        for (int i=0;i<13;i++){
                if (type_set[i]){
                        type[ntype_i]           = type_all[i];
                        ntype_i++;
                }
        }

	//--------------------------------
	TString str_dir = Form("/afs/ihep.ac.cn/users/w/wenquan/scratchfs/7.1.2/%s/SelROOT",Ana.Data());
	for (int i=0;i<ntype;i++){
		cout << Form("\n====>check %s ...",type[i].Data()) << endl;
			
		TChain *ch= new TChain(Form("STagMode%s",mode.Data()));
		if (year == "all"){
			if (type[i]=="data" || type[i]=="semidata"){
				ch -> Add(Form( "%s/%s/10/root/init_cut*.root",str_dir.Data(),type[i].Data() ));
				ch -> Add(Form( "%s/%s/11/root/init_cut*.root",str_dir.Data(),type[i].Data() ));
			}
			else	ch -> Add(Form( "%s/%s/10-11/root/init_cut*.root",str_dir.Data(),type[i].Data() ));
                	ch -> Add(Form( "%s/%s/22/root/init_cut*.root",str_dir.Data(),type[i].Data() ));
			ch -> Add(Form( "%s/%s/23/root/init_cut*.root",str_dir.Data(),type[i].Data() ));
			ch -> Add(Form( "%s/%s/24/root/init_cut*.root",str_dir.Data(),type[i].Data() ));
                }
                else    ch -> Add(Form( "%s/%s/%s/root/init_cut*.root",str_dir.Data(),type[i].Data(),year.Data() ));
		int nentries = ch -> GetEntries();

		cout << Form("\tall files seem ok (%d events)",nentries) << endl;
		delete ch;
	}

}
