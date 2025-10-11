#include "commands/TopicCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Channel.hpp"
#include "Message.hpp"

TopicCommand::TopicCommand() {
}

TopicCommand::TopicCommand(const TopicCommand& src): Command(src) {
	*this = src;
}

TopicCommand& TopicCommand::operator=(const TopicCommand& src) {
	if (this != &src) {
		(void)src;
	}
	return *this;
}

TopicCommand::~TopicCommand() {
}

std::string TopicCommand::getName() const {
    return "TOPIC";
}

bool TopicCommand::isValidChannelName(const std::string& name) {
    if (name.empty() || name[0] != '#') {
        return false;
    }

    // Canal deve ter pelo menos 2 caracteres (#a)
    if (name.length() < 2) {
        return false;
    }

    // Não deve conter espaços, vírgulas ou caracteres de controle
    for (size_t i = 1; i < name.length(); i++) {
        char c = name[i];
        if (c == ' ' || c == ',' || c == '\0' || c == '\r' || c == '\n' || c == 7) {
            return false;
        }
    }

    return true;
}

void TopicCommand::showTopic(Server* server, User* user, Channel* channel, const std::string& channel_name) {
    if (!channel) {
        // 403 ERR_NOSUCHCHANNEL
        server->send_message(user->fd, ":localhost 403 " + user->nickname + " " + channel_name + " :No such channel\r\n");
        return;
    }

    // Verificar se usuário está no canal
    if (!channel->hasUser(user)) {
        // 442 ERR_NOTONCHANNEL
        server->send_message(user->fd, ":localhost 442 " + user->nickname + " " + channel_name + " :You're not on that channel\r\n");
        return;
    }

    std::string topic = channel->getTopic();
    if (topic.empty()) {
        // 331 RPL_NOTOPIC
        server->send_message(user->fd, ":localhost 331 " + user->nickname + " " + channel_name + " :No topic is set\r\n");
    } else {
        // 332 RPL_TOPIC
        server->send_message(user->fd, ":localhost 332 " + user->nickname + " " + channel_name + " :" + topic + "\r\n");
    }
}

void TopicCommand::setTopic(Server* server, User* user, Channel* channel, const std::string& channel_name, const std::string& new_topic) {
    if (!channel) {
        // 403 ERR_NOSUCHCHANNEL
        server->send_message(user->fd, ":localhost 403 " + user->nickname + " " + channel_name + " :No such channel\r\n");
        return;
    }

    // Verificar se usuário está no canal
    if (!channel->hasUser(user)) {
        // 442 ERR_NOTONCHANNEL
        server->send_message(user->fd, ":localhost 442 " + user->nickname + " " + channel_name + " :You're not on that channel\r\n");
        return;
    }

    // Verificar se o canal tem o modo +t (só operadores podem alterar tópico)
    if (channel->isTopicRestricted() && !channel->isOperator(user)) {
        // 482 ERR_CHANOPRIVSNEEDED
        server->send_message(user->fd, ":localhost 482 " + user->nickname + " " + channel_name + " :You're not channel operator\r\n");
        return;
    }

    // Definir novo tópico
    channel->setTopic(new_topic);

    // Notificar todos os usuários do canal sobre a mudança
    std::string topic_msg = ":" + user->nickname + "!" + user->username +
        "@" + user->ip_addr + " TOPIC " + channel_name + " :" + new_topic + "\r\n";

    const std::vector<User*>& users = channel->getUsers();
    for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
        server->send_message((*it)->fd, topic_msg);
    }
}

void TopicCommand::execute(Server* server, User* user, const Message& msg) {
    if (!user->is_registered) {
        // 451 ERR_NOTREGISTERED
        server->send_message(user->fd, ":localhost 451 " + user->nickname + " :You have not registered\r\n");
        return;
    }

    if (msg.params.empty()) {
        // 461 ERR_NEEDMOREPARAMS
        server->send_message(user->fd, ":localhost 461 " + user->nickname + " TOPIC :Not enough parameters\r\n");
        return;
    }

    std::string channel_name = msg.params[0];

    // Verificar se é um nome de canal válido
    if (!isValidChannelName(channel_name)) {
        // 403 ERR_NOSUCHCHANNEL
        server->send_message(user->fd, ":localhost 403 " + user->nickname + " " + channel_name + " :No such channel\r\n");
        return;
    }

    Channel* channel = server->get_channel(channel_name);

    // Se há apenas o nome do canal, mostrar tópico atual
    if (msg.params.size() == 1) {
        showTopic(server, user, channel, channel_name);
        return;
    }

    // Se há tópico para definir - juntar todos os parâmetros após o nome do canal
    std::string new_topic;
    for (size_t i = 1; i < msg.params.size(); i++) {
        if (i > 1) new_topic += " ";
        new_topic += msg.params[i];
    }

    setTopic(server, user, channel, channel_name, new_topic);
}
