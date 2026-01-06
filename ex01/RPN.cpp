//
// Created by mperetia on 22.05.25.
//

#include "RPN.hpp"

RPN::RPN(){}

RPN::~RPN(){}

RPN::RPN(const RPN& obj) {
  *this = obj;
}
RPN& RPN::operator=(const RPN& obj) {return *this;}


int RPN::calculateOperation(int upper, int lower, const std::string &op){
  if (op == "+"){ return  lower + upper;}
  else if (op == "-"){ return lower - upper;}
  else if (op == "*"){ return lower * upper;}
  else if (op == "/"){
    if(upper == 0)
       throw std::invalid_argument("Divide by zero");
    return lower/upper;
  }else {
    std::cerr << "RPN::calculateOperation: ERror " << op << std::endl;
    return 0;
  }
}
bool RPN::isNumber(const std::string &s) const{
  return (s.length() == 1 && s[0] >= '0' && s[0] <= '9');
}

bool RPN::isOpetator(const std::string &s) const{
  return (s == "+" || s == "-" || s == "*" || s == "/");
}

int RPN::executeRPN(const std::string &input){
  //std::cout << input << std::endl;
  std::istringstream iss(input);
  std::string token;
  while (iss >> token) {
    if(isNumber(token)){
      stack.push(token[0] - '0');
    }
    else if(isOpetator(token)){
      if(stack.size() < 2)
        throw std::runtime_error("RPN::executeRPN: RPN::stack.size() != 2");
      int upper = stack.top();
      stack.pop();
      int lower = stack.top();
      stack.pop();
      int result = calculateOperation(upper,lower,token);
      stack.push(result);
      //std::cout <<"lower = " << lower << "\nupper = " << upper << "\nresult = " << result << std::endl;
    }
    else {
      throw std::runtime_error("Error bad syntax");
    }
  }

  if (stack.size() != 1)
    throw std::runtime_error("Error: Invalid expression");
  //std::cout << stack.top() << std::endl;
  return stack.top();
}
