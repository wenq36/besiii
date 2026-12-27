void generate_zero_toy(int mass = 0){

	bool OK = 0;
	int seed = 20001105;
        TString data_type ="toydata";
        system("cp -r ../pdf/ .");



	int count = 0;
	while(1){
		FILE *pipe = popen("root -l", "w");
		fprintf(pipe, ".L ../get_CocktailMC.C\n");
		fprintf(pipe, "int seed = %d;\n", seed);
		fprintf(pipe, "int mass = %d;\n", mass);
		fprintf(pipe, "get_CocktailMC(0,1,seed,mass);\n");
		fprintf(pipe, ".L ../fit.C\n");
                fprintf(pipe, "fit(0, %d, 0, 0,\"%s\", 0);\n", mass,data_type.Data());
		fprintf(pipe, ".q\n");
		pclose(pipe);
		

		std::ifstream file_temp(Form(".txt_temp/%d.txt",mass));
		double Nsig=-1;
		file_temp >> Nsig;
		std::cout <<"Nsig is "<< Nsig << std::endl;

		file_temp.close();
		if (fabs(Nsig)<0.5)	OK = 1;
		count++;
		if (OK)	break;
		seed++;

	}

	system("rm -r -f pdf");
	system("rm -f output");
	system(Form("mv CocktailMC_%d.root toydata_%d.root",mass,mass));

	std::ofstream file_out("seed.txt", std::ios::app);
	file_out << mass << "\t" << seed << endl;

	

}
