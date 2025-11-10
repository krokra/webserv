#include "../inc/Server.hpp"

Server Serv;

void signal_handler(int signal) {
	std::cout << "Stopping server....." << std::endl;
	Serv.stop();
}

int main() {
    signal(SIGINT, signal_handler);
	Serv.init(2323);
	Serv.run();
    return (0);
}