/*
Name: Madeline Savoiu
CWID: 884984097
Email: savoiu@csu.fullerton.edu
*/

/**
 * 
 * Most of your work goes here.
 * 
 * Use this file to implement the functions declared in Chat.hpp
 * 
 * Do not place implementation into Chat.hpp; That's what this file is for.
 * 
 */

//
#include "./Chat.hpp"


//
#include <string>


//	TODO: More includes?
#include <sys//socket.h> // socket
#include <netinet/in.h> // sockaddr_in
#include <unistd.h> // close
#include <arpa/inet.h> //  inet_addr
#include <iostream>


///	Main namespace for this class
namespace CPSC351
{
	/*************************************************************
	 * Begin non-member functions, or regular "global" functions *
	 *************************************************************/
	
	/**
	 * 
	 * Non-member function (regular function) that will
	 * 	serve as an entry point for the sender thread.
	 * 
	 * Once inside this function, re-cast 'param' to a 'Chat*'
	 * 	and use it to call on a member function for your Chat
	 * 	instance.
	 * 
	 * This is a pattern sometimes used to wrap C++ class objects
	 * 	around C functions.
	 * 
	 * This function has been completed for you.
	 * 
	 * You must complete c_receiverThread on your own
	 * 
	 * (your welcome)
	 * 
	 */
	void* c_senderThread(void* param)
	{
		//	Grab the 'this' pointer, so we can get back inside our instance
		Chat* this_ = static_cast<Chat*>(param);
		this_->senderThread();
		
		return NULL;
	}
	
	/**
	 * Same idea as c_senderThread, but this should call
	 * 	the Chat::receiverThread() method.
	 */
	void* c_receiverThread(void* param)
	{
		Chat* this_ = static_cast<Chat*>(param);
		this_->receiverThread();

		return NULL;
	}
	
	/***********************************************************
	 * End non-member functions, or regular "global" functions *
	 ***********************************************************/

	/**
	 * Constructor
	 * 
	 * Remember the listening port, the outgoing hostname
	 * 	and the outgoing port.
	 */
	Chat::Chat(int port_listen, std::string hostname, int port_out)
	{
		port_listen_ = port_listen;
		port_out_ = port_out;
		hostname_ = hostname;
	}
	
	/**
	 * Destructor
	 * 
	 * Perform appropriate cleanup operations here, if any
	 * 
	 * Try closing the sockets here
	 */
	Chat::~Chat()
	{
		closeListeningSocket();
		closeOutboundSocket();
	}
	
	/**
	 * The run() function starts the chat session with these basic steps:
	 * 
	 * 1. Call the two functions that create sockets.
	 * 
	 * 2. Call this->spawnThreads(),
	 *      which will in turn spawn the sender and receiver threads,
	 *      and save the thread IDs to member variables.
	 * 
	 * 3. Call this->joinThreads(), which will join the threads.
	 * 
	 */
	void Chat::run()
	{
		initOutboundSocket();
		initListeningSocket();

		spawnThreads();

		joinThreads();
	}
	
	/**
	 * 
	 * Return true if the listening socket is "valid"; false otherwise
	 * 
	 * Probably want to rely on isSocketValid() to avoid repeating code
	 * 
	 */
	bool Chat::isListeningSocketValid() const
	{
		return isSocketValid(socket_listen_);
	}
	
	/**
	 * Initialize/create the listening socket that will receive data
	 *   from your chat partner.
	 * 
	 * You'll want to do the following things:
	 * 
	 * 1. Close the listening socket by calling closeListeningSocket(),
	 *      just in case its already open.
	 * 
	 * 2. Create and configure a sockaddr_in struct that listens
	 *      on the UDP port assigned to this->port_listen_.
	 * 
	 *    You probably want to use a bind address of INADDR_ANY,
	 *      so the socket can listen on all IP addresses for your computer.
	 * 
	 * 3. Create an actual UDP datagram internet socket.
	 * 
	 * 4. Throw a runtime error if the socket fails to create
	 * 
	 * 5. Bind the socket so the sockaddr_in struct's information
	 * 
	 * 6. Throw a runtime error if the socket fails to bind
	 * 
	 * 7. Remember the created socket as a member variable
	 */

