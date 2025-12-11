/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

//
#include "Executor.hpp"
#include "Parser.hpp"
#include <iostream>


///	Your welcome
Executor::Executor(){}


//
bool Executor::executeCommand(char * command)
{
	return (system(command) == 0);
}


//
void* Executor::threadRunner(void* param)
{
	// void* parameter means a pointer to any data type
	std::vector<std::string>* parts = static_cast<std::vector<std::string>*>(param);

	if (parts->empty()) {
		return nullptr;
	}
	
	std::string command = Parser::recombineParts(*parts);

	if (system(command.c_str()) == -1) {
		std::cerr << "Execution error: " << command << '\n';
	}

	return nullptr;
}

