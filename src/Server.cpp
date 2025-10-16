#include "Server.hpp"
#include "Logger.hpp"
#include "Message.hpp"
#include "User.hpp"
#include "utils.hpp"
#include <cstdio>
#include <cstdlib>
#include <locale>
#include <netinet/in.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <csignal>
#include <cstdio>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <sys/types.h>
#include <cstddef>
#include <string>
#include <cstdlib>
#include <ctime>
#include <string>
#include <dirent.h>
#include <sys/stat.h>

#include <sys/epoll.h>
#include <fcntl.h>
#include <utility>
#include <vector>

Server::Server(std::string port, std::string password): password(password), port_str(port), hostname("localhost") {
	this->port = std::atoi(port.c_str());
	char hostname_buffer[256];
    if (gethostname(hostname_buffer, sizeof(hostname_buffer)) == 0){
        this->hostname = std::string(hostname_buffer);
	}
	this->command_manager = new CommandManager();
};

Server::Server(Server &src){
	*this = src;
};

Server& Server::operator=(Server &src){
	if (this != &src){
		this->password = src.password;
		this->port = src.port;
		this->port_str = src.port_str;
		this->hostname = src.hostname;
		this->poll_fds = src.poll_fds;
		this->server_pollfd = src.server_pollfd;
		this->fd_users = src.fd_users;
		this->nick_users = src.nick_users;
		this->channels = src.channels;
		this->command_manager = src.command_manager;
		this->sock = src.sock;
	}
	return *this;
};

Server::~Server(){
	for (std::size_t i = 0; i < this->poll_fds.size(); ++i) {
		close(this->poll_fds[i].fd);
	}
	for (std::map<std::string, Channel*>::iterator it = channels.begin(); it != channels.end(); ++it) {
		delete it->second;
	}
	channels.clear();
	delete command_manager;
};

int setNonBlocking(int fd){
	int flags = fcntl(fd, F_GETFL, 0);
	if (flags == -1)
		return -1;
	if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1)
		return -1;
	return 0;
}

