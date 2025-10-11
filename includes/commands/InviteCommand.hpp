#ifndef INVITECOMMAND_HPP
#define INVITECOMMAND_HPP

#include "Command.hpp"

class InviteCommand : public Command {
public:
    InviteCommand();
	InviteCommand(const InviteCommand& src);
	InviteCommand& operator=(const InviteCommand& src);
    virtual ~InviteCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;

private:
    bool isValidChannelName(const std::string& name);
};

#endif