	void Chat::initListeningSocket()
	{
		// CLOSE EXISTING SOCKET
		closeListeningSocket();

		// CREATE STRUCT TO HOLD BIND ADDRESS
		// https://linux.die.net/man/7/ip
		// https://www.gta.ufrj.br/ensino/eel878/sockets/sockaddr_inman.html

		struct sockaddr_in listen_addr;
		listen_addr.sin_family = AF_INET;
		listen_addr.sin_port = htons(port_listen_);  // htons converts to network byte order
		listen_addr.sin_addr.s_addr = INADDR_ANY;

		socket_listen_ = socket(AF_INET, SOCK_DGRAM, 0);
		if (socket_listen_ == -1) {
			throw std::runtime_error("Failed to open listening socket");
		}

		// BIND SOCKET
		if (bind(socket_listen_, (struct sockaddr*)&listen_addr, sizeof(listen_addr)) == -1) {
			closeListeningSocket();
			throw std::runtime_error("Failed to bind listening socket");
		}
	}
	
	/**
	 * Simply return the listening socket
	 */
	int Chat::getListeningSocket() const
	{
		return socket_listen_;
	}
	
	/**
	 * 
	 * Close the listening socket, if it's currently valid.
	 * 
	 * Probably want to rely on closeSocket() to avoid repeating code
	 * 
	 */
	void Chat::closeListeningSocket()
	{
		closeSocket(socket_listen_); // Should pass by reference
	}
	
	/**
	 * 
	 * Return true if the outbound socket is "valid"; false otherwise
	 * 
	 * Probably want to rely on isSocketValid() to avoid repeating code
	 * 
	 */
	bool Chat::isOutboundSocketValid() const
	{
		return isSocketValid(socket_out_);
	}
	
	/**
	 * Initialize/Create the outbound socket that will send data
	 *   to your chat parter.
	 * 
	 * You'll want to do the following:
	 * 
	 * 1. Call closeOutboundSocket(), just in case it's already valid
	 * 
	 * 2. Create a UDP datagram internet socket
	 * 
	 * 3. Throw a runtime error if the socket fails to create
	 * 
	 * 4. Remember the socket as a member variable
	 */
	void Chat::initOutboundSocket()
	{
		// CLOSE EXISTING OUTBOUND SOCKET
		closeOutboundSocket();

		// CREATE UDP DATAGRAM SOCKET
		socket_out_ = socket(AF_INET, SOCK_DGRAM, 0);
		if (socket_out_ == -1) {
			throw std::runtime_error("Failed to create outbound socket");
		}
	}
	
	/**
	 * Simply return the outbound socket
	 */
	int Chat::getOutboundSocket() const
	{
		return socket_out_;
	}
	
	/**
	 * 
	 * Close the outbound socket, if it's currently valid.
	 * 
	 * Probably want to rely on closeSocket() to avoid repeating code
	 * 
	 */
	void Chat::closeOutboundSocket()
	{
		closeSocket(socket_out_);
	}
	
	/**
	 * Handle input that the user has entered
	 * 
	 * 1. If the user has entered the string "q" or "Q",
	 *      print the string "Sending quit!" and
	 *      call on this->quit()
	 * 
	 * 2. If the user has entered anything else,
	 *      send the input to a call to this->sendChatMessage()
	 */
	void Chat::handleUserInput(std::string input)
	{
		if (input == "q" || input == "Q") {
			std::cout << "Sending quit!";
			quit();
		} else {
			sendChatMessage(input);
		}
	}
	
	/**
	 * Send a chat message!
	 * 
	 * 1. Return immediately if the message is empty
	 * 
	 * 2. Throw a runtime error if the outbound isn't valid
	 * 
	 * 3. Create a sockaddr_in struct and fill it with data pointing to
	 * 	the outbound hostname and outgoing port
	 * 
	 * 4. Send the data with sendto()
	 * 
	 * 5. If no bytes were sent, throw a runtime error
	 * 
	 * 6. Otherwise you're done
	 * 
	 * You would normally want to send your data in a loop,
	 * 	piece by piece (checking the return value of sendto) until
	 *  its done. But for the purposes of this project, we can
	 * 	probably just assume one call to sendto() ends up sending
	 * 	the entire chat message.
	 */
	void Chat::sendChatMessage(std::string message)
	{
		if (message.empty()) {
			return;
		}

		if (!isSocketValid(socket_out_)) {
			throw std::runtime_error("Outbound socket is invalid");
		}

		struct sockaddr_in dest_addr;
		dest_addr.sin_family = AF_INET;
		dest_addr.sin_port = htons(port_out_);
		dest_addr.sin_addr.s_addr = inet_addr(hostname_.c_str());

		ssize_t bytes_sent = sendto(
			socket_out_, // sockfd
			message.c_str(), // buf
			message.size() + 1, // len
			0, // flags
			(struct sockaddr*)&dest_addr, // dest_addr
			sizeof(dest_addr) // addrlen
		);

		if (bytes_sent <= 0) {
			throw std::runtime_error("Failed to send message");
		}
	}
	
