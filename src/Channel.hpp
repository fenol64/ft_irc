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
    std::string password;  // Senha do canal (vazia se não tiver senha)
    bool is_private;       // Canal privado (modo +p)
    bool is_secret;        // Canal secreto (modo +s)
    bool invite_only;      // Somente convite (modo +i)

protected:

public:
    Channel();
    Channel(const std::string& channel_name);
    Channel(const std::string& channel_name, const std::string& channel_password);
    Channel(const Channel& src);
    Channel& operator=(const Channel& src);
    ~Channel();

    // Getters
    const std::string& getName() const;
    const std::vector<User*>& getUsers() const;
    size_t getUserCount() const;
    bool hasPassword() const;
    bool isPrivate() const;
    bool isSecret() const;
    bool isInviteOnly() const;

    // User management
    bool addUser(User* user);
    bool addUser(User* user, const std::string& provided_password);
    bool removeUser(User* user);
    bool hasUser(User* user) const;
    bool hasUser(const std::string& nickname) const;
    User* getUserByNick(const std::string& nickname) const;

    // Channel settings
    void setPassword(const std::string& new_password);
    void removePassword();
    bool checkPassword(const std::string& provided_password) const;
    void setPrivate(bool private_mode);
    void setSecret(bool secret_mode);
    void setInviteOnly(bool invite_mode);

    // Channel operations
    void broadcastMessage(const std::string& message, User* sender = NULL);
    std::string getUsersListString() const;
    bool isEmpty() const;
};

#endif
