/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

#include <sys/mman.h> // shm_open, mmap, munmap
#include <fcntl.h> // O_ constants

#include <unistd.h> // ftruncate
#include <sys/types.h> // ftruncate

#include <string> // std::string
#include <cstring> // std::strlen, std::strcpy

#include <stdexcept> // std::runtime_error
#include <iostream> // std::cerr

#include <unistd.h> // sleep

class Sender {
	public:
		// Constructor creates the shared memory segment
		Sender() {

			// Return file descriptor for the newly created segment
			int shm_fd = shm_open(
				segment_name.c_str(), // name
				O_CREAT | O_RDWR, // flags
				0600); // mode

			// Catch error during shared memory segment creation
			if (shm_fd == -1) {
				// throw std::runtime_error("Sender was unable to create a shared memory segment");
				perror("Unable to create shared memory segment");
				exit(6);
			}

			segment_fd = shm_fd;
			
			// Resize shared memory segment to 1024 bytes
			int resize_result = ftruncate(shm_fd, 1024);
			if (resize_result == -1) {
				perror("Unable to resize shared memory segment");
				exit(6);
			}

			// Return a pointer to the starting address of the segment so we can write to it
			void* shm_mapping = mmap(
				NULL, // addr
				1024, // length
				PROT_READ | PROT_WRITE, // protections
				MAP_SHARED, // flag
				shm_fd, // file descriptor
				0 // offset
			);

			if (shm_mapping == MAP_FAILED) {
				perror("Failed to map shared memory segment");
				exit(6);
			}

			// Update member variable with segment's mapping so other methods can use it
			segment = shm_mapping;

		}

		int send(const char* message) {
			// Cast void pointer into message type (C-string)
			char* segment_ptr = static_cast<char*>(segment);

			// Write to shared memory segment
			std::strcpy(
				segment_ptr, // destination
				message // source
			);

			sleep(5);

			return 0;
		}

		// Destructor (deallocate and exit)
		~Sender() {
			munmap(
				segment, // addr
				1024 // length
			);
			close(segment_fd);
			shm_unlink(segment_name.c_str());
		}
	
		private:
			std::string segment_name = "/HeyProfessorPThisIsCool";
			int segment_fd;
			void* segment;
};

class Receiver {
	public:
		Receiver() {
			// Attempt to open the segment
			int shm_fd = shm_open(
				segment_name.c_str(), // name
				O_RDONLY, // flag
				0 // mode (0 because the object already exists (created by Sender))
			);

			// Catch error
			if (shm_fd == -1) {
				// throw std::runtime_error("The receiver was unable to open the shared memory segment");
			    perror("Failed to open shared memory segment");
    			exit(7);
			}

			segment_fd = shm_fd;

			// Return a pointer to the starting address of the segment so we can read from it
			void* shm_mapping = mmap(
				NULL, // addr
				1024, // length
				PROT_READ, // protections
				MAP_SHARED, // flag
				shm_fd, // file descriptor
				0 // offset
			);

			if (shm_mapping == MAP_FAILED) {
				perror("Failed to map shared memory segment");
				exit(7);
			}

			// Update member variable with segment's mapping so other methods can use it
			segment = shm_mapping;
		};

		std::string receive() {
			// Cast void pointer into message type (C-string)
			char* message_ptr = static_cast<char*>(segment);
			
			std::string message(message_ptr);

			return message;
		}

		~Receiver() {
			munmap(segment, 1024);
			close(segment_fd);
		}

	private:
		std::string segment_name = "/HeyProfessorPThisIsCool";
		int segment_fd;
		void* segment;
};

int main(int argc, char** argv)
{
	if (argc < 2) {
		// std::cerr << "Error: No mode (send/receive) was specified" << std::endl;
		std::cerr
			<< "Usage: ./main [command] [options]\n\n"
			<< "Commands:\n"
			<< "  send    [message]  - Send a message\n"
			<< "  receive [wrapper]  - Receive a message and print it inside the specified wrapper, if provided\n";

		return 2;
	}

	// Retrieve mode from command line
	std::string command = argv[1];


	if (command == "receive") { // RECEIVER MODE ------------------------------
		// Error handling
		if (argc > 4) {
			std::cerr << "Error: Too many arguments provided" << std::endl;
			return 1;
		}
		
		std::string wrap = "";
		if (argc == 3) { // Additional wrap argument provided
			wrap = argv[2];
		}

		// Call Receiver
		try {
			Receiver receiver;
			std::string received_message = receiver.receive();
			std::cout << wrap << received_message << wrap << std::endl;

		} catch (const std::runtime_error& err) {
			std::cerr << "Error: " << err.what() << std::endl;
			return 7;
		}


	} else if (command == "send") { // SENDER MODE ----------------------------
		// Error handling
		if (argc < 3) {
			// std::cerr << "Error: No message provided in send mode" << std::endl;
			std::cerr
				<< "Usage: ./main [command] [options]\n\n"
				<< "Commands:\n"
				<< "  send    [message]  - Send a message\n"
				<< "  receive [wrapper]  - Receive a message and print it inside the specified wrapper, if provided\n";
			return 4;
		} else if (argc > 3) {
			std::cerr << "Error: Too many arguments provided" << std::endl;
			return 1;
		}

		std::string message = argv[2];
		if (message.size() > 1023) {
			std::cerr << "Error: Message too long" << std::endl;
			return 5;
		}

		try {
			Sender sender;
			int send_result = sender.send(message.c_str());

			if (send_result != 0) {
				return 6;
			}

		} catch (const std::runtime_error& err) {
			std::cerr << "Error: " << err.what() << std::endl;
			return 6;
		}


	} else { // BAD MODE ------------------------------------------------------
		// std::cerr << "Error: A mode other than send/receive was specified" << std::endl;
		std::cerr
			<< "Usage: ./main [command] [options]\n\n"
			<< "Commands:\n"
			<< "  send    [message]  - Send a message\n"
			<< "  receive [wrapper]  - Receive a message and print it inside the specified wrapper, if provided\n";
		return 3;
	}


	// Exit
	return 0;
}