	/**
	 * Receive a chat message
	 * 
	 * Start by throwing a runtime error if the listening socket isn't valid
	 * 
	 * In this program, each chat message should end with a null terminator.
	 * It is possible that one call to recv() might only give you part of a messsage,
	 * 	and not have a null terminator at the end. Thus, you need to figure out
	 * 	a way to call recv() in a loop, and concatenate characters received
	 * 	until you see the null terminator.
	 * Once you see the null terminator, return the entire concatenated string.
	 * 
	 * Here is an idea:
	 * 
	 * 	1. Start with an empty string to represent the message you have received
	 * 
	 *  2. Enter into a while loop
	 * 
	 *  2a. Try to receive some data from the listening socket
	 * 
	 * 	2b. If the received length is -1, pretend you have received "SOCKETERROR" and break the loop
	 * 
	 * 	2c. If the data you have received doesn't contain a null terminator at the end,
	 * 		add one artificially so you can concatenate it onto your message string
	 * 
	 * 	2d. If the data you received contains a null terminator at the end,
	 * 		this is the end of the current chat message. Add the piece you've just
	 * 		received to the message string and break the loop.
	 * 
	 *  4. Return the message you have received.
	 * 
	 * Note that this function uses a call to recv() with no
	 * 	consideration for timing out or select(), which means the
	 * 	thread could get stuck forever if your partner were to disconnect.
	 * 
	 * This is why - when someone ends the chat session - we have BOTH
	 * 	partners send the quit sequence.
	 */
	std::string Chat::receiveChatMessage()
	{
		// THROW ERROR IF LISTENING SOCKET IS INVALID
		if (!isListeningSocketValid()) {
			throw std::runtime_error("Listening socket is invalid");
		}

		// Make the buffer the max buffer size in the event the entire message is sent at once?
		char buffer[BUFFER_SIZE];

		std::string message = "";
		std::string message_fragment;

		// CALL RECV TO RECEIVE AND PUT TOGETHER 'CHUNKS' OF THE MESSAGE
		// https://linux.die.net/man/2/recv
		while (true) {
			ssize_t bytes_received = recv(
				socket_listen_, // sockfd
				buffer, // buf
				sizeof(buffer) - 1, // len
				0 // flags
			);

			if (bytes_received <= 0) {
				message = "SOCKETERROR";
				break;
			}

			// Break when the message is finished
			if (buffer[bytes_received - 1] == '\0') {
				message.append(buffer, bytes_received-1);
				break;
			} else {
				message.append(buffer, bytes_received);
			}
		}

		return message;
	}
	
	/**
	 * Do whatever needs to be done based on the chat message
	 * 	you have just received from your chat partner
	 * 
	 * If you've detected that the Chat::QUIT_SEQUENCE appears
	 * 	in *any part* of the received chat message,
	 *  print "*** Buddy has disconnected ***" on a line,
	 * 	then print "(press enter to exit if stuck)" on
	 *  another line so the user knows how to break
	 * 	the std::getline() call. Then, call this->quit() to
	 * 	perform quitstuffs
	 * 
	 * Otherwise, print "Buddy > " and then the received
	 * 	chat message.
	 */
	void Chat::handleReceivedChatMessage(std::string message)
	{
		// contains() should work with C++23
		if (message.contains(QUIT_SEQUENCE)) {
			std::cout << "*** Buddy has disconnected ***" << std::endl 
					  << "(press enter to exit if stuck)" << std::endl;
			quit();

		} else {
			std::cout << "Buddy > " << message << std::endl;
		}
	}
	
	/**
	 * Properly quit the chat session
	 * 
	 * 1. Set this->quitting_ to true, so loops elsewhere know to break
	 * 		(don't worry about race conditions; this app is simple)
	 * 
	 * 2. Send Chat::QUIT_SEQUENCE as a message to your partner
	 * 		THREE TIMES, so they have a good chance to exit their loop, too.
	 */
	void Chat::quit()
	{
		quitting_ = true;
		
		for (int i = 0; i < 3; ++i) {
			sendChatMessage(QUIT_SEQUENCE);
		}
	}
	
	///	Return true if the chat app wants to quit; False otherwise
	bool Chat::isQuitting()
	{
		return quitting_;
	}
	
	/**
	 * Return true if the socket is valid, false otherwise
	 * 
	 * The most proper way to detect a valid socket
	 * 	is by calling getsockopt() and checking the return value.
	 * 
	 * However, for simplicity, we can just say
	 * 	that a "valid" socket will have an integer value of at least 1
	 */
	bool Chat::isSocketValid(int sock) const
	{
		return (sock > 0);
	}
	
