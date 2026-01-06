//
// Created by mperetia on 22.05.25.
//

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <sstream>

class RPN {
private:
		std::stack<int> stack;


        RPN(const RPN &other);
        RPN &operator=(const RPN &obj);

        bool isOpetator(const std::string &s) const;
        bool isNumber(const std::string &s) const;
    	int calculateOperation(int a, int b, const std::string &op);
public:
		RPN();
        ~RPN();

		int executeRPN(const std::string &input);


};



#endif //RPN_HPP
