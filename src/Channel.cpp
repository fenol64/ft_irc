#include "Channel.hpp"

Channel::Channel() : name(""), password(""), is_private(false), is_secret(false), invite_only(false), topic_restricted(false), user_limit(0), topic("") {
}

Channel::Channel(const std::string& channel_name) : name(channel_name), password(""), is_private(false), is_secret(false), invite_only(false), topic_restricted(false), user_limit(0), topic("") {
}

Channel::Channel(const std::string& channel_name, const std::string& channel_password) : name(channel_name), password(channel_password), is_private(false), is_secret(false), invite_only(false), topic_restricted(false), user_limit(0), topic("") {
}

Channel::Channel(const Channel& src) {
    *this = src;
}

Channel& Channel::operator=(const Channel& src) {
    if (this != &src) {
        name = src.name;
        users = src.users;
        nick_to_user = src.nick_to_user;
        operators = src.operators;
        password = src.password;
        is_private = src.is_private;
        is_secret = src.is_secret;
        invite_only = src.invite_only;
        topic_restricted = src.topic_restricted;
        user_limit = src.user_limit;
        topic = src.topic;
    }
    return *this;
}

Channel::~Channel() {
}

// Getters
const std::string& Channel::getName() const {
    return name;
}

const std::vector<User*>& Channel::getUsers() const {
    return users;
}

size_t Channel::getUserCount() const {
    return users.size();
}

bool Channel::hasPassword() const {
    return !password.empty();
}

bool Channel::isPrivate() const {
    return is_private;
}

bool Channel::isSecret() const {
    return is_secret;
}

bool Channel::isInviteOnly() const {
    return invite_only;
}

bool Channel::isTopicRestricted() const {
    return topic_restricted;
}

size_t Channel::getUserLimit() const {
    return user_limit;
}

const std::string& Channel::getTopic() const {
    return topic;
}

// User management
bool Channel::addUser(User* user) {
    if (!user || hasUser(user)) {
        return false;
    }

    // Check user limit
    if (!canJoin()) {
        return false;
    }

    if (invite_only && !isInvited(user)) {
        return false;
    }

    // Se o canal tem senha, usar o método com senha (senha vazia)
    if (hasPassword()) {
        return addUser(user, "");
    }

    users.push_back(user);
    nick_to_user[user->nickname] = user;
    user->joinChannel(name);

    return true;
}

bool Channel::addUser(User* user, const std::string& provided_password) {
    if (!user || hasUser(user)) {
        return false;
    }

    // Check user limit
    if (!canJoin()) {
        return false;
    }

    // Verificar senha se o canal tiver uma
    if (hasPassword() && !checkPassword(provided_password)) {
        return false;
    }

    // Verificar se o canal é somente convite e se o usuário foi convidado
    if (invite_only && !isInvited(user)) {
        return false;
    }

    users.push_back(user);
    nick_to_user[user->nickname] = user;
    user->joinChannel(name);

    // Remover o usuário da lista de convidados quando ele entrar
    if (isInvited(user)) {
        removeInvite(user);
    }

    return true;
}bool Channel::removeUser(User* user) {
    if (!user || !hasUser(user)) {
        return false;
    }

    // Remove from vector
    for (std::vector<User*>::iterator it = users.begin(); it != users.end(); ++it) {
        if (*it == user) {
            users.erase(it);
            break;
        }
    }

    // Remove from map
    nick_to_user.erase(user->nickname);

    // Update user status
    user->leaveChannel(name);

    return true;
}

bool Channel::hasUser(User* user) const {
    if (!user) {
        return false;
    }

    for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
        if (*it == user) {
            return true;
        }
    }
    return false;
}

bool Channel::hasUser(const std::string& nickname) const {
    return nick_to_user.find(nickname) != nick_to_user.end();
}

User* Channel::getUserByNick(const std::string& nickname) const {
    std::map<std::string, User*>::const_iterator it = nick_to_user.find(nickname);
    if (it != nick_to_user.end()) {
        return it->second;
    }
    return NULL;
}

// Channel operations
void Channel::broadcastMessage(const std::string& message, User* sender) {
    // Esta função agora é um placeholder, pois o broadcast é feito diretamente no Server
    // para ter acesso ao método send_message
    (void)message;
    (void)sender;
}

std::string Channel::getUsersListString() const {
    std::string result = "";
    for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
        if (!result.empty()) {
            result += " ";
        }
        // Add @ prefix for operators
        if (isOperator(*it)) {
            result += "@";
        }
        result += (*it)->nickname;
    }
    return result;
}

bool Channel::isEmpty() const {
    return users.empty();
}

// Channel settings
void Channel::setPassword(const std::string& new_password) {
    password = new_password;
}

void Channel::removePassword() {
    password = "";
}

bool Channel::checkPassword(const std::string& provided_password) const {
    if (!hasPassword()) {
        return true; // Sem senha, sempre permite
    }
    return password == provided_password;
}

void Channel::setPrivate(bool private_mode) {
    is_private = private_mode;
}

void Channel::setSecret(bool secret_mode) {
    is_secret = secret_mode;
}

void Channel::setInviteOnly(bool invite_mode) {
    invite_only = invite_mode;
}

void Channel::setTopicRestricted(bool topic_mode) {
    topic_restricted = topic_mode;
}

void Channel::setUserLimit(size_t limit) {
    user_limit = limit;
}

void Channel::removeUserLimit() {
    user_limit = 0;
}

void Channel::setTopic(const std::string& new_topic) {
    topic = new_topic;
}

bool Channel::canJoin() const {
    if (user_limit == 0) {
        return true; // No limit set
    }
    return users.size() < user_limit;
}

bool Channel::canSetTopic(User* user) const {
    if (!topic_restricted) {
        return true; // Anyone can set topic
    }
    return isOperator(user); // Only operators can set topic when restricted
}

bool Channel::addOperator(User* user) {
    if (!user || isOperator(user)) {
        return false;
    }
    operators[user->nickname] = user;
    return true;
}

bool Channel::removeOperator(User* user) {
    if (!user || !isOperator(user)) {
        return false;
    }
    operators.erase(user->nickname);
    return true;
}

bool Channel::isOperator(User* user) const {
    if (!user) {
        return false;
    }
    return operators.find(user->nickname) != operators.end();
}

// Invite management
void Channel::addInvite(User* user) {
    if (!user || isInvited(user)) {
        return;
    }
    invited_users.push_back(user);
}

void Channel::removeInvite(User* user) {
    if (!user) {
        return;
    }

    for (std::vector<User*>::iterator it = invited_users.begin(); it != invited_users.end(); ++it) {
        if (*it == user) {
            invited_users.erase(it);
            break;
        }
    }
}

bool Channel::isInvited(User* user) const {
    if (!user) {
        return false;
    }

    for (std::vector<User*>::const_iterator it = invited_users.begin(); it != invited_users.end(); ++it) {
        if (*it == user) {
            return true;
        }
    }
    return false;
}
