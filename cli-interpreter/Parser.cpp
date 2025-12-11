/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

//
#include "Parser.hpp"
#include <iostream>
#include <unordered_set>

/// Your welcome
Parser::Parser() {}

/**
 * The parseCommand method received a constant character pointer
 * representing a raw command line, and parses it into separate parts.
 * Each part represents one argument. For example, "ping -c 5 192.168.1.1"
 * would result in the following list of parts (aka arguments)
 * Arg[0] == ping
 * Arg[1] == -c
 * Arg[2] == 5
 * Arg[3] == 192.168.1.1
 * 
 * The function will return the generated vector of arguments to the caller.
 */
std::vector<std::string> Parser::parseCommand(const char * command)
{
	bool quoted_mode = false;
	bool backslash = false;

	std::vector<std::string> parsed;
	std::string part;

	while (*command != '\0') {
		char character = *command;

		if (backslash) {
			part.push_back(character);
			backslash = false;

		} else if (character == '\\') {
			backslash = true;

		} else if (character == '"') {
			quoted_mode = !quoted_mode;

		} else if (character == ' ' && !quoted_mode) {
			if (!part.empty()) {
				parsed.push_back(part);
				part.clear();
			}

		} else {
			part.push_back(character);
		}

		// Advance pointer to the next character
		++command;
	}

	// Once loop finishes executing, command has finished parsing.

	// If quotes were not closed or backslashes included without leading characters, command is invalid
	if (quoted_mode || backslash) {
		throw std::runtime_error("Invalid command!\n(Found null terminator while in quote or escape mode)\n");
	}

	// Push back last part if the loop terminated before we could add it
	if (!part.empty()) {
		parsed.push_back(part);
	}

	return parsed;

}

/**
 * The recombineParts method receives a constant reference to a vector-of-strings,
 * and recombines them into a command that system() can use.
 * The idea here is fairly easy:
 * - Start with an empty string.
 * - Iterate over each part.
 * - For each part, iterate over each character it contains.
 * - For each character, append it to the new string,
 *     making sure to add a backslash before any quote or backslash characters.
 * - Separate each part with a space
 * 
 * You'll also want to quote each argument but the first.
 * 
 * Example:
 * {"ping", "-c", "1", "192.168.1.1"} becomes: ping "-c" "1" "192.168.1.1"
 * 
 * The function will return the string to the caller.
 */
std::string Parser::recombineParts(const std::vector<std::string>& parts)
{
	if (parts.empty()) {
		return "";
	}

	std::string combined_command = parts[0];

	// Quote every argument after the first
	for (int i = 1; i < parts.size(); ++i) {
		combined_command += " ";

		combined_command += "\"";

		for (char character : parts[i]) {
			if (character == '"' || character == '\\') {
				combined_command += "\\";
			}
			combined_command += character;
		}
		combined_command += "\"";
	}

	return combined_command;
}

/**
 * The isCommandEmpty takes a vector of parsed command parts
 * and decides if it is empty or not.
 * Return true is the incoming vector is empty, false otherwise
 */
bool Parser::isCommandEmpty(const std::vector<std::string>& parts)
{
	return (parts.size() == 0);
}

/**
 * The isValidProgram function takes in a string representing the name or path
 * to a program to be executed.
 * If the program is in our list of valid/acceptable programs, it returns true
 * Otherwise, it returns false
 */
bool Parser::isValidProgram(std::string program)
{
	return (valid_programs.count(program) > 0);
}

/// Your welcome
bool Parser::isValidProgram(const std::vector<std::string>& parts)
{
	if ( !parts.empty() ) {
		return Parser::isValidProgram(parts[0]);
	}
	
	return false;
}

/// Your welcome
bool Parser::isValidProgram(const char * program) { return Parser::isValidProgram(std::string(program)); }

/**
 * The printParts function simply prints out a list of command line parts (aka arguments)
 * First, print "Parts:" on a line.
 * Next, loop over each part and print "> [a] == b",
 *   where 'a' represents the part's index,
 *   and 'b' represents the part's value.
 */
void Parser::printParts(const std::vector<std::string>& parts)
{
	std::cout << "Parts:\n";

	for (int i = 0; i < parts.size(); ++i) {
		std::cout << "> [" << i << "] == " << parts[i] << '\n';
	}
}

std::unordered_set<std::string> Parser::valid_programs = {
	"ls",
	"df",
	"pwd",
	"ps",
	"gedit",
	"echo",
	"ping"
};