int Server::init(){
	this->sock = socket(AF_INET, SOCK_STREAM, 0);
	if (this->sock == -1){
		Logger::error("socket() failed");
		return 1;
	}

	int n = 1;
	if (setsockopt(this->sock, SOL_SOCKET, SO_REUSEADDR, &n, sizeof(n)) == -1){
		close(this->sock);
		Logger::error("setsockopt() failed");
		return 1;
	}
	fcntl(this->sock, F_SETFL, O_NONBLOCK);

	struct sockaddr_in addr;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(this->port);
	addr.sin_addr.s_addr = INADDR_ANY;

	if (bind(this->sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
		close(this->sock);
		Logger::error("bind() failed: ");
		return 1;
	}

	if (listen(this->sock, SOMAXCONN) == -1) {
		close(this->sock);
		Logger::error("listen() failed: ");
		return 1;
	}

	pollfd poll_fd;
	poll_fd.fd = this->sock;
	poll_fd.events = POLLIN;
	this->poll_fds.push_back(poll_fd);
	Logger::info("Server listening at :" + numToString(this->port));
	return 0;
}

t_connection_info Server::accept_connection(){
	srand(time(0));
    t_connection_info connection_info;
	struct sockaddr_in client_addr;
	socklen_t client_addr_len = sizeof(client_addr);
	int client_socket = accept(this->sock, (struct sockaddr*)&client_addr, &client_addr_len);
	if (client_socket == -1){
		Logger::error("accept() Failed");
        connection_info.fd = -1;
        connection_info.ip_addr = "";
		return connection_info;
	}
	fcntl(client_socket, F_SETFL, O_NONBLOCK);
	pollfd client_pollfd;
	client_pollfd.fd = client_socket;
	client_pollfd.events = POLLIN;
	this->poll_fds.push_back(client_pollfd);
	Logger::info("new connection accepted");
	connection_info.fd = client_pollfd.fd;
	connection_info.ip_addr = inet_ntoa(client_addr.sin_addr);
	return connection_info;
}

bool isValidMessage(const std::string &msg)
{
	// Log error for each false case
    if (msg.empty()) {
        Logger::error("Empty message");
        return false;
    }
    if (msg.size() > 512) { // IRC messages can be up to 512 bytes including CRLF
        Logger::error("Message too long");
        return false;
    }

    // Check for null characters, but allow CRLF at the end (standard IRC message termination)
    std::string trimmed = msg;
    while (!trimmed.empty() && (trimmed[trimmed.size()-1] == '\r' || trimmed[trimmed.size()-1] == '\n')) {
        trimmed.erase(trimmed.size()-1);
    }
    
    for (size_t i = 0; i < trimmed.size(); ++i)
    {
        if (trimmed[i] == '\0') {
            Logger::error("Invalid character in message (null byte)");
            return false;
        }
        if (trimmed[i] == '\r' || trimmed[i] == '\n') {
            Logger::error("Invalid character in message (CRLF in middle of message)");
            return false;
        }
    }
    return true;
}

bool isValidNickname(const std::string &nick)
{
    if (nick.empty() || nick.size() > 9)
        return false;

    char c = nick[0];
    if (!std::isalpha(c) &&
        std::string("[]\\`^{}_").find(c) == std::string::npos)
        return false;

    for (size_t i = 1; i < nick.size(); ++i)
    {
        c = nick[i];
        if (!std::isalnum(c) &&
            std::string("[]\\`^{}_-").find(c) == std::string::npos)
            return false;
    }
    return true;
}

bool isValidUsername(const std::string &user)
{
    if (user.empty() || user.size() > 10)
        return false;

    for (size_t i = 0; i < user.size(); ++i)
    {
        unsigned char c = user[i];
        if (c == ' ' || c == '@' || c < 33 || c > 126)
            return false;
    }
    return true;
}

bool isValidPassword(const std::string &pass)
{
    if (pass.empty())
        return false;

    for (size_t i = 0; i < pass.size(); ++i)
    {
        if (pass[i] == '\r' || pass[i] == '\n')
            return false;
    }
    return true;
}



void Server::authenticate_user(char *buffer, User *user){
	const std::string str_msg = std::string(buffer);
	Message msg(str_msg);
	
	// Validate the message command after parsing (Message class trims CRLF)
	if (msg.command.empty()) {
		this->send_message(user->fd, "421 " + user->nickname + " :Invalid message - no command");
		return;
	}
	
	if (msg.command == "PASS"){
		if (msg.params.empty() || msg.params[0] != this->password){
			std::string response = "Invalid password";
			this->send_message(user->fd, response);
			return;
		}
		user->is_authenticated = true;
	}
	else if (msg.command == "NICK"){
		if (msg.params.empty() || !isValidNickname(msg.params[0])) {
			std::string response = "Nickname with invalid characters";
			this->send_message(user->fd, response);
			return;
		}
		std::map<int, User*>::iterator it;
		for (it = this->fd_users.begin(); it != this->fd_users.end(); ++it) {
			if(it->second->nickname == msg.params[0]){
				std::string response = "Nickname " + msg.params[0] + " is already in use";
				this->send_message(user->fd, response);
				return;
			}
		}
		user->nickname = msg.params[0];
	}
	else if (msg.command == "USER"){
		if (msg.params.empty() || !isValidUsername(msg.params[0])) {
			std::string response = "Username with invalid characters";
			this->send_message(user->fd, response);
			return;
		}
		user->username = msg.params[0];
	}
	if (user->is_authenticated && !user->nickname.empty() && !user->username.empty()){
		std::string response = "User registered.";
		this->send_message(user->fd, response);
		this->nick_users[user->nickname] = user;
		user->prefix = user->nickname + "!" + user->username + "@" + user->ip_addr;
		user->is_registered = true;
		return;
	}
}

User* Server::get_user_by_fd(int fd){
	try {
		User *usr = this->fd_users.at(fd);
		return usr;
	} catch (std::out_of_range &e) {
		return NULL;
	}
}

User* Server::get_user_by_nickname(std::string &nickname){
	try {
		User *usr = this->nick_users.at(nickname);
		return usr;
	} catch (std::out_of_range &e) {
		return NULL;
	}
}

void Server::send_message(int target_fd, std::string message){
	message = this->hostname + " " + message + "\r\n";
	send(target_fd, message.c_str(), message.size(), 0);
}


void Server::proccess_message(char *buffer, User *user){
	const std::string str_msg = std::string(buffer);
	Message msg(str_msg);
	if (!isValidMessage(str_msg)) {
		this->send_message(user->fd, "421 " + user->nickname + " " + msg.command + " :Invalid message");
		return;
	}
	if (!command_manager->executeCommand(msg.command, this, user, msg)) {
		this->send_message(user->fd, "421 " + user->nickname + " " + msg.command + " :Unknown command");
	}
}

void Server::disconnect_client(pollfd current_pollfd){
	Logger::warning("client disconnected: fd " + numToString(current_pollfd.fd));
	if (this->fd_users.find(current_pollfd.fd) != this->fd_users.end()){
		User *current_user = get_user_by_fd(current_pollfd.fd);
		if (current_user){
			std::string current_nickname = current_user->nickname;
			delete current_user;
			current_user = NULL;
			this->fd_users.erase(current_pollfd.fd);
			this->nick_users.erase(current_nickname);
		}
	}
	close(current_pollfd.fd);
}
void Server::run(){
	char buffer[BUFFER_SIZE];

	while (true){
		int poll_count = poll(&this->poll_fds[0], this->poll_fds.size(), -1);
		if (poll_count < 0) {
			Logger::error("poll() failed");
			break;
		}
		for (std::size_t i = 0; i < this->poll_fds.size(); i++){
			pollfd current_pollfd = this->poll_fds[i];
			if (current_pollfd.revents & POLLIN) {
				if (current_pollfd.fd == this->sock){
					t_connection_info connection_info = this->accept_connection();
					if (connection_info.fd < 0){
						Logger::warning("continued on accept_connection");
						continue;
					}
					User *new_user = new User;
					new_user->fd = connection_info.fd;
					new_user->ip_addr = connection_info.ip_addr;
                    std::cout << "New connection from " << new_user->ip_addr << " on socket " << new_user->fd << std::endl;
					this->fd_users.insert(std::make_pair(connection_info.fd, new_user));
				} 
				if (current_pollfd.revents & POLLHUP) {
					Logger::warning("client disconnected (POLLHUP): fd " + numToString(current_pollfd.fd));
					// this->disconnect_client(current_pollfd);
					// this->poll_fds.erase(this->poll_fds.begin() + i);
					// --i;
				}
				else {
					std::memset(buffer, 0, BUFFER_SIZE);
					int bytes_recv = recv(current_pollfd.fd, buffer, BUFFER_SIZE - 1, 0);
					if (bytes_recv < 0){
						Logger::warning("continued on recv");
						continue; // TODO: checar se na ficha tem algo que caia aqui e de problema.
					} else if (bytes_recv == 0){
						this->disconnect_client(current_pollfd);
						this->poll_fds.erase(this->poll_fds.begin() + i);
						--i;
					} else {
						buffer[bytes_recv] = '\0';
						User *current_user = this->fd_users.at(current_pollfd.fd);
						if (current_user->is_registered){
							this->proccess_message(buffer, current_user);
						} else {
							authenticate_user(buffer, current_user);
						}
					}
				}
			}
		}
	}
}

Channel* Server::create_channel(const std::string& channel_name) {
	if (channels.find(channel_name) != channels.end()) {
		return channels[channel_name];
	}

	Channel* new_channel = new Channel(channel_name);
	channels[channel_name] = new_channel;
	return new_channel;
}

Channel* Server::create_channel(const std::string& channel_name, const std::string& password) {
	if (channels.find(channel_name) != channels.end()) {
		return channels[channel_name];
	}

	Channel* new_channel = new Channel(channel_name, password);
	channels[channel_name] = new_channel;
	return new_channel;
}
Channel* Server::get_channel(const std::string& channel_name) {
	std::map<std::string, Channel*>::iterator it = channels.find(channel_name);
	if (it != channels.end()) {
		return it->second;
	}
	return NULL;
}

bool Server::join_channel(User* user, const std::string& channel_name) {
	if (!user) {
		return false;
	}

	if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&')) {
		return false;
	}

	Channel* channel = get_channel(channel_name);
	if (!channel) {
		channel = create_channel(channel_name);
		channel->addOperator(user);
	}

	if (channel->addUser(user)) {
		std::string join_msg = ":" + user->prefix + " JOIN " + channel_name;
		const std::vector<User*>& users = channel->getUsers();
		for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
			send_message((*it)->fd, join_msg);
		}

		std::string users_list = channel->getUsersListString();
		std::string names_msg = "353 " + user->nickname + " = " + channel_name + " :" + users_list;
		send_message(user->fd, names_msg);

		std::string end_names = "366 " + user->nickname + " " + channel_name + " :End of /NAMES list";
		send_message(user->fd, end_names);

		return true;
	}

	return false;
}

