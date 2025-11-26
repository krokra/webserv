#include "../inc/Client.hpp"

Client::Client(int fd) : _fd(fd), _state(READING) {
	std::memset(readBuffer, 0, sizeof(readBuffer));
}

Client::~Client() {};

void Client::readData() {
	Request request;
	if (!request.readRequest(_fd, readBuffer)) {
		_state = CLOSED;
		close(_fd);
		return ;
	}
	if (request.hasFullHeader()) {
		_state = READY;
	}
	request.parseRequest();
	std::cout << "----- Received Request -----" << std::endl;
	request.printRequest();
	std::string filename = "." + request.getPath();
	std::ifstream fileToSend(filename.c_str());
	std::string fileResponse;
	if (fileToSend.is_open()) {
		std::string fileContent((std::istreambuf_iterator<char>(fileToSend)), std::istreambuf_iterator<char>());
		fileResponse = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" + fileContent;
	} else {
		fileResponse = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>";
	}
	send(_fd, fileResponse.c_str(), fileResponse.size(), 0);
	std::cout << "Read from client socket : " << readBuffer << std::endl;
	_state = CLOSED;
}

int Client::getFd() const {
	return _fd;
}

ClientState Client::getState() const {
	return _state;
}

void Client::setState(ClientState newState) {
	this->_state = newState;
}
