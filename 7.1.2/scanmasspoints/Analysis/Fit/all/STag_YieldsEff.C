#ifndef __STag_YieldsEff__
#define __STag_YieldsEff__

double get_STagYields(int mode);
double get_STagEff(int mode);

void STag_YieldsEff(){

}

double get_STagYields(int mode){
        double yields = -1;
        if (mode == 0)  	yields = 3725666;
        if (mode == 1)  	yields = 7422286;
        if (mode == 3)  	yields = 4987483;
	if (mode == 200)  	yields = 5552769;
        if (mode == 201)  	yields = 1723684;
        if (mode == 202)  	yields = 656473;
	if (mode == 203)  	yields = 1442398;
        if (mode == 204)  	yields = 790172;
        if (mode == 205)  	yields = 481405;
        return yields;
}

double get_STagEff(int mode){
        double Eff = -1;
        if (mode == 0)  	Eff = 0.6510;
        if (mode == 1)  	Eff = 0.3560;
        if (mode == 3)  	Eff = 0.4094;
	if (mode == 200)  	Eff = 0.5110;
        if (mode == 201)  	Eff = 0.2440;
        if (mode == 202)  	Eff = 0.5142;
	if (mode == 203)  	Eff = 0.2645;
        if (mode == 204)  	Eff = 0.2959;
        if (mode == 205)  	Eff = 0.4091;
        return Eff;
}

double get_fmQC(int mode){
        double fmQC = 1;
        if (mode == 0)  fmQC = 1.132;
        if (mode == 1)  fmQC = 1.074;
        if (mode == 3)  fmQC = 1.053;
        return fmQC;
}

#endif
