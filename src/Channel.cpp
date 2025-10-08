#include "Channel.hpp"

Channel::Channel() : name(""), password(""), is_private(false), is_secret(false), invite_only(false) {
}

Channel::Channel(const std::string& channel_name) : name(channel_name), password(""), is_private(false), is_secret(false), invite_only(false) {
}

Channel::Channel(const std::string& channel_name, const std::string& channel_password) : name(channel_name), password(channel_password), is_private(false), is_secret(false), invite_only(false) {
}

Channel::Channel(const Channel& src) {
    *this = src;
}

Channel& Channel::operator=(const Channel& src) {
    if (this != &src) {
        name = src.name;
        users = src.users;
        nick_to_user = src.nick_to_user;
        password = src.password;
        is_private = src.is_private;
        is_secret = src.is_secret;
        invite_only = src.invite_only;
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

// User management
bool Channel::addUser(User* user) {
    if (!user || hasUser(user)) {
        return false;
    }

    // Se o canal tem senha, usar o método com senha (senha vazia)
    if (hasPassword()) {
        return addUser(user, "");
    }

    users.push_back(user);
    nick_to_user[user->nickname] = user;
    user->is_in_channel = true;
    user->channel = name;

    return true;
}

bool Channel::addUser(User* user, const std::string& provided_password) {
    if (!user || hasUser(user)) {
        return false;
    }

    // Verificar senha se o canal tiver uma
    if (hasPassword() && !checkPassword(provided_password)) {
        return false;
    }

    users.push_back(user);
    nick_to_user[user->nickname] = user;
    user->is_in_channel = true;
    user->channel = name;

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
    user->is_in_channel = false;
    user->channel = "";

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
