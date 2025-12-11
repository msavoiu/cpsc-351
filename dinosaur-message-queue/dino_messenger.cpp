/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

#include <cstdlib> // std::atoi
#include <unistd.h> // sleep

/// YOUR WELCOME
#include <mqueue.h>
#include <iostream>
#include <string>
#include <map>
#include "DinoDataLoader.hpp"
#include "Dinosaur.hpp"


/// YOUR WELCOME ///////////////////////////////////////////////////////
///

using CPSC351::Databases::Dinosaurs::Dinosaur;

std::shared_ptr< std::map<size_t, Dinosaur> > loadDinosaurs(bool do_print = false);
void printDinosaur(const Dinosaur& dino);

///
/// YOUR WELCOME ///////////////////////////////////////////////////////


//	Your code here?

// Constants
int DINOSAUR_SIZE = sizeof(Dinosaur);

std::string USAGE_HINT =
"Usage: ./main [command] [options]\n"
"\n"
"Commands:\n"
"  send     [dino ids]  - Send a dinosaur. Can pass multiple IDs as separate arguments.\n"
"  receive              - Receive and print dinosaurs.\n";


class Sender {
	public:
		Sender() {
			// Define maximum room in the message queue
			attributes.mq_maxmsg = 10;
			attributes.mq_msgsize = DINOSAUR_SIZE;
			attributes.mq_curmsgs = 0;

			// Create message queue and save descriptor for later use
			mq_descriptor = mq_open(
				name.c_str(), // name
				O_CREAT | O_WRONLY | O_EXCL, // flag
				mode, // mode
				&attributes // attributes
			);

			if (mq_descriptor == (mqd_t)-1) {
				perror("mq_open error");
				exit(4);
			}
		}

		~Sender() {
			mq_close(mq_descriptor);

			if (mq_unlink(name.c_str()) == -1) {
				perror("mq_unlink error");
				exit(7);
			}
		}

		int send(std::vector<size_t> ids, std::shared_ptr<std::map<size_t, Dinosaur>> dinos) {
			for (size_t id : ids) {
				// Locate Dinosaur object
				struct Dinosaur dinosaur = dinos->at(id);

				// Add Dinosaur object to the message queue
				int send_res = mq_send(
					mq_descriptor, // descriptor
					reinterpret_cast<const char*>(&dinosaur), // msg_ptr
					DINOSAUR_SIZE, // msg_len
					0
				);

				if (send_res == -1) {
					perror("mq_send error");
					return 6;
				}
			}

			waitReceiver();

			return 0;
		}

		void waitReceiver() {
			// Retrieve initial attributes
			if (mq_getattr(mq_descriptor, &attributes) == -1) {
				perror("mq_getattr error");
				exit(5);
			}

			while (attributes.mq_curmsgs > 0) {
				sleep(1);

				// Update attributes
				if (mq_getattr(mq_descriptor, &attributes) == -1) {
					perror("mq_getattr error");
					exit(5);
				}
			}
		}

	private:
		mqd_t mq_descriptor;
		struct mq_attr attributes;

		std::string name = "/OmgSuperCoolDinosaurMessenger";
		size_t size = 10;
		int mode = 0600;
};

class Receiver {
	public:
		Receiver() {
			mq_descriptor = mq_open(
				name.c_str(), // name
				O_RDONLY // flags
			);

			if (mq_descriptor == (mqd_t)-1) {
				perror("mq_open error");
				exit(8);
			}
		}

		std::vector<Dinosaur> receive() {
			std::vector<Dinosaur> messages;

			if (mq_getattr(mq_descriptor, &attributes) == -1) {
				perror("mq_getattr error");
				exit(5);
			}

			while (attributes.mq_curmsgs > 0) {
				Dinosaur temp_dino;

				int receive_res = mq_receive(
					mq_descriptor, // descriptor
					reinterpret_cast<char*>(&temp_dino), // where received message is stored
					attributes.mq_msgsize, // message size (size of Dinosaur object)
					0
				);

				if (receive_res == -1) {
					perror("mq_receive error");
					exit(9);
				}

				messages.push_back(temp_dino);

				// Update attributes
				if (mq_getattr(mq_descriptor, &attributes) == -1) {
					perror("mq_getattr error");
					exit(5);
				}
			}

			return messages;
		}

	private:
		mqd_t mq_descriptor;
		struct mq_attr attributes;

		std::string name = "/OmgSuperCoolDinosaurMessenger";
		size_t size = 10;
		int mode = 0600;
};

int main(int argc, char * argv[])
{
	/// YOUR WELCOME
	auto dinos = loadDinosaurs(false);

	if (argc < 2) { // No mode specified
		std::cerr << USAGE_HINT;
		exit(1);
	}
	
	std::string mode = argv[1];

	if (mode == "send") {
		if (argc < 3) { // No dino ID's provided
			std::cerr << USAGE_HINT;
			exit(3);
		}

		// Read id's from command line
		std::vector<size_t> dino_ids;
		for (int i = 2; i < argc; ++i) { // start at index 2 to capture only ID arguments
			size_t id = std::atoi(argv[i]);
			dino_ids.push_back(id);
		}

		Sender sender;
		sender.send(dino_ids, dinos);

	} else if (mode == "receive") {
		if (argc > 2) {
			std::cerr << USAGE_HINT;
			return -1;
		}

		// Receive messages
		Receiver receiver;
		std::vector<Dinosaur> dino_messages = receiver.receive();

		for (const Dinosaur& dinosaur : dino_messages) {
			printDinosaur(dinosaur);
			std::cout << std::endl; // Extra newline for formatting
		}

	} else { // Bad mode
		std::cerr << USAGE_HINT;
		exit(2);
	}

	return 0;
};


/// YOUR WELCOME
std::shared_ptr< std::map<size_t, Dinosaur> > loadDinosaurs(bool do_print)
{
	CPSC351::Databases::Dinosaurs::DinoDataLoader loader;
	
	std::shared_ptr< std::map<size_t, Dinosaur> > dinos = loader.loadCSV();
	
	if ( do_print ) {
		
		std::cout << "Printing all dinosaurs ..." << std::endl;
		
		for ( auto itr = dinos->begin(); itr != dinos->end(); itr++ ) {
			
			auto dino = itr->second;
			
			printDinosaur(dino);
			std::cout << std::endl;
		}
	}
	
	return dinos;
}


///	YOUR WELCOME
void printDinosaur(const Dinosaur& dino)
{
	//
	std::cout
		<< "*** Dinosaur ***" << std::endl
		<< "> ID: " << std::to_string(dino.id_) << std::endl
		<< "> Name: " << dino.name_ << std::endl
		<< "> Diet: " << dino.diet_ << std::endl
		<< "> Period: " << dino.period_ << std::endl
		<< "> Lived in: " << dino.lived_in_ << std::endl
		<< "> Type: " << dino.type_ << std::endl
		<< "> Length: " << dino.length_ << std::endl
		<< "> Taxonomy: " << dino.taxonomy_ << std::endl
		<< "> Named by: " << dino.named_by_ << std::endl
		<< "> Species: " << dino.species_ << std::endl
		<< "> Link: " << dino.link_ << std::endl
		;
}





