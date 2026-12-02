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

int main() {
    std::string waypoints = "roygbv";
    std::string program = readData();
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
    std::cout << "Total program: " << count << std::endl;
    return 0;
}