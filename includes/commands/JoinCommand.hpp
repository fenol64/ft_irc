#ifndef JOINCOMMAND_HPP
#define JOINCOMMAND_HPP

#include "Command.hpp"

class JoinCommand : public Command {
public:
    JoinCommand();
	JoinCommand(const JoinCommand& src);
	JoinCommand& operator=(const JoinCommand& src);
    virtual ~JoinCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;

private:
    bool isValidChannelName(const std::string& name);
};

#endif
