#include "commands/InviteCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Channel.hpp"
#include "Logger.hpp"

InviteCommand::InviteCommand() {
}

InviteCommand::InviteCommand(const InviteCommand& src): Command(src) {
	*this = src;
}

InviteCommand& InviteCommand::operator=(const InviteCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

InviteCommand::~InviteCommand() {
}

std::string InviteCommand::getName() const {
    return "INVITE";
}

bool InviteCommand::isValidChannelName(const std::string& name) {
    return !name.empty() && (name[0] == '#' || name[0] == '&');
}

void InviteCommand::execute(Server* server, User* user, const Message& msg) {
    // INVITE nickname #channel
    if (msg.params.size() < 2) {
        sendError(server, user, "461", "INVITE :Not enough parameters");
        return;
    }

    std::string target_nick = msg.params[0];
    std::string channel_name = msg.params[1];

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

    // Verificar se o usuário é operador do canal (necessário para INVITE)
    if (!channel->isOperator(user)) {
        sendError(server, user, "482", channel_name + " :You're not channel operator");
        return;
    }

    // Verificar se o usuário alvo existe
    User* target_user = server->get_user_by_nickname(target_nick);
    if (!target_user) {
        sendError(server, user, "401", target_nick + " :No such nick/channel");
        return;
    }

    // Verificar se o usuário alvo já está no canal
    if (channel->hasUser(target_user)) {
        sendError(server, user, "443", target_nick + " " + channel_name + " :is already on channel");
        return;
    }

    // Adicionar o usuário à lista de convidados do canal (se existir)
    channel->addInvite(target_user);

    // Enviar confirmação para quem fez o convite
    sendReply(server, user, "341", target_nick + " " + channel_name);

    // Enviar notificação de convite para o usuário alvo
    std::string invite_msg = ":" + user->prefix + " INVITE " + target_nick + " " + channel_name;
    server->send_message(target_user->fd, invite_msg);

    // Log da ação
    Logger::info("User " + user->nickname + " invited " + target_nick + " to channel " + channel_name);
}
