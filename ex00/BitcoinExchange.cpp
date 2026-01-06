//
// Created by mperetia on 03.01.25.
//

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(){

    std::ifstream file("data.csv");
    if(!file)
      throw std::runtime_error("Error opening file");

    std::string line;
    std::size_t commaPos;
    std::getline(file, line);
    while (std::getline(file, line)) {
        commaPos = line.find(',');
        if(commaPos != std::string::npos)
          _data[line.substr(0, commaPos)] = std::stof(line.substr(commaPos + 1));
    }

}
BitcoinExchange::~BitcoinExchange(){

}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& obj){

}

bool BitcoinExchange::is_leap_year(int year) {
  return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}


int BitcoinExchange::get_valid_day(int year, int month) {
  if (month == FEBRUARY)
    return is_leap_year(year) ? 29 : 28;

  if (month == APRIL || month == JUNE || month == SEPTEMBER || month == NOVEMBER)
    return 30;

    return 31;
}

bool BitcoinExchange::is_valid_month(int month) {
  return (month >= JANUARY || month <= DECEMBER);
}

bool BitcoinExchange::is_valid_data(int year, int month, int day){

  int year_min;
  if(!_data.empty()){
    std::map<std::string, float>::iterator it = _data.begin();
    year_min = std::atoi((it->first.substr(0, 4)).c_str());
  }
  if(year_min > year){
    std::cout << "Error: wrong year" << std::endl;
    return false;
  }
  if(!is_valid_month(month)){
    std::cout << "Error: wrong month" << std::endl;
    return false;
  }

  int max_day = get_valid_day(year, month);
  if(day < 1 || day > max_day){
    std::cout << "Error: wrong day" << std::endl;
    return false;
  }
  return true;

}

bool BitcoinExchange::parseDate(const std::string& dateStr, int& year, int& month, int& day) {
  if (dateStr.length() != 10 || dateStr[4] != '-' || dateStr[7] != '-') {
    std::cout << "(Error: wrong date)";
    return false;
  }

 std::string yearStr = dateStr.substr(0, 4);
 std::string monthStr = dateStr.substr(5, 2);
 std::string dayStr = dateStr.substr(8, 2);

 year = std::atoi(yearStr.c_str());
 month = std::atoi(monthStr.c_str());
 day = std::atoi(dayStr.c_str());

    return true;
}

bool BitcoinExchange::is_valid_number(const std::string& number) {
  std::string v = trim(number);
  float value = std::atof(v.c_str());

  if(value < 0.0){
    std::cout << "Error: not a positive number" << std::endl;
    return false;
  }
  if(value > 1000.0){
    std::cout << "Error: too large number" << std::endl;
    return false;
  }
  return true;
}

std::string BitcoinExchange::trim(const std::string& str) {
  size_t first = str.find_first_not_of(" \t");
  size_t last = str.find_last_not_of(" \t");
  return (first == std::string::npos) ? "" : str.substr(first, last - first + 1);
}

void BitcoinExchange::date_calculate(std::string& data, std::size_t pipePos) {
  std::string datePart = trim(data.substr(0, pipePos));
  std::string valuePart = data.substr(pipePos + 1);
  float value = std::atof(valuePart.c_str());

  std::map<std::string, float>::iterator it = _data.lower_bound(datePart);
  if(it == _data.end() || it->first != datePart) {
    if(it == _data.begin()){
      std::cout << "Error: wrong date" << std::endl;
    }
    --it;
  }
  float price = it->second;
//  std::cout << datePart << " => " << value << " * " << price << " = " << value * price << std::endl;
  std::cout << datePart << " => " << value << " = " << value * price << std::endl;
}

void BitcoinExchange::read_print_file(std::string& filename){
  std::ifstream file(filename);
  if(!file)
    throw std::runtime_error("Error opening file");

  int year, month, day;
  std::string line;
//  std::string data;
  std::size_t pipePos;
  std::getline(file, line);
  while (std::getline(file, line)) {
    pipePos = line.find('|');
    if(pipePos == std::string::npos)
      std::cout << "Error: bad input => " << line << std::endl;
    else if(parseDate(trim(line.substr(0, pipePos)), year, month, day)
             && is_valid_data(year, month, day)
             && is_valid_number(line.substr(pipePos + 1)))
           date_calculate(line, pipePos);

  }
}

