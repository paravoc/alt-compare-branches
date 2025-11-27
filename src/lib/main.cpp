#include "comparator.hpp"
#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cout << "Usage: " << argv[0] << " <branch1> <branch2> <output_file>" << std::endl;
        std::cout << "Example: " << argv[0] << " p10 p9 result.json" << std::endl;
        return 1;
    }

    std::string branch1 = argv[1];
    std::string branch2 = argv[2];
    std::string output_file = argv[3];
    
    Comparator comparator;
    
    try {
        std::cout << "Comparing " << branch1 << " and " << branch2 << std::endl;
        
        std::string result = comparator.compareBranches(branch1, branch2);
        
        std::ofstream file(output_file);
        if (file.is_open()) {
            file << result;
            file.close();
            std::cout << "Result saved to: " << output_file << std::endl;
        } else {
            std::cout << "Error: Could not save to " << output_file << std::endl;
            return 1;
        }
        
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}