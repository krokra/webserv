#ifndef REQUEST_HPP
#define REQUEST_HPP
#include <iostream>
#include <map>
#include <string>
#include <unistd.h>
#include <cstring>
#include <sstream>

class Request {
	public:
		Request();
		~Request();
		bool readRequest(int fd, char* buffer);
		bool parseRequest();
		bool hasFullHeader();
		std::string getMethod() const { return _method; }
		std::string getPath() const { return _path; }
		std::string getHttpVersion() const { return _httpVersion; }
		std::map<std::string, std::string> getHeaders() const { return _headers; }
		std::string getBody() const { return _body; }
		void printRequest() const;
	private:
		std::string _rawString;
		std::string _method;
		std::string _path;
		std::string _httpVersion;
		std::string _body;
		std::map<std::string, std::string> _headers;
};

#endif