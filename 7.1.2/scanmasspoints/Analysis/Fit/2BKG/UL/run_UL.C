void run_UL(){

	TString unblind = "semidata"; //toydata, semidata, data
	
	//mass point
	vector<int> mass;
        int step = 50; //!!!
        for (int i=0;i<710;i+=step){  //please change to 760
                mass.push_back(i);
                
        }
        const int Nmass = mass.size();
        cout << "mass: ";
        for (int i=0;i<Nmass;i++){
              //  if(mass[i]==750) mass[i]=740;
                cout << mass[i] << " ";
               
        }
        cout << endl;

	system(Form("rm -f joblist_%s/*",unblind.Data()));
        system(Form("mkdir -p joblist_%s",unblind.Data()));

        for (int i=0;i<Nmass;i++){

                std::ofstream file_job(Form("joblist_%s/job_%d.sh",unblind.Data(),i));
                file_job << "cd /afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/UL" << endl;
                file_job << Form("root -l -b -q UL.C'(%d,\"%s\")'",mass[i],unblind.Data()) << endl;


        }

        system(Form("chmod 755 joblist_%s/job_*.sh",unblind.Data()));

        std::ofstream file_sub(Form("joblist_%s/submit.sh",unblind.Data()));
        file_sub << Form("hep_sub -g physics -wt short job_%s.sh -n %d", "%{ProcID}", Nmass) << endl;

	//submit
	cout << Form("Please enter the following code to submit the jobs\n$ cd joblist_%s; source submit.sh; cd -",unblind.Data()) << endl;

}
