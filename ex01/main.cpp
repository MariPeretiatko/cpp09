#include <iostream>
#include <cstdlib>



#include "RPN.hpp"

#include "Colors.hpp"

int main(int argc, char ** argv) {
  if (argc != 2) {
    std::cerr << "Error bad input" << std::endl;
    return 1;
  }
  try{
    	RPN rpn;
        const std::string input = argv[1];
        std::cout << rpn.executeRPN(input) << std::endl;
  }
  catch(const std::exception &e){
    std::cerr << e.what() << std::endl;
  }

  return 0;
}