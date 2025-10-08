#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <vector>
#include <map>
#include "User.hpp"

class Channel {
private:
    std::string name;
    std::vector<User*> users;
    std::map<std::string, User*> nick_to_user;
    
protected:

public:
    Channel();
    Channel(const std::string& channel_name);
    Channel(const Channel& src);
    Channel& operator=(const Channel& src);
    ~Channel();
    
    // Getters
    const std::string& getName() const;
    const std::vector<User*>& getUsers() const;
    size_t getUserCount() const;
    
    // User management
    bool addUser(User* user);
    bool removeUser(User* user);
    bool hasUser(User* user) const;
    bool hasUser(const std::string& nickname) const;
    User* getUserByNick(const std::string& nickname) const;
    
    // Channel operations
    void broadcastMessage(const std::string& message, User* sender = NULL);
    std::string getUsersListString() const;
    bool isEmpty() const;
};

#endif
