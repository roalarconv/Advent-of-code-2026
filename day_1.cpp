#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <utility>

std::vector<int> readNums() {
    std::ifstream file("day_1_data.txt");
    std::vector<int> nums;

    if(!file.is_open()) {
        std::cerr << "Error: Could not open file." << std::endl;
        return {};
    }
    std::string line;
    while (std::getline(file,line)) {
        nums.push_back(stoi(line));
    }
    file.close();
    return nums;

}

int main() {
    //read all nums
    std::vector<int> nums = readNums();

    std::unordered_map<int,int> counts;
    //count the frequency of each num
    for(auto &n : nums) {
        counts[n]++;
    }
    
    //insert in priority queue with max size 3

    std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, std::greater<std::pair<int,int>>> minq;

    for(auto& [num, freq] : counts) {
        minq.push({freq,num});
        //keep only largest 3
        if(minq.size() > 3) {
            minq.pop();
        }
    }
    
    std::vector<int> topThree;
    while(!minq.empty()) {
        topThree.push_back(minq.top().second);
        minq.pop();
    }
    std::cout << "Most frequent elemtns are: " << topThree[0] << ", " << topThree[1] << ", " << topThree[2] << std::endl;
    int prod = topThree[0] * topThree[1] * topThree[2];
    std::cout << "Product: " << prod << std::endl;

    return 0;

}