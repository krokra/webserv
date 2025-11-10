#include "../inc/Client.hpp"

Client::Client(int fd) : _fd(fd), _state(READING) {
	std::memset(readBuffer, 0, sizeof(readBuffer));
}

Client::~Client() {};

void Client::readData() {
	std::memset(readBuffer, 0, sizeof(readBuffer));
	int bytesRead = read(_fd, readBuffer, sizeof(readBuffer));
	if (bytesRead <= 0) {
		std::cout << "Client disconnected: " << _fd << std::endl;
		close(_fd);
		_state = CLOSED;
		return ;
	}
	std::string request(readBuffer);
	std::string firstLine = request.substr(0, request.find("\r\n"));
	if (firstLine.find(" ") == std::string::npos)
    	return;
	std::string path = firstLine.substr(firstLine.find(" ") + 1);
	path = path.substr(0, path.find(" "));
	if (path == "/")
		path = "/index.html";
	std::string filename = "." + path;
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