bool Server::join_channel(User* user, const std::string& channel_name, const std::string& password) {
	if (!user) {
		return false;
	}

	if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&')) {
		return false;
	}

	Channel* channel = get_channel(channel_name);
	if (!channel) {
		if (!password.empty()) {
			channel = create_channel(channel_name, password);
		} else {
			channel = create_channel(channel_name);
		}
		channel->addOperator(user);
	}

	if (channel->addUser(user, password)) {
		std::string join_msg = ":" + user->prefix + " JOIN " + channel_name;
		const std::vector<User*>& users = channel->getUsers();
		for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
			send_message((*it)->fd, join_msg);
		}

		std::string users_list = channel->getUsersListString();
		std::string names_msg = "353 " + user->nickname + " = " + channel_name + " :" + users_list;
		send_message(user->fd, names_msg);

		std::string end_names = "366 " + user->nickname + " " + channel_name + " :End of /NAMES list";
		send_message(user->fd, end_names);

		return true;
	}

	return false;
}

bool Server::part_channel(User* user, const std::string& channel_name) {
	if (!user) {
		return false;
	}

	Channel* channel = get_channel(channel_name);
	if (!channel || !channel->hasUser(user)) {
		return false;
	}

	std::string part_msg = ":" + user->prefix + " PART " + channel_name;
	const std::vector<User*>& users = channel->getUsers();
	for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
		send_message((*it)->fd, part_msg);
	}

	channel->removeUser(user);

	if (channel->isEmpty()) {
		channels.erase(channel_name);
		delete channel;
	}

	return true;
}

void Server::remove_empty_channel(const std::string& channel_name) {
	Channel* channel = get_channel(channel_name);
	if (channel && channel->isEmpty()) {
		channels.erase(channel_name);
		delete channel;
	}
}
