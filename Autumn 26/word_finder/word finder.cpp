#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

std::string get_row(int row, const std::vector<std::string>& in){
    std::string out = in[row];
    return out;
}

std::string get_col(int col, const std::vector<std::string>& in){
    std::string out = "";
    for(int i = 0; i < in.size(); i++){
        out.push_back(in[i][col]);
    }
    return out;
}

bool check(int n, const std::string& word, const std::string& in){
    if(word.size() + n > in.size()){
        return false;
    }
    for(int i = 0; i < word.size(); i++){
        if(in[n + i] != word[i]){
            return false;
        }
    }
    return true;
}

void add_indices(const std::vector<std::string>& words, const std::string& in, std::string type, std::vector<int>& indices, int n, int width){
    bool found;
    for(int i = 0; i < words.size(); i++){
        if(words[i].size() <= in.size()){
            for(int j = 0; j <= in.size() - words[i].size(); j++){
                if(in[j] == words[i][0]){
                    found = check(j, words[i], in);
                    if(found){
                        for(int k = j; k < j + words[i].size(); k++){
                            if(type == "row"){
                                indices.push_back(k + (n *width));
                            }
                            else if(type == "col"){
                                indices.push_back(n + (k * width));
                            }
                            else{
                                std::cout << "error";
                            }
                        }
                    }
                }
            }
        }
    }
}

bool missing_fix(
    const std::string& word, 
    const std::string& in 
){
    bool found = false;
    if(word.size() > in.size()){
        return false;
    }
    for(int j = 0; j <= in.size() - word.size(); j++){
        if(in[j] == word[0]){
            found = check(j, word, in);
            if(found){
                return true;
            }
        }
    }
    return false;
}

std::vector<std::string> missing(const std::vector<std::string>& words, const std::vector<std::string>& grid){
    std::vector<std::string> out;
    for(int i = 0; i < words.size(); i++){
        //for rows
        bool foundrow = false;
        int j = 0;
        while(j < grid.size() && !foundrow){
            std::string row = get_row(j, grid);
            foundrow = missing_fix(words[i], row);
            j++;
        }
        //for columns
        bool foundcol = false;
        j = 0;
        while(j < grid[0].size() && !foundcol){
            std::string col = get_col(j, grid);
            foundcol = missing_fix(words[i], col);
            j++;
        }
        if(!foundrow && !foundcol){
            out.push_back(words[i]);
        }
    }
    return out;
}

std::vector<std::string> replace(
const std::vector<int>& indices, 
const std::vector<std::string>& grid
){
    std::vector<std::string> out;
    for(int i = 0; i < grid.size(); i++){
        out.push_back("");
    }
    for(int i = 0; i < grid.size(); i++){
        for(int j = 0; j < grid[0].size(); j++){
            bool found = false;
            for(int k = 0; k < indices.size(); k++){
                if((i * grid[0].size() + j) == indices[k]){
                    found = true;
                    out[i] += grid[i][j];
                    k = indices.size();
                }
            }
            if(!found){
                out[i] += "#";
            }
        }
    }
    return out;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector<int> indices;
    //for rows
    for(int i = 0; i < grid.size(); i++){
        std::string row = get_row(i, grid);
        add_indices(words, row, "row", indices, i, grid[0].size());
    }
    //for columns
    for(int i = 0; i < grid[0].size(); i++){
        std::string col = get_col(i, grid);
        add_indices(words, col, "col", indices, i, grid[0].size());
    }

    solution = replace(indices, grid);
    not_found = missing(words, grid);

}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }


//test2

    std::vector<std::string> grid2 = {
        "gundamy",
        "dziazkg",
        "zwnzzbx",
        "dxjqzoy",
        "qyaeytp",
        "pyshtyg"
    };

    std::vector<std::string> words2 = {"ninjas", "gundam", "my", "apple", "cinnamon", "bot"};
    std::vector<std::string> solution2;
    std::vector<std::string> not_found2;

    find_words(grid2, words2, solution2, not_found2); 

    std::vector<std::string> expected_solution2 = {
        "gundamy",
        "##i####",
        "##n##b#",
        "##j##o#",
        "##a##t#",
        "##s####"
    };

    std::vector<std::string> expected_not_found2 = {"apple", "cinnamon"};

    if( (solution2 == expected_solution2) && (not_found2 == expected_not_found2) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution2.size(); i++){
        std::cout << solution2[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found2.size(); i++){
        std::cout << not_found2[i] << std::endl;
    }
}