#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <utility>

std::string readData() {
    std::ifstream file("day_2_data.txt");
    std::string seq;

    if(!file.is_open()) {
        std::cerr << "Error: Could not open file." << std::endl;
        return {};
    }
    std::getline(file,seq);

    file.close();
    return seq;

}
int getProgramDistance(const std::string& program) {
    std::string waypoints = "roygbv";
    int pos = 0;
    int count=0;

    for(auto& c : program) {
        if (waypoints[pos]==c) {
            //looking for letter in current pos, so advance full sequence and continue
            count += 6;
        } else {
            while (waypoints[pos]!=c) {
                count++;
                pos++;
                //make sure to wrap around waypoints. shouild only happen up to one time per letter c
                if(pos>=waypoints.size()) {
                    pos -= waypoints.size();
                }
            }
        }
    }
    return count;
}

std::string getNewProgram(const std::string& program) {
    //new program will always have the colors in this order: r v b g y o
    std::string waypoints = "rvbgyo";
    std::unordered_map<char,int> colorFreqs;
    std::string newProgram="";
    //count the number of freqs of each color
    for(auto& c : program) {
        colorFreqs[c]++;
    }
    int i = 0;
    while (colorFreqs.size() >0 && i <7) {
        while(colorFreqs[waypoints[i]] > 0) {
            newProgram += waypoints[i];
            colorFreqs[waypoints[i]]--;
        }
        i++;
    }
    return newProgram;
}

int main() {
    
    const std::string program = readData();
    //const std::string program = "roygbvroygbvroygbv";
    int count = getProgramDistance(program);

    std::cout << "Total program: " << count << std::endl;
    std::string newProgram = getNewProgram(program);
    int newCount = getProgramDistance(newProgram);
    std::cout << "Total new program: " << newCount << std::endl;


    return 0;
}