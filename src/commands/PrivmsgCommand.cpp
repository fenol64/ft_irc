#include "commands/PrivmsgCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Channel.hpp"

PrivmsgCommand::PrivmsgCommand() {
}

PrivmsgCommand::PrivmsgCommand(const PrivmsgCommand& src): Command(src) {
	*this = src;
}

PrivmsgCommand& PrivmsgCommand::operator=(const PrivmsgCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

PrivmsgCommand::~PrivmsgCommand() {
}

std::string PrivmsgCommand::getName() const {
    return "PRIVMSG";
}

bool PrivmsgCommand::isChannelTarget(const std::string& target) {
    return !target.empty() && (target[0] == '#' || target[0] == '&');
}

void PrivmsgCommand::sendToChannel(Server* server, User* user, const std::string& target, const std::string& message) {
    Channel *channel = server->get_channel(target);
    if (!channel) {
        sendError(server, user, "403", target + " :No such channel");
        return;
    }

    if (!channel->hasUser(user)) {
        sendError(server, user, "404", target + " :Cannot send to channel");
        return;
    }

    // Enviar mensagem para todos no canal
    std::string channel_msg = ":" + user->prefix + " PRIVMSG " + target + " :" + message;
    const std::vector<User*>& users = channel->getUsers();
    for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
        if (*it != user) { // Não enviar para o próprio usuário
            server->send_message((*it)->fd, channel_msg);
        }
    }
}

void PrivmsgCommand::sendToUser(Server* server, User* user, const std::string& target, const std::string& message) {
    User *target_usr = server->get_user_by_nickname(const_cast<std::string&>(target));
    if (!target_usr) {
        sendError(server, user, "401", target + " :No such nick/channel");
        return;
    }
    user->send_message_to_user(target_usr, message);
}

void PrivmsgCommand::execute(Server* server, User* user, const Message& msg) {
    if (msg.params.size() < 2) {
        sendError(server, user, "461", "PRIVMSG :Not enough parameters");
        return;
    }

    std::string target = msg.params[0];
    std::string message = msg.params[1];

    if (isChannelTarget(target)) {
        sendToChannel(server, user, target, message);
    } else {
        sendToUser(server, user, target, message);
    }
}
