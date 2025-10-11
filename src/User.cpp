#include "User.hpp"
#include "Logger.hpp"
#include "utils.hpp"
#include <sys/socket.h>

User::User(){
	Logger::warning("user default constructor");
	this->is_authenticated = false;
	this->is_registered = false;
};
User::User(const User &src){
	Logger::warning("user copy constructor");
	this->random_n = src.random_n;
	this->username = src.username;
	this->channels = src.channels;
	this->nickname = src.nickname;
	this->realname = src.realname;
	this->prefix = src.prefix;
	this->is_registered = src.is_registered;
	this->ip_addr = src.ip_addr;
	this->is_authenticated = src.is_authenticated;
	this->fd = src.fd;
	this->random_n = src.random_n;
}
User &User::operator=(const User &src){
	Logger::warning("user = operator");
	this->nickname = src.nickname;
	this->username = src.username;
	this->realname = src.realname;
	this->prefix = src.prefix;
	this->is_registered = src.is_registered;
	this->random_n = src.random_n;
	this->ip_addr = src.ip_addr;
	this->is_authenticated = src.is_authenticated;
	this->fd = src.fd;
	this->channels = src.channels;
	this->random_n = src.random_n;
	return *this;
}
User::~User(){
	Logger::warning("user destructor");
};


void User::send_message_to_user(User *target_usr, std::string message){
	std::string final_msg = ":" + this->prefix + " PRIVMSG " + target_usr->nickname + " :" + message + "\r\n";
	send(target_usr->fd, final_msg.c_str(), final_msg.size(), 0);
}

// Channel management methods
bool User::isInChannel(const std::string& channel_name) const {
	return channels.find(channel_name) != channels.end();
}

bool User::joinChannel(const std::string& channel_name) {
	return channels.insert(channel_name).second; // Returns true if inserted (not already present)
}

bool User::leaveChannel(const std::string& channel_name) {
	return channels.erase(channel_name) > 0; // Returns true if channel was found and removed
}

const std::set<std::string>& User::getChannels() const {
	return channels;
}
