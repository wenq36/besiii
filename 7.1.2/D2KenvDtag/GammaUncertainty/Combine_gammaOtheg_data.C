#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include "TFile.h"
#include "TTree.h"
#include "TChain.h"
#include "TRandom3.h"

void Combine_gammaOtheg_data() {
    // 1. 读取ld文件
    TChain* chain_ld = new TChain("Events");
    chain_ld->Add("/afs/ihep.ac.cn/users/w/wenquan/nphy/7.0.8/JpsiTo2Ld/data/all/init_cut.root");
    
    Double_t gamma_ld = 0;
    chain_ld->SetBranchAddress("Gamma_eg_Ld", &gamma_ld);
    
    Long64_t N1 = chain_ld->GetEntries();
    std::vector<Double_t> vec_ld(N1);
    
    // 读取所有ld数据
    for (Long64_t i = 0; i < N1; i++) {
        chain_ld->GetEntry(i);
        vec_ld[i] = gamma_ld;
    }
    
    // 2. 读取tag文件
    TChain* chain_tag = new TChain("STagMode199");
    chain_tag->Add("/afs/ihep.ac.cn/users/w/wenquan/nphy/7.1.2/D2KenvDtag/SelROOT/data/all/init_cut.root");
    
    Double_t gamma_tag = 0;
    chain_tag->SetBranchAddress("gamma_tagEg", &gamma_tag);
    
    Long64_t N2 = chain_tag->GetEntries();
    std::vector<Double_t> vec_tag(N2);
    
    // 读取所有tag数据
    for (Long64_t i = 0; i < N2; i++) {
        chain_tag->GetEntry(i);
        vec_tag[i] = gamma_tag;
    }
    
    std::cout << "LD file entries: " << N1 << std::endl;
    std::cout << "TAG file entries: " << N2 << std::endl;
    
    // 3. 确定最终事例数
    Long64_t M = std::min(N1, N2);
    std::cout << "Final number of events: " << M << std::endl;
    
    // 4. 生成随机索引
    std::vector<Long64_t> indices1(N1);
    std::vector<Long64_t> indices2(N2);
    
    // 初始化索引
    for (Long64_t i = 0; i < N1; i++) indices1[i] = i;
    for (Long64_t i = 0; i < N2; i++) indices2[i] = i;
    
    // 设置随机数生成器
    TRandom3 rand_gen(12345);  // 固定种子以保证可重复性
    
    // 随机打乱索引
    std::shuffle(indices1.begin(), indices1.end(), std::default_random_engine(12345));
    std::shuffle(indices2.begin(), indices2.end(), std::default_random_engine(12346));
    
    // 5. 创建输出文件
    TFile* output_file = new TFile("gamma_Combined_data.root", "RECREATE");
    TTree* output_tree = new TTree("Events", "Events");
    
    Double_t gamma_sum = 0;
    Double_t gamma_ld_val = 0;
    Double_t gamma_tag_val = 0;
    
    output_tree->Branch("Gamma_ld", &gamma_ld_val, "Gamma_ld/D");
    output_tree->Branch("Gamma_tag", &gamma_tag_val, "Gamma_tag/D");
    output_tree->Branch("Gamma_sum", &gamma_sum, "Gamma_sum/D");
    
    // 6. 配对相加并填充新树
    for (Long64_t i = 0; i < M; i++) {
        gamma_ld_val = vec_ld[indices1[i]];
        gamma_tag_val = vec_tag[indices2[i]];
        gamma_sum = gamma_ld_val + gamma_tag_val;
        
        output_tree->Fill();
    }
    
    // 7. 保存并清理
    output_tree->Write();
    output_file->Close();
    
    // 输出统计信息
    std::cout << "\nSummary:" << std::endl;
    std::cout << "  LD events total: " << N1 << std::endl;
    std::cout << "  TAG events total: " << N2 << std::endl;
    std::cout << "  Merged events: " << M << std::endl;
    std::cout << "  Output file: gamma_Combined_data.root" << std::endl;
    std::cout << "  Tree name: Events" << std::endl;
    std::cout << "  Variables: Gamma_ld, Gamma_tag, Gamma_sum" << std::endl;
    
    // 清理内存
    delete chain_ld;
    delete chain_tag;
    delete output_file;
}

