#ifndef PARTCOMMAND_HPP
#define PARTCOMMAND_HPP

#include "Command.hpp"

class PartCommand : public Command {
public:
    PartCommand();
	PartCommand(const PartCommand& src);
	PartCommand& operator=(const PartCommand& src);
    virtual ~PartCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;
};

#endif
