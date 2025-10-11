#include "commands/NamesCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Channel.hpp"

NamesCommand::NamesCommand() {
}

NamesCommand::NamesCommand(const NamesCommand& src): Command(src) {
	*this = src;
}

NamesCommand& NamesCommand::operator=(const NamesCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

NamesCommand::~NamesCommand() {
}

std::string NamesCommand::getName() const {
    return "NAMES";
}

void NamesCommand::execute(Server* server, User* user, const Message& msg) {
    if (msg.params.size() < 1) {
        sendError(server, user, "461", "NAMES :Not enough parameters");
        return;
    }

    std::string channel_name = msg.params[0];
    Channel *channel = server->get_channel(channel_name);

    if (!channel) {
        // Canal não existe, retorna lista vazia
        sendReply(server, user, "366", channel_name + " :End of /NAMES list");
        return;
    }

    // Send user list
    std::string users_list = channel->getUsersListString();
    sendReply(server, user, "353", "= " + channel_name + " :" + users_list);

    // Send end of names
    sendReply(server, user, "366", channel_name + " :End of /NAMES list");
}
