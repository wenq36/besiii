#ifndef __Yield_and_Eff__
#define __Yield_and_Eff__

#include "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/STag_YieldsEff.C"

double get_DTagEff(int mode);
double get_DTagEff_err(int mode);

void Yield_and_Eff(){

}

void Read_EfficiencyFile(const std::string &filename,
        std::vector<int> &mass_list,
        std::vector<double> &eff_list,
        std::vector<double> &eff_err_list) {
std::ifstream file(filename);

std::string header;
std::getline(file, header); // skip header line

int mass;
double eff, eff_err;
while (file >> mass >> eff >> eff_err) {
mass_list.push_back(mass);
eff_list.push_back(eff);
eff_err_list.push_back(eff_err);
}//读取效率txt文件

file.close();
}

double find_eff_from_file(int mass, const std::string& filename, bool get_error = false) {
        std::vector<int> mass_list;
        std::vector<double> eff_list, eff_err_list;
        Read_EfficiencyFile(filename, mass_list, eff_list, eff_err_list);
        
        for (size_t i = 0; i < mass_list.size(); ++i) {
            if (mass == mass_list[i]) {
                return get_error ? eff_err_list[i] : eff_list[i];
            }
        }
    
        return -1;  // 
    }//找不同质量点对应的eff或eff_err
    


    double get_DTagEff(int mode, int mass) {
        if (mode == 0) return find_eff_from_file(mass, "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc/efficiency_mode0_all_sigmc.txt");
        if (mode == 1) return find_eff_from_file(mass, "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc/efficiency_mode1_all_sigmc.txt");
        if (mode == 3) return find_eff_from_file(mass, "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc/efficiency_mode3_all_sigmc.txt");
        return -1;
    }
    
    double get_DTagEff_err(int mode, int mass) {
        if (mode == 0) return find_eff_from_file(mass, "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc/efficiency_mode0_all_sigmc.txt", true);
        if (mode == 1) return find_eff_from_file(mass, "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc/efficiency_mode1_all_sigmc.txt", true);
        if (mode == 3) return find_eff_from_file(mass, "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/OptCut/efficiency/sigmc/efficiency_mode3_all_sigmc.txt", true);
        return -1;
    }
    




#endif
