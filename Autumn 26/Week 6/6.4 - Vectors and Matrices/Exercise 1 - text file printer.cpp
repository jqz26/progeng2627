#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

int main(int argc, char* argv[]){
    std::ifstream infile;
    infile.open(argv[1]);
    if(!infile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    std::string tmp;
    std::vector<std::string> v;
    while (infile >> tmp) {
        v.push_back(tmp);
    }
    for(int i = 0; i < v.size(); i++) {
        std::cout << v[i] << " ";
    }
}
