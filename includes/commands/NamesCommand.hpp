#ifndef NAMESCOMMAND_HPP
#define NAMESCOMMAND_HPP

#include "Command.hpp"

class NamesCommand : public Command {
public:
    NamesCommand();
	NamesCommand(const NamesCommand& src);
	NamesCommand& operator=(const NamesCommand& src);
    virtual ~NamesCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;
};

#endif
