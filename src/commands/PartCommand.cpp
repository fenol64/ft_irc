#include "commands/PartCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Logger.hpp"

PartCommand::PartCommand() {
}

PartCommand::PartCommand(const PartCommand& src): Command(src) {
	*this = src;
}

PartCommand& PartCommand::operator=(const PartCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

PartCommand::~PartCommand() {
}

std::string PartCommand::getName() const {
    return "PART";
}

void PartCommand::execute(Server* server, User* user, const Message& msg) {
    if (msg.params.size() < 1) {
        sendError(server, user, "461", "PART :Not enough parameters");
        return;
    }

    std::string channel_name = msg.params[0];

    if (server->part_channel(user, channel_name)) {
        Logger::info("User " + user->nickname + " left channel " + channel_name);
    } else {
        sendError(server, user, "442", channel_name + " :You're not on that channel");
    }
}
