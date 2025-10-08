#include "Channel.hpp"

Channel::Channel() : name("") {
}

Channel::Channel(const std::string& channel_name) : name(channel_name) {
}

Channel::Channel(const Channel& src) {
    *this = src;
}

Channel& Channel::operator=(const Channel& src) {
    if (this != &src) {
        name = src.name;
        users = src.users;
        nick_to_user = src.nick_to_user;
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

// User management
bool Channel::addUser(User* user) {
    if (!user || hasUser(user)) {
        return false;
    }
    
    users.push_back(user);
    nick_to_user[user->nickname] = user;
    user->is_in_channel = true;
    user->channel = name;
    
    return true;
}

bool Channel::removeUser(User* user) {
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
