void IOcheck(int mass=0){
        TString data_type ="toydata";

	double begin = 10;
	double end = 190;
	int steps = 90;
	double step   = (end - begin) / steps;

	int seed0 = 20001107;
        TRandom3 *r0= new TRandom3();
        r0 -> SetSeed(seed0);

		system(Form("rm -f pdf_sig/sigmc_pdf_%d.root",mass));
		system(Form("cp ../pdf/root/sigmc_pdf_%d.root pdf_sig/",mass));
        system(Form("rm -f output/output_IO_%d.txt",mass));
        system(Form("rm -f image/IOfit_mass%d*",mass));
	
	double nsig_input;
	int seed;
	for (int i=0;i<steps;i++){
		nsig_input = begin + i*step;
		seed = 1e8 * r0->Uniform(1); //uniform generate a number in(0,1),with randomseed r0
		FILE *pipe = popen("root -l", "w");
		fprintf(pipe, "int mass = %d\n", mass);  
                fprintf(pipe, ".L ../get_CocktailMC.C\n");
		fprintf(pipe, "double nsig_input = %f\n", nsig_input);
		fprintf(pipe, "int seed = %d\n", seed);
		fprintf(pipe, "get_CocktailMC(nsig_input,1,seed,mass)\n");//change random seed in getcocktail
		fprintf(pipe, ".L ../fit.C\n");
		fprintf(pipe, "fit(nsig_input, mass, 0, 0,\"%s\", 0);\n", data_type.Data());
                fprintf(pipe, ".q\n");
                pclose(pipe);
	}
	system(Form("rm -f pdf_sig/sigmc_pdf_%d.root",mass));
        system(Form("rm -f CocktailMC_%d.root",mass));
}
