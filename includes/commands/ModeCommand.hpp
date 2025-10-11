#ifndef MODECOMMAND_HPP
#define MODECOMMAND_HPP

#include "Command.hpp"
#include <string>

class Channel;

class ModeCommand : public Command {
public:
    ModeCommand();
	ModeCommand(const ModeCommand& src);
	ModeCommand& operator=(const ModeCommand& src);
    virtual ~ModeCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;

private:
    bool isChannelTarget(const std::string& target);
    void showChannelModes(Server* server, User* user, Channel* channel, const std::string& target);
    void processChannelModes(Server* server, User* user, Channel* channel, const Message& msg);
    std::string numToString(int num);
};

#endif
