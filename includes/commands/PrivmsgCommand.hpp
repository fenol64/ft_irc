#ifndef PRIVMSGCOMMAND_HPP
#define PRIVMSGCOMMAND_HPP

#include "Command.hpp"

class PrivmsgCommand : public Command {
public:
    PrivmsgCommand();
	PrivmsgCommand(const PrivmsgCommand& src);
	PrivmsgCommand& operator=(const PrivmsgCommand& src);
    virtual ~PrivmsgCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;

private:
    bool isChannelTarget(const std::string& target);
    void sendToChannel(Server* server, User* user, const std::string& target, const std::string& message);
    void sendToUser(Server* server, User* user, const std::string& target, const std::string& message);
};

#endif
