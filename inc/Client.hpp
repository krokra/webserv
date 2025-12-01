#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <signal.h>
#include <fstream>
#include <poll.h>
#include <vector>
#include <stdlib.h>
#include <cstring>
#include "Request.hpp"

enum ClientState {
	CLOSED,
	READING,
	READY
};

class Client {
	private:
		int _fd;
		char readBuffer[1024];
		std::string writeBuffer;
		ClientState _state;
		Request _request;
	public:
		Client(int fd);
		~Client();

		void readData();
		void sendData();
		int getFd() const;
		ClientState getState() const;
		void setState(ClientState newState);
};

#endif