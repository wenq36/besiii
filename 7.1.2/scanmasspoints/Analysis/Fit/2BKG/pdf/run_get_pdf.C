void run_get_pdf(){


	//ScanMassPoints info
	int masspoint_MAX = 700; //MeV please change to 750
	int masspoint_MIN = 0;
	int masspoint_StepLength = 50;
	int NumOfmasspoints = (masspoint_MAX - masspoint_MIN) / masspoint_StepLength + 1;

	//set mass point
	int mass[NumOfmasspoints];
		for (int i = 0; i < NumOfmasspoints; i++){
				mass[i] = masspoint_MIN + i * masspoint_StepLength;
		}

        cout << "mass: ";
        for (int i = 0; i < NumOfmasspoints; i++){
            //  if(mass[i]==750) mass[i]=740;
                cout << mass[i] << " ";
        }
        cout << endl;

	system(Form("rm -r -f joblist"));
	system(Form("mkdir -p joblist"));
	for (int i = 0; i < NumOfmasspoints; i++){
		
		std::ofstream file_job(Form("joblist/job_%d.sh",i));
		file_job << "cd /afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/pdf" << endl;
		file_job << Form("root -l -b -q get_sigmc_pdf.C'(%d)'",mass[i]) << endl;

	}

	system(Form("chmod 755 joblist/job_*.sh"));

	std::ofstream file_sub(Form("joblist/submit.sh"));
	file_sub << Form("hep_sub -g physics -wt short job_%s.sh -n %d", "%{ProcID}", NumOfmasspoints) << endl;

	//submit
	//system(Form("source joblist/submit.sh"));
	cout << Form("Please enter the following code to submit the jobs\n$ cd joblist; source submit.sh; cd -") << endl;
	

}
