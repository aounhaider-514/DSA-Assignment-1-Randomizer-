#include <iostream>
#include <fstream>
#include <random>
#include <string>
#include <cstring>
#include <cerrno>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MKDIR(path) mkdir(path, 0755)
#endif

bool create_directory(const std::string& path) {
    if (MKDIR(path.c_str()) == 0) {
        return true;
    } else {
        if (errno == EEXIST) {
            return true;
        } else {
            std::cerr << "Error creating directory " << path << ": " << strerror(errno) << "\n";
            return false;
        }
    }
}

int main() {
    try {
        int n, m, k;
        unsigned int seed;
        std::string target_path;

        std::cout << "Enter number of elements per sample (n): ";
        std::cin >> n;
        std::cout << "Enter number of samples to generate (m): ";
        std::cin >> m;
        std::cout << "Enter maximum range value (k, integers 0 to k-1): ";
        std::cin >> k;
        std::cout << "Enter random seed: ";
        std::cin >> seed;
        std::cout << "Enter target directory path: ";
        std::cin >> target_path;

        if (n <= 0 || m <= 0 || k <= 0) {
            throw std::invalid_argument("n, m, and k must be positive integers.");
        }

        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> dist(0, k - 1);

        if (!create_directory(target_path)) {
            return 1;
        }

        std::string sep;
#ifdef _WIN32
        sep = "\\";
#else
        sep = "/";
#endif

        if (!target_path.empty() && target_path.back() != sep[0]) {
            target_path += sep;
        }

        for (int sample_num = 1; sample_num <= m; ++sample_num) {
            std::string filepath = target_path + "sample_" + std::to_string(sample_num) + ".txt";

            std::ofstream outfile(filepath);
            if (!outfile.is_open()) {
                throw std::runtime_error("Could not open file: " + filepath);
            }

            for (int i = 0; i < n; ++i) {
                int random_value = dist(rng);
                outfile << random_value << "\n";
            }

            outfile.close();
            std::cout << "Generated: " << filepath << "\n";
        }

        std::cout << "All samples generated successfully.\n";
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}