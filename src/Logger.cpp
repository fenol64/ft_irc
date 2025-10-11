#include "Logger.hpp"

Logger::Logger() {
}

Logger::Logger(const Logger &src) {
	*this = src;
}

Logger& Logger::operator=(const Logger &src) {
	(void)src;
	return *this;
}

Logger::~Logger() {
}

