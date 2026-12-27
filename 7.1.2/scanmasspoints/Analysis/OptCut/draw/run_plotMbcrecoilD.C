void run_plotMbcrecoilD(){



    system("rm -f joblist_plot");
    system("mkdir joblist_plot");

        std::ofstream file_job("joblist_plot/job.sh");
        file_job << "cd /afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/draw" << endl;
        file_job << "root -l -b -q plot_MbcrecoilD.C" << endl;

    system("chmod 755 joblist_plot/job.sh");

    std::ofstream file_sub("joblist_plot/submit.sh");
    file_sub << "hep_sub -g physics job.sh" << endl;

    cout << "Please enter the following code to submit the jobs\n$ cd joblist_plot; source submit.sh; cd -" << endl;
}
