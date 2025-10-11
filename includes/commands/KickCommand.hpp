#ifndef KICKCOMMAND_HPP
#define KICKCOMMAND_HPP

#include "Command.hpp"

class KickCommand : public Command {
public:
    KickCommand();
	KickCommand(const KickCommand& src);
	KickCommand& operator=(const KickCommand& src);
    virtual ~KickCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;

private:
    bool isValidChannelName(const std::string& name);
};

#endif
