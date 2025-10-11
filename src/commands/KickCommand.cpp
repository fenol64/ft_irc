#include "commands/KickCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Channel.hpp"
#include "Logger.hpp"

KickCommand::KickCommand() {
}

KickCommand::KickCommand(const KickCommand& src): Command(src) {
	*this = src;
}

KickCommand& KickCommand::operator=(const KickCommand& src) {
	if (this != &src) {
	}
	return *this;
}

KickCommand::~KickCommand() {
}

std::string KickCommand::getName() const {
    return "KICK";
}

bool KickCommand::isValidChannelName(const std::string& name) {
    return !name.empty() && (name[0] == '#' || name[0] == '&');
}

void KickCommand::execute(Server* server, User* user, const Message& msg) {
    // KICK #channel nickname [reason]
    if (msg.params.size() < 2) {
        sendError(server, user, "461", "KICK :Not enough parameters");
        return;
    }

    std::string channel_name = msg.params[0];
    std::string target_nick = msg.params[1];
    std::string reason = "kicked";

    // Se uma razão foi fornecida
    if (msg.params.size() >= 3) {
        reason = msg.params[2];
    }

    // Validar nome do canal
    if (!isValidChannelName(channel_name)) {
        sendError(server, user, "403", channel_name + " :No such channel");
        return;
    }

    // Verificar se o canal existe
    Channel* channel = server->get_channel(channel_name);
    if (!channel) {
        sendError(server, user, "403", channel_name + " :No such channel");
        return;
    }

    // Verificar se o usuário está no canal
    if (!channel->hasUser(user)) {
        sendError(server, user, "442", channel_name + " :You're not on that channel");
        return;
    }

    // Verificar se o usuário é operador do canal
    if (!channel->isOperator(user)) {
        sendError(server, user, "482", channel_name + " :You're not channel operator");
        return;
    }

    // Verificar se o usuário alvo existe e está no canal
    User* target_user = channel->getUserByNick(target_nick);
    if (!target_user) {
        sendError(server, user, "401", target_nick + " :No such nick/channel");
        return;
    }

    if (!channel->hasUser(target_user)) {
        sendError(server, user, "441", target_nick + " " + channel_name + " :They aren't on that channel");
        return;
    }

    // Executar o kick
    // Enviar mensagem KICK para todos os usuários do canal
    std::string kick_msg = ":" + user->prefix + " KICK " + channel_name + " " + target_nick + " :" + reason;
    const std::vector<User*>& users = channel->getUsers();
    for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
        server->send_message((*it)->fd, kick_msg);
    }

    // Remover o usuário do canal
    channel->removeUser(target_user);

    // Log da ação
    Logger::info("User " + target_nick + " was kicked from " + channel_name + " by " + user->nickname + " (reason: " + reason + ")");

    // Se o canal ficar vazio, removê-lo
    server->remove_empty_channel(channel_name);
}
