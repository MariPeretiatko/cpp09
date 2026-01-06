#include <iostream>
#include <cstdlib>
#include <fstream>
#include <map>


#include "Colors.hpp"
#include "BitcoinExchange.hpp"

int main(int argc, char ** argv) {

  if(argc != 2) {
    std::cout << "need the filename" << std::endl;
    exit(0);
  }
  BitcoinExchange bitcoinExchange;
//  try{
    std::string filename = argv[1];
    bitcoinExchange.read_print_file(filename);

//  }catch(){}

//  std::string file = "input.txt";
//  bitcoinExchange.read_print_file(file);
//  std::map<std::string, float> data;
//
//  data["2009-01-02"] = 1.5;
//  data["banana"] = 2.3;
//  data["orange"] = 3.0;
//
//  std::map<std::string, float>::iterator it;
//  for (it = data.begin(); it != data.end(); ++it) {
//    std::string key = it->first;
//    float value = it->second;
//    int yaer =  std::atoi((it->first.substr(0, 4)).c_str());
//    std::cout << yaer << " => " << value << std::endl;
//  }

  return 0;
}