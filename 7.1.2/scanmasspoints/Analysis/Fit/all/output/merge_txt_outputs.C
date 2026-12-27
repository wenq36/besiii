#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

void merge_txt_outputs(const char* outFile = "all.txt")
{
    std::ofstream fout(outFile);
    if (!fout.is_open()) {
        std::cerr << "Error: cannot open output file " << outFile << std::endl;
        return;
    }

    bool firstFile = true;

    for (int mass = 0; mass <= 700; mass += 50) {
        std::string inFile = "output_fit_semidata_mass" + std::to_string(mass) + ".txt";
        std::ifstream fin(inFile);

        if (!fin.is_open()) {
            std::cerr << "Warning: cannot open input file " << inFile << ", skip it." << std::endl;
            continue;
        }

        std::cout << "Merging file: " << inFile << std::endl;

        std::string line;
        bool headerWritten = false;

        while (std::getline(fin, line)) {
            if (line.empty()) continue;

            // 如果是注释行
            if (line[0] == '#') {
                if (firstFile) {
                    fout << "# mass\t" << line.substr(1) << std::endl;
                }
                continue;
            }

            // 如果第一行是表头（不是数字开头），只保留一次
            if (!headerWritten) {
                std::istringstream iss(line);
                double test;
                if (!(iss >> test)) {
                    if (firstFile) {
                        fout << "mass\t" << line << std::endl;
                    }
                    headerWritten = true;
                    continue;
                }
                headerWritten = true;
            }

            fout << mass << "\t" << line << std::endl;
        }

        fin.close();
        firstFile = false;
    }

    fout.close();
    std::cout << "Done. Output written to " << outFile << std::endl;
}