	/**
	 * Close a socket
	 * 
	 * Notice this takes a socket by REFERENCE
	 * 
	 * This means you can call on it to close either of your sockets
	 * 	and expect it will properly modify the correct member variable
	 * 
	 * 1. If the socket isn't valid, return immediately
	 * 
	 * 2. close() the socket
	 * 
	 * 3. Set the socket's value to Chat::INVALID_SOCKET,
	 * 		which is just -1
	 */
	void Chat::closeSocket(int& sock)
	{
		if (isSocketValid(sock)) {
			close(sock);
			sock = INVALID_SOCKET;
		}
	}
	
	/**
	 * Spawn the sender and receiver threads.
	 * 
	 * The sending thread should enter into c_senderThread(),
	 * 	which in turn will call the current instance's Chat::senderThread()
	 * 
	 * The receiving thread should enter into c_receiverThread(),
	 * 	which in turn will call the current instance's Chat::receiverThread()
	 * 
	 * You'll also want to remember thread IDs with member variables.
	 * 
	 * Don't forget to check for errors, and throw when unsuccessful
	 */
	void Chat::spawnThreads()
	{
		// https://man7.org/linux/man-pages/man3/pthread_create.3.html

		// SPAWN SENDER THREAD
		int res = pthread_create(
			&tid_sender_, // thread
			NULL, // attr
			c_senderThread, // start_routine
			nullptr // arg
		);

		if (res == -1) {
        	throw std::runtime_error("Failed to spawn sender thread");
		}

		// CREATE RECEIVER THREAD
		res = pthread_create(
			&tid_receiver_,
			NULL, 
			c_receiverThread,
			nullptr
		);

		if (res == -1) {
        	throw std::runtime_error("Failed to spawn receiver thread");
		}
	}
	
	/**
	 * senderThread() is just a loop that calls on two other
	 * 	functions to handle user input.
	 * 
	 * 1. Enter into a loop.
	 * 
	 * 2. Grab an std::string of the user's input by calling
	 *      on the member function getUserInput().
	 * 
	 * 3. Call on the member function handleUserInput()
	 *      to actually handle the user's input.
	 * 
	 * 4. Break the loop if the member variable this->quitting_ is true.
	 * 
	 * 5. Otherwise, keep looping.
	 * 
	 */
	void Chat::senderThread()
	{
		while (!quitting_) {
			std::string input = getUserInput();
			handleUserInput(input);
		}
	}
	
	/**
	 * receiverThread() is just a loop that continually tries to receive
	 * data from your chat partner.
	 * 
	 * 1. Enter into a loop.
	 * 
	 * 2. Call this->receiveChatMessage() to get a string from
	 *      your chat partner.
	 * 
	 * 3. Call on this->handleReceivedChatMessage() with the string.
	 * 
	 * 4. Break the loop if the member variable this->quitting_ is true.
	 * 
	 * 5. Otherwise, keep looping.
	 * 
	 */
	void Chat::receiverThread()
	{
		while (!quitting_) {
			std::string received = receiveChatMessage();
			handleReceivedChatMessage(received);
		}
	}
	
	/**
	 * Get user input from the keyboard and return as an std::string
	 * 
	 * 1. Prompt the user for input with:
	 *    "Enter message (or q to quit) > "
	 * 
	 * 2. Use std::getline (or similar) to fetch an entire line
	 *      of user input.
	 * 
	 * 3. Return the line as an std::string
	 */
	std::string Chat::getUserInput()
	{
		std::cout << "Enter message (or q to quit) > ";

		std::string input;
		std::getline(std::cin, input);

		return input;
	}
	
	/**
	 * This is where you should join the two threads spawned by
	 * your program: The sender thread and the receiver thread.
	 * 
	 * Remember, you should be able to find thread IDs in member variables.
	 * 
	 * Don't forget to check for errors.
	 * 
	 * Do not join threads elsewhere in this program.
	 */
	void Chat::joinThreads()
	{
		// https://man7.org/linux/man-pages/man3/pthread_join.3.html

		// JOIN SENDER THREAD
		int res = pthread_join(
			tid_sender_,
			NULL
		);

		if (res != 0) {
			throw std::runtime_error("Failed to join sender thread");
		}

		// JOIN RECEIVER THREAD
		res = pthread_join(
			tid_receiver_,
			NULL
		);

		if (res != 0) {
			throw std::runtime_error("Failed to join receiver thread");
		}
	}
}












