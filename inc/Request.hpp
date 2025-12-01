#ifndef REQUEST_HPP
#define REQUEST_HPP
#include <iostream>
#include <map>
#include <string>
#include <unistd.h>
#include <cstring>
#include <cstdlib>
#include <sstream>

enum BodyType {
	NO_BODY,
	CONTENT_LENGTH,
	CHUNKED
};

class Request {
	public:
		Request();
		~Request();
		bool readRequest(int fd, char* buffer);
		bool parseRequest();
		bool hasFullHeader() const;
		bool getHeadersDone() const { return _headersDone; };
		std::string getMethod() const { return _method; }
		std::string getPath() const { return _path; }
		std::string getHttpVersion() const { return _httpVersion; }
		const std::multimap<std::string, std::string>& getHeaders() const { return _headers; }
		std::string getBody() const { return _body; }
		bool hasBody() const;
		bool isBodyComplete() const;
		BodyType getBodyType() const;
		void extractBody();
		void printRequest() const;
		bool verifyHostHeader() const;
		bool headerConflicts() const;
		bool validContentLength() const;
		bool validateHTTPVersion() const;
		bool requestValidation() const;
	private:
		std::string _rawString;
		std::string _method;
		std::string _path;
		std::string _httpVersion;
		std::string _body;
		std::multimap<std::string, std::string> _headers;
		bool _headersDone;
};

#endif