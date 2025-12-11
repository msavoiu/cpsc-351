/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

/**
 * This is where you'll place your function definitions.
 * 
 * Note that functions.hpp contains prototypes for each function listed below.
 * 
 * You may choose to create additional helper functions if you wish,
 * 	but their prototypes must also be added to functions.hpp
 * 
 */

/**
 * Header includes
 * The first header include has been added for you.
 * You may add additional headers below, if needed
 */
#include "functions.hpp"
#include <cstddef>
//	TODO: More header includes?
#include <iostream>
#include <fstream>


/**
 * Globals
 * We're using globals in this Assignment for simplicity
 * (they will allow us to avoid using classes)
 */

/********************************************
 * Probably don't want to mess with this area
 */
bool G_USE_MUTEXES = true;
const char * G_FILE_NAME = "sync.txt";
const size_t G_LINE_COUNT_PER_TYPE = 250000;
/********************************************/

/**
 * If you need to add custom globals, add them here:
 */
// TODO: More globals?
pthread_mutex_t mutex_lock;

/**
 * beginWriting()
 * 
 * Consider this function the main entry point for your code.
 * 
 * First, it should look at the incoming value of use_mutexes,
 *	and assign it to the global variable above, G_USE_MUTEXES.
 * 
 * Next, it should spawn two threads: One for each of Thread-A and Thread-B.
 * Each thread enters its same-named function.
 * If a thread fails to launch, throw an std::runtime_error!
 * 
 * The function should then join each thread before returning.
 */
void beginWriting(bool use_mutexes)
{
	G_USE_MUTEXES = use_mutexes;

	// Create file
	std::ofstream file(G_FILE_NAME, std::ios_base::trunc);

	pthread_t threadA;
	pthread_t threadB;

	pthread_mutex_init(&mutex_lock, nullptr);

	pthread_create(&threadA, nullptr, threadAEntry, nullptr);
	pthread_create(&threadB, nullptr, threadBEntry, nullptr);

	pthread_join(threadA, nullptr);
	pthread_join(threadB, nullptr);
}


/**
 * threadAEntry()
 * 
 * This is the entry point for Thread-A
 * 
 * It should write one type of line to your output file, many times.
 * (in fact, G_LINE_COUNT_PER_TYPE times)
 * 
 * It should have the ability to choose whether to use mutexes, or not
 * Have it examine the value of the global variable G_USE_MUTEXES,
 * 	and use knowledge to decide whether to lock/unlock mutexes, or not.
 * 
 * You can read the global variable G_FILE_NAME for the target file name.
 * 
 * If you get a warning about the return value, just return nullptr or NULL
 */
void* threadAEntry(void* param)
{
	std::ofstream file(G_FILE_NAME, std::ios::app);

	for (size_t i = 0; i < G_LINE_COUNT_PER_TYPE; ++i) {

		// Lock
		if (G_USE_MUTEXES){
			pthread_mutex_lock(&mutex_lock);
		}

		for (int n = 0; n < 10; ++n) {
			file << n << " ";
			file.flush();
		}
		file << "\n";
		file.flush();

		// Unlock
		if (G_USE_MUTEXES){
			pthread_mutex_unlock(&mutex_lock);
		}
	
	}
	file.close();

	return nullptr;
}

/**
 * threadBEntry()
 * 
 * This function should behave the same way as threadAEntry(),
 * 	but write a different type of line.
 */
void* threadBEntry(void* param)
{
	std::ofstream file(G_FILE_NAME, std::ios::app);

	std::string characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

	for (size_t i = 0; i < G_LINE_COUNT_PER_TYPE; ++i) {

		// Lock
		if (G_USE_MUTEXES){
			pthread_mutex_lock(&mutex_lock);
		}

		for (char c : characters) {
			file << c << " ";
			file.flush();
		}
		file << "\n";
		file.flush();

		// Unlock
		if (G_USE_MUTEXES){
			pthread_mutex_unlock(&mutex_lock);
		}
	}
	file.close();

	return nullptr;
}













