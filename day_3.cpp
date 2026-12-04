#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>

//Note: data is 141x141 square area

bool getData(std::vector<std::vector<char>>& sMap) {
    std::ifstream file("day_3_data.txt");
    ; //squares map

    if(!file.is_open()) {
        std::cerr << "Error: Could not open file." << std::endl;
        return false;
    }
    std::string line;
    int lineNum = 0;
    while (std::getline(file,line)) {
        //for every line, emplace_back to make sure size is appropriate
        sMap.emplace_back();
        for(int i = 0; i < line.size();i++) {
            sMap[lineNum].push_back(line[i]);
        }
        lineNum++;
    }
    file.close();
    return true;

}

std::vector<std::vector<int>> getTreeCoordinates(std::vector<std::vector<char>>& sMap) {
    //treeCoords keeps coordinates of trees. Each element in each row pertains to the colum that maps to the tree.
    std::vector<std::vector<int>> treeCoords(sMap.size());
    for (int i = 0; i < sMap.size(); i++) {
        for(int j = 0; j < sMap[0].size();j++) {
            if(sMap[i][j] == '#') {
                //std::cout << "treeCoords[i][j]" << i << " " << j << std::endl;
                treeCoords[i].push_back(j);
            }
        }
    }
    return treeCoords;
}

//takes top left coord and offset to find if tree square exists.
bool isSquare(std::vector<std::vector<char>>& sMap, std::vector<int> coord, int offset)  {
    int m = coord[0];
    int n = coord[1];
    //It's a square if all 4 coords are #s
    return (m+offset < sMap.size()) && (n+offset < sMap[0].size()) && (sMap[m][n] == '#') && (sMap[m+offset][n] == '#') && (sMap[m][n+offset] == '#') && (sMap[m+offset][n+offset] == '#');

}

int countSquares(std::vector<std::vector<char>>& sMap, std::vector<std::vector<int>>& treeCoords) {
    //calculate offset to the next tree.
    int count = 0;
    for(int i = 0; i < treeCoords.size();i++) {
        //Tree can not be made from last coord, so it can be skipped
        if (treeCoords[i].size() < 2) continue;
        //for every top left tree
        for (int j = 0; j < treeCoords[i].size()-1; j++) {
            //for every other # in that row
            for (int k = j+1;k < treeCoords[i].size();k++) {
                int offset = treeCoords[i][k] - treeCoords[i][j];
                if (isSquare(sMap,{i,treeCoords[i][j]},offset)) {
                    std::cout << "Found square with top left coods: " << i << " " << j << std::endl;
                    count++;
                }
            }
        }
    }
    return count;
}


int main() {
    std::vector<std::vector<char>> sMap; //square map
    if(!getData(sMap)) {
        std::cout << "Error loading data" << std::endl;
    }
    //store the location of each # such that each pair is in its respective row

    //for each position of # per row (except the very last one each row)
    std::vector<std::vector<int>> treeCoords = getTreeCoordinates(sMap);

    //calculate offset, and find out if it makes a square. if all 3 positions match, add 1 to count.
    int trees = countSquares(sMap,treeCoords);
    std::cout << "Total Tree Squares is :" << trees << std::endl;

    return 0;
}