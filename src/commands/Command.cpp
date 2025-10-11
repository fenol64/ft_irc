#include "commands/Command.hpp"
#include "Server.hpp"
#include "User.hpp"

Command::Command() {
}

Command::Command(const Command& src) {
	*this = src;
}

Command& Command::operator=(const Command& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

Command::~Command() {
}

void Command::sendError(Server* server, User* user, const std::string& code, const std::string& message) {
    std::string error_msg = code + " " + user->nickname + " " + message;
    server->send_message(user->fd, error_msg);
}

void Command::sendReply(Server* server, User* user, const std::string& code, const std::string& message) {
    std::string reply_msg = code + " " + user->nickname + " " + message;
    server->send_message(user->fd, reply_msg);
}
