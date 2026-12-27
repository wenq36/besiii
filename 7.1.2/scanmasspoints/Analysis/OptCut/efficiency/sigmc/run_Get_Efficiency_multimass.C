void run_Get_Efficiency_multimass(){

	//set mode
	int mode[3] = {0, 1, 3};

	system(Form("rm -r -f joblist"));
	system(Form("mkdir -p joblist"));

	for (int i = 0; i < 3; i++){
	
		std::ofstream file_job(Form("joblist/job_%d.sh",i));
		file_job << "cd /afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc" << endl;
		file_job << Form("root -l -b -q Get_Efficiency_multimass.C'(%i)'",mode[i]) << endl;

	}

	system(Form("chmod 755 joblist/job_*.sh"));

	std::ofstream file_sub(Form("joblist/submit.sh"));
	file_sub << Form("hep_sub -g physics job_%s.sh -n %d", "%{ProcID}", 3) << endl;

	//submit
	//system(Form("source joblist/submit.sh"));
	cout << Form("Please enter the following code to submit the jobs\n$ cd joblist; source submit.sh; cd -") << endl;
	

}
