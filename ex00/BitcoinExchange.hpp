//
// Created by mperetia on 03.01.25.
//

#pragma once

#include <iostream>
#include <map>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>

enum Month {
    JANUARY = 1, FEBRUARY, MARCH, APRIL,
    MAY, JUNE, JULY, AUGUST,
    SEPTEMBER, OCTOBER, NOVEMBER, DECEMBER
};

class BitcoinExchange {
    private:
      std::map<std::string, float> _data;
    public:
      BitcoinExchange();
      BitcoinExchange& operator=(const BitcoinExchange& other);
      BitcoinExchange(const BitcoinExchange& obj);
      ~BitcoinExchange();

      bool parseDate(const std::string& dateStr, int& year, int& month, int& day);
      bool is_leap_year(int year);
      int get_valid_day(int year, int month);


      void read_print_file(std::string& filename);
      //void is_valid_file(std::string& filename);
       bool is_valid_year(std::string year);
       bool is_valid_month(int month);
       bool is_valid_data(int year, int month, int day);
       bool is_valid_number(const std::string& number);

       std::string trim(const std::string& str);
       void date_calculate(std::string& data, std::size_t pipePos);
};



