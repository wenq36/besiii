#include <iostream>
#include <math.h>
#include "/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/scanmasspoints/Analysis/Fit/all/Yield_and_Eff.C"

void test(){
    int mass = 0;
/*            
    double iDouble_Eff[3];
    int imode[3] = {0,1,3};
    for (int i=0;i<3;i++){                    
            iDouble_Eff[i] = get_DTagEff(imode[i],mass);
            cout << imode[i] << endl;                       
    }
    
	cout << "iDouble_Eff=" << iDouble_Eff[0] << "," << iDouble_Eff[1] << "," << iDouble_Eff[2] << endl;
*/
                double Sig_eff = 0;
                double N_Tag = 0;
                double iN_Tag[3],iSigle_Eff[3],iDouble_Eff[3],iSig_Eff[3];
                int imode[3] = {0,1,3};
                for (int i=0;i<3;i++){
                        iN_Tag[i] = get_STagYields(imode[i]);
                        iSigle_Eff[i] = get_STagEff(imode[i]);
                        iDouble_Eff[i] = get_DTagEff(imode[i],mass);
                        iSig_Eff[i] = iDouble_Eff[i] / iSigle_Eff[i];
                        N_Tag = N_Tag + iN_Tag[i];
                }
                for (int i=0;i<3;i++){
                        Sig_eff = Sig_eff + iSig_Eff[i]*iN_Tag[i]/N_Tag;
                }

		cout <<"Sig_eff=:"<< Sig_eff << endl;
              cout <<"N_Tag=:"<< N_Tag << endl;


}
