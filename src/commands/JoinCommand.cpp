#include "commands/JoinCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Logger.hpp"

JoinCommand::JoinCommand() {
}

JoinCommand::JoinCommand(const JoinCommand& src): Command(src) {
	*this = src;
}

JoinCommand& JoinCommand::operator=(const JoinCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

JoinCommand::~JoinCommand() {
}

std::string JoinCommand::getName() const {
    return "JOIN";
}

bool JoinCommand::isValidChannelName(const std::string& name) {
    return !name.empty() && (name[0] == '#' || name[0] == '&');
}

void JoinCommand::execute(Server* server, User* user, const Message& msg) {
    if (msg.params.size() < 1) {
        sendError(server, user, "461", "JOIN :Not enough parameters");
        return;
    }

    std::string channel_name = msg.params[0];
    std::string password = "";

    // Se uma senha foi fornecida
    if (msg.params.size() >= 2) {
        password = msg.params[1];
    }

    // Validar nome do canal
    if (!isValidChannelName(channel_name)) {
        sendError(server, user, "403", channel_name + " :No such channel");
        return;
    }
    // checar se canal esta em invite only mode
    // Channel* channel = server->get_channel(channel_name);

    bool join_success = false;
    if (password.empty()) {
        join_success = server->join_channel(user, channel_name);
    } else {
        join_success = server->join_channel(user, channel_name, password);
    }

    if (join_success) {
        Logger::info("User " + user->nickname + " joined channel " + channel_name);
    } else {
        // Verificar se é erro de senha ou canal não existe
        Channel* channel = server->get_channel(channel_name);
        if (channel && channel->hasPassword()) {
            sendError(server, user, "475", channel_name + " :Cannot join channel (+k)");
        } else {
            sendError(server, user, "403", channel_name + " :No such channel");
        }
    }
}
