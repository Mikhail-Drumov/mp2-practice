#include <cmath>
#include "token.h"

const std::map<std::string, OperationInformation> TokenOperation::OperationTable = {
	{ std::string("+"),         OperationInformation(2, 2, false, [](double a, double b) {return a + b;})     },
	{ std::string("-"),         OperationInformation(2, 2, false, [](double a, double b) {return a - b;})     },
	{ std::string("*"),         OperationInformation(2, 2, false, [](double a, double b) {return a * b;})     },
	{ std::string("/"),         OperationInformation(2, 2, false, [](double a, double b) {return a / b;})     },
	{ std::string("- (unary)"), OperationInformation(2, 2, false, [](double a, double b) {return -a;})        },
	{ std::string("**"),        OperationInformation(2, 2, true,  [](double a, double b) {return pow(a, b);}) }
};