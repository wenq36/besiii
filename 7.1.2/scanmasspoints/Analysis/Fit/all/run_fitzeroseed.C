void run_fitzeroseed(){

    TString data_type = "toydata"; // toydata, semidata, data
    int fitzeroseed =1;  //0,1 
    int UL =0;  //0,1
    // mass point
    vector<int> mass;
    int step = 50; // !!!
    for (int i = 0; i < 710; i += step) { // please change to i<760
        mass.push_back(i);
    }
    const int Nmass = mass.size();
    cout << "mass: ";
    for (int i = 0; i < Nmass; i++) {
        cout << mass[i] << " ";
//     if(mass[i]==750) mass[i]=740;
    }
    cout << endl;

    //	system(Form("rm -f output/fit_%s.txt",data_type.Data()));
//	std::ofstream file_fit(Form("output/fit%d_%s.txt",data_type.Data()), std::ios::app);
//      file_fit << "mass\tNsig\tNsig_err\tSignificance\tNsig_UL\tBF_UL\ttoyBF_UL\ttoyBF_UL_p1\ttoyBF_UL_m1\ttoyBF_UL_p2\ttoyBF_UL_m2\tC_UL\ttoyC_UL\ttoyC_UL_p1\ttoyC_UL_m1\ttoyC_UL_p2\ttoyC_UL_m2" << endl;



    system(Form("rm -f -r joblist_fit_%s", data_type.Data()));
    system(Form("mkdir joblist_fit_%s", data_type.Data()));

    for (int i = 0; i < Nmass; i++) {
        std::ofstream file_job(Form("joblist_fit_%s/job_%d.sh", data_type.Data(), i));
        file_job << "cd /afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/" << endl;
        file_job << Form("root -l -b -q fit.C'(-1,%d,1,%d,\"%s\",%d)'", mass[i],fitzeroseed,data_type.Data(),UL) << endl;
    }

    system(Form("chmod 755 joblist_fit_%s/job_*.sh", data_type.Data()));

    std::ofstream file_sub(Form("joblist_fit_%s/submit.sh", data_type.Data()));
    file_sub << Form("hep_sub -g physics -wt short job_%%{ProcID}.sh -n %d", Nmass) << endl;

    cout << Form("Please enter the following code to submit the jobs\n$ cd joblist_fit_%s; source submit.sh; cd -", data_type.Data()) << endl;
}
