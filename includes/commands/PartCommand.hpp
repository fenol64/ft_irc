#ifndef PARTCOMMAND_HPP
#define PARTCOMMAND_HPP

#include "Command.hpp"

class PartCommand : public Command {
public:
    PartCommand();
    virtual ~PartCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;
};

#endif
