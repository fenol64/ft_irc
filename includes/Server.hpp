#ifndef SERVER_CPP
#define SERVER_CPP
#include <map>
#include <netinet/in.h>
#include <string>
#include "User.hpp"
#include "Channel.hpp"
#include "commands/CommandManager.hpp"
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>

#define MAX_CLIENTS 100
#define BUFFER_SIZE 512
typedef struct s_connection_info {
    int fd;
    std::string ip_addr;
} t_connection_info;

class Server {
private:
protected:
public:
	Server(std::string port, std::string password);
	Server(Server &src);
	Server &operator = (Server &src);
	~Server();
	std::string password;
	int port;
	std::string port_str;
	std::string hostname;
	std::vector<pollfd> poll_fds;
	struct pollfd server_pollfd;
	std::map<int, User*> fd_users; // NOTE: map para achar usuários pelo socket fd deles
	std::map<std::string, User*> nick_users; // NOTE: map para achar usuários pelo nick deles
	std::map<std::string, Channel*> channels; // NOTE: map para achar canais pelo nome
	CommandManager* command_manager;
	int sock;
	void init();
	t_connection_info accept_connection();
	void authenticate_user(char *buffer, User *user);
	void proccess_message(char *buffer, User *user);
	void run();
	User *get_user_by_nickname(std::string &nickname);
	User *get_user_by_fd(int fd);
	void send_message(int target_fd, std::string message);
	void disconnect_client(pollfd current_pollfd);

	// Channel management
	Channel* create_channel(const std::string& channel_name);
	Channel* create_channel(const std::string& channel_name, const std::string& password);
	Channel* get_channel(const std::string& channel_name);
	bool join_channel(User* user, const std::string& channel_name);
	bool join_channel(User* user, const std::string& channel_name, const std::string& password);
	bool part_channel(User* user, const std::string& channel_name);
	void remove_empty_channel(const std::string& channel_name);

};
#endif
