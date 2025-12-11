
/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

//
#include <iostream>
#include "Executor.hpp"
#include "Parser.hpp"
#include <cstring> // strcpy

//
int main()
{
	std::cout << "Welcome to my command line interpreter (aka shell)\n";
	std::cout << "Written by Madeline Savoiu\n";

	std::string recombined;

	while (true) {
		std::cout << "\nEnter next command\n==> ";

		// Receive input from user
		char input[8192];
		std::cin.getline(input, 8192);

		std::vector<std::string> command_parts = Parser::parseCommand(input);
		
		// Print arguments provided to the interpreter
		Parser::printParts(command_parts);

		// Recombine command
		recombined = Parser::recombineParts(command_parts);

		// Exit early if exit command parsed
		if (command_parts[0] == "exit" || command_parts[0] == "quit ") {
			break;
		}

		char recombined_command[8192];
		strcpy(recombined_command, recombined.c_str()); // copy into duplicate to get a non-const char* for executeCommand

		if (!Parser::isValidProgram(command_parts[0])) {
			std::cout << "Invalid command!\n(Unknown program)\n";
			continue;
		}

		// Execute command
		
        pthread_t thread;
        pthread_create(&thread, nullptr, Executor::threadRunner, &command_parts);
        pthread_join(thread, nullptr);
	}

	std::cout << "Thanks for using my interpreter. Goodbye!\n\n";

	return 0;
}

