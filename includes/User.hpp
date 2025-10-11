#ifndef USER_CPP
#define USER_CPP
#include <string>
#include <vector>
#include <set>

class User {
private:
protected:
public:
	User();
	User(const User &src);
	User &operator = (const User &src);
	~User();
	std::string nickname;
	std::string username;
	std::string realname;
	std::string prefix;
	bool is_registered;
    std::string ip_addr;
	bool is_authenticated;
	int fd;
	std::set<std::string> channels; // Set of channel names the user is in
	int random_n;
	void send_message_to_user(User *target_usr, std::string message);
	
	// Channel management methods
	bool isInChannel(const std::string& channel_name) const;
	bool joinChannel(const std::string& channel_name);
	bool leaveChannel(const std::string& channel_name);
	const std::set<std::string>& getChannels() const;
};
#endif
