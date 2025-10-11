#ifndef TOPICCOMMAND_HPP
#define TOPICCOMMAND_HPP

#include "Command.hpp"

class Channel;

class TopicCommand : public Command {
public:
    TopicCommand();
	TopicCommand(const TopicCommand& src);
	TopicCommand& operator=(const TopicCommand& src);
    virtual ~TopicCommand();

    virtual void execute(Server* server, User* user, const Message& msg);
    virtual std::string getName() const;

private:
    bool isValidChannelName(const std::string& name);
    void showTopic(Server* server, User* user, Channel* channel, const std::string& channel_name);
    void setTopic(Server* server, User* user, Channel* channel, const std::string& channel_name, const std::string& new_topic);
};

#endif
