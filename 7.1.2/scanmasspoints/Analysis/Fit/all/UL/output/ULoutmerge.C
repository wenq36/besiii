#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <cmath>

struct ULResult {
    double expUL  = std::numeric_limits<double>::quiet_NaN();
    double expNsig = std::numeric_limits<double>::quiet_NaN();
    double obsUL  = std::numeric_limits<double>::quiet_NaN();
    double obsNsig = std::numeric_limits<double>::quiet_NaN();
};

static bool isNumericStart(char c) {
    return (c == '+' || c == '-' || (c >= '0' && c <= '9') || c == '.');
}

static bool isNumericChar(char c) {
    return (c == '+' || c == '-' || (c >= '0' && c <= '9') || c == '.' || c == 'e' || c == 'E');
}

static std::vector<double> extractDoublesFromLine(const std::string& line) {
    std::vector<double> nums;
    const std::size_t n = line.size();

    for (std::size_t i = 0; i < n; ++i) {
        if (!isNumericStart(line[i])) continue;

        std::size_t j = i;
        while (j < n && isNumericChar(line[j])) ++j;

        std::string token = line.substr(i, j - i);

        // Ensure token contains at least one digit.
        bool hasDigit = false;
        for (char c : token) {
            if (c >= '0' && c <= '9') { hasDigit = true; break; }
        }
        if (!hasDigit) {
            i = j;
            continue;
        }

        try {
            // stod also tolerates leading/trailing whitespace; here token is trimmed by construction.
            double v = std::stod(token);
            nums.push_back(v);
        } catch (...) {
            // If a token isn't a valid number (e.g. just "+" or "."), ignore.
        }

        i = j;
    }

    return nums;
}

static bool parseSingleFile(const std::string& path, ULResult& out) {
    std::ifstream fin(path);
    if (!fin.is_open()) return false;

    bool okExp = false;
    bool okObs = false;

    std::string line;
    while (std::getline(fin, line)) {
        if (line.find("Expected") != std::string::npos && line.find("UL") != std::string::npos) {
            std::vector<double> nums = extractDoublesFromLine(line);
            if (nums.size() >= 2) {
                out.expUL = nums.front();
                out.expNsig = nums.back();
                okExp = true;
            }
        }

        if (line.find("Observed") != std::string::npos && line.find("UL") != std::string::npos) {
            std::vector<double> nums = extractDoublesFromLine(line);
            if (nums.size() >= 2) {
                out.obsUL = nums.front();
                out.obsNsig = nums.back();
                okObs = true;
            }
        }

        if (okExp && okObs) break;
    }

    return okExp && okObs;
}

// ROOT 以 `root -l ULoutmerge.C` 或 `root -l -b -q 'ULoutmerge.C'` 调用时，会执行无参入口。
int ULoutmerge() {
    std::string inputPrefix = "output_UL_semidata_"; // 输入文件: inputPrefix + mass + ".txt"
    std::string outputFile  = "all_output.txt";

    std::ofstream fout(outputFile, std::ios::out | std::ios::trunc);
    if (!fout.is_open()) {
        std::cerr << "Error: cannot open output file for writing: " << outputFile << "\n";
        return 1;
    }

    fout << "mass_point\tExpected_UL\tExpected_Nsig_UL\tObserved_UL\tObserved_Nsig_UL" << std::endl;

    bool anyFailure = false;

    for (int mass = 0; mass <= 700; mass += 50) {
        std::string filename = inputPrefix + std::to_string(mass) + ".txt";

        ULResult r;
        bool ok = false;
        try {
            ok = parseSingleFile(filename, r);
        } catch (const std::exception& e) {
            ok = false;
            std::cerr << "Warning: exception when parsing file: " << filename << " | what(): " << e.what() << "\n";
        } catch (...) {
            ok = false;
            std::cerr << "Warning: unknown exception when parsing file: " << filename << "\n";
        }

        if (!ok) {
            anyFailure = true;
            std::cerr << "Warning: failed to parse Expected/Observed UL from file: " << filename << "\n";
        }

        fout << mass << "\t";

        if (std::isnan(r.expUL)) fout << "NaN\t";
        else fout << std::scientific << std::setprecision(6) << r.expUL << "\t";

        if (std::isnan(r.expNsig)) fout << "NaN\t";
        else fout << std::fixed << std::setprecision(6) << r.expNsig << "\t";

        if (std::isnan(r.obsUL)) fout << "NaN\t";
        else fout << std::scientific << std::setprecision(6) << r.obsUL << "\t";

        if (std::isnan(r.obsNsig)) fout << "NaN\n";
        else fout << std::fixed << std::setprecision(6) << r.obsNsig << "\n";
    }

    fout.flush();
    fout.close();

    std::cout << "Done. Wrote table to: " << outputFile << " (inputs prefix: " << inputPrefix << ")\n";
    if (anyFailure) {
        std::cout << "Note: at least one mass file failed to parse. Check warnings above." << std::endl;
    }

    return 0;
}
