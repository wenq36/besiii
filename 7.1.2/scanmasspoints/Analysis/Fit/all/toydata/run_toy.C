void run_toy(){

	//mass point
	vector<int> mass;
        int step = 50; //!!!
        for (int i=0;i<710;i+=step){    //please change to i<760
                mass.push_back(i);
                
        }
        const int Nmass = mass.size();
        cout << "mass: ";
        for (int i=0;i<Nmass;i++){
            //    if(mass[i]==750) mass[i]=740;
                cout << mass[i] << " ";
               
        }
        cout << endl;

	system(Form("rm -f seed.txt"));
	system(Form("rm -f joblist/*"));
        system(Form("mkdir -p joblist"));
        for (int i=0;i<Nmass;i++){

                std::ofstream file_job(Form("joblist/job_%d.sh",i));
                file_job << "cd /afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/toydata" << endl;
                file_job << Form("root -l -b -q generate_zero_toy.C'(%d)'",mass[i]) << endl;

        }

	system(Form("chmod 755 joblist/job_*.sh"));

        std::ofstream file_sub(Form("joblist/submit.sh"));
        file_sub << Form("hep_sub -g physics -wt short job_%s.sh -n %d", "%{ProcID}", Nmass) << endl;

	//submit
	cout << Form("Please enter the following code to submit the jobs\n$ cd joblist; source submit.sh; cd -") << endl;

}
