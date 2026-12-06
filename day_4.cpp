#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>

bool getData(std::vector<std::string>& barcodes) {
    std::ifstream file("day_4_data.txt");

    if(!file.is_open()) {
        std::cerr << "Error: Could not open file." << std::endl;
        return false;
    }
    std::string line;
    while (std::getline(file,line)) {
        //for every line, emplace_back to make sure size is appropriate
        barcodes.push_back(line);

    }
    file.close();
    return true;

}
bool getDataPt2(std::string& barcodes) {
    std::ifstream file("day_4_data.txt");

    if(!file.is_open()) {
        std::cerr << "Error: Could not open file." << std::endl;
        return false;
    }
    std::string line;
    while (std::getline(file,line)) {
        //for every line, emplace_back to make sure size is appropriate
        barcodes+=line;
    }
    file.close();
    return true;

}


bool generateBarcode(std::string& line, std::string& minBarcode) {
   
    for(int i = 0;i<line.size(); i++) {
        int bcMod = i%minBarcode.size();
        //always attempt to set a '?' in bardode
        if(minBarcode[bcMod] == '?') {
            minBarcode[bcMod] = line[i];
        }
        //only care when they don't match
        if(line[i] != minBarcode[bcMod] && line[i] != '?') {
            //current barcode does not match.
            //need to start a new barcode with +1 size and start over.
            return false;
        }
    }
    return true;
}

int getMinBarcodeinstructions(std::string line) {
    int minBarcoddeLength = 1;
    std::string minBarcode;

    bool found = false;
    while(!found) {
        //form starting barcode of curr max length
        minBarcode.clear();
        for(int i = 0; i < minBarcoddeLength; i++) {
            minBarcode.push_back(line.at(i));
        }
        found = generateBarcode(line,minBarcode);
        minBarcoddeLength++;
    }
    std::cout << "minBarcode: " << minBarcode << std::endl;

    return minBarcoddeLength-1;

}

int main() {
    std::vector<std::string> barcodes;
    if(!getData(barcodes)) {
        std::cout << "Error loading data" << std::endl;
    }

    int ans=0;
    for(auto l : barcodes) {
        ans += getMinBarcodeinstructions(l);
    }

    std::cout << "ans pt. 1: " << ans << std::endl;

    std::string barcodes2;
    if(!getDataPt2(barcodes2)) {
        std::cout << "Error loading data" << std::endl;
    }

    ans = getMinBarcodeinstructions(barcodes2);
    std::cout << "ans pt. 2: " << ans << std::endl;
    

    return 0;
}