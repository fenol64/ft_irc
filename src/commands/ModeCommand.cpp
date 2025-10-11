#include "commands/ModeCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"
#include "Channel.hpp"
#include <sstream>
#include <cctype>

ModeCommand::ModeCommand() {
}

ModeCommand::ModeCommand(const ModeCommand& src): Command(src) {
	*this = src;
}

ModeCommand& ModeCommand::operator=(const ModeCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

ModeCommand::~ModeCommand() {
}

std::string ModeCommand::getName() const {
    return "MODE";
}

std::string ModeCommand::numToString(int num) {
    std::stringstream ss;
    ss << num;
    return ss.str();
}

bool ModeCommand::isChannelTarget(const std::string& target) {
    return !target.empty() && (target[0] == '#' || target[0] == '&');
}

void ModeCommand::showChannelModes(Server* server, User* user, Channel* channel, const std::string& target) {
    std::string modes = "+";
    if (channel->isInviteOnly()) modes += "i";
    if (channel->isTopicRestricted()) modes += "t";
    if (channel->hasPassword()) modes += "k";
    if (channel->getUserLimit() > 0) modes += "l";

    std::string mode_params = "";
    if (channel->hasPassword()) mode_params += " *"; // Don't reveal actual password
    if (channel->getUserLimit() > 0) mode_params += " " + numToString(channel->getUserLimit());

    sendReply(server, user, "324", target + " " + modes + mode_params);
}

void ModeCommand::processChannelModes(Server* server, User* user, Channel* channel, const Message& msg) {
    std::string target = msg.params[0];

    // Check if user is operator for mode changes
    if (!channel->isOperator(user)) {
        sendError(server, user, "482", target + " :You're not channel operator");
        return;
    }

    // Processar mudanças de modo
    std::string mode_change = msg.params[1];
    bool adding = true;
    size_t param_index = 2;
    std::string confirmed_modes = "";
    std::string confirmed_params = "";

    for (size_t i = 0; i < mode_change.length(); ++i) {
        char mode_char = mode_change[i];

        if (mode_char == '+') {
            adding = true;
            confirmed_modes += "+";
        } else if (mode_char == '-') {
            adding = false;
            confirmed_modes += "-";
        } else if (mode_char == 'i') {
            // Invite-only mode
            channel->setInviteOnly(adding);
            confirmed_modes += "i";
        } else if (mode_char == 't') {
            // Topic restriction mode
            channel->setTopicRestricted(adding);
            confirmed_modes += "t";
        } else if (mode_char == 'k') {
            // Channel key (password) mode
            if (adding) {
                if (param_index < msg.params.size()) {
                    channel->setPassword(msg.params[param_index]);
                    confirmed_modes += "k";
                    confirmed_params += " " + msg.params[param_index];
                    param_index++;
                } else {
                    sendError(server, user, "461", "MODE :Not enough parameters");
                }
            } else {
                channel->removePassword();
                confirmed_modes += "k";
            }
        } else if (mode_char == 'o') {
            // Operator privilege mode
            if (param_index < msg.params.size()) {
                std::string target_nick = msg.params[param_index];
                User* target_user = channel->getUserByNick(target_nick);

                if (target_user) {
                    if (adding) {
                        if (channel->addOperator(target_user)) {
                            confirmed_modes += "o";
                            confirmed_params += " " + target_nick;
                        }
                    } else {
                        if (channel->removeOperator(target_user)) {
                            confirmed_modes += "o";
                            confirmed_params += " " + target_nick;
                        }
                    }
                } else {
                    sendError(server, user, "401", target_nick + " :No such nick/channel");
                }
                param_index++;
            } else {
                sendError(server, user, "461", "MODE :Not enough parameters");
            }
        } else if (mode_char == 'l') {
            // User limit mode
            if (adding) {
                if (param_index < msg.params.size()) {
                    std::string limit_str = msg.params[param_index];
                    bool is_valid_number = true;
                    for (size_t j = 0; j < limit_str.length(); ++j) {
                        if (!std::isdigit(limit_str[j])) {
                            is_valid_number = false;
                            break;
                        }
                    }

                    if (is_valid_number && !limit_str.empty()) {
                        size_t limit = std::atoi(limit_str.c_str());
                        if (limit > 0) {
                            channel->setUserLimit(limit);
                            confirmed_modes += "l";
                            confirmed_params += " " + limit_str;
                        }
                    }
                    param_index++;
                } else {
                    sendError(server, user, "461", "MODE :Not enough parameters");
                }
            } else {
                channel->removeUserLimit();
                confirmed_modes += "l";
            }
        } else {
            // Unknown mode
            std::string unknown_mode(1, mode_char);
            sendError(server, user, "472", unknown_mode + " :is unknown mode char to me");
        }
    }

    // Confirmar mudança de modo para todos no canal (só se houve mudanças)
    if (!confirmed_modes.empty() && confirmed_modes != "+" && confirmed_modes != "-") {
        std::string mode_msg = ":" + user->nickname + "!" + user->username + "@" + user->ip_addr + " MODE " + target + " " + confirmed_modes + confirmed_params;

        const std::vector<User*>& users = channel->getUsers();
        for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
            server->send_message((*it)->fd, mode_msg);
        }
    }
}

void ModeCommand::execute(Server* server, User* user, const Message& msg) {
    if (msg.params.size() < 1) {
        sendError(server, user, "461", "MODE :Not enough parameters");
        return;
    }

    std::string target = msg.params[0];

    // Verificar se é um canal
    if (isChannelTarget(target)) {
        Channel* channel = server->get_channel(target);
        if (!channel) {
            sendError(server, user, "403", target + " :No such channel");
            return;
        }

        // Check if user is in the channel
        if (!channel->hasUser(user)) {
            sendError(server, user, "442", target + " :You're not on that channel");
            return;
        }

        // Se não há mais parâmetros, mostrar modes atuais
        if (msg.params.size() == 1) {
            showChannelModes(server, user, channel, target);
            return;
        }

        processChannelModes(server, user, channel, msg);
    } else {
        // User mode (not implemented for this project)
        sendError(server, user, "502", ":Cannot change mode for other users");
    }
}
