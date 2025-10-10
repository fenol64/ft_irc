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
// TODO:
// # Geral
// - resolver os FIX/TODO que anotei pela codebase
// - colocar todas as classes em forma ortodoxa canonica
// - subject menciona que temos que lidar com mensgens tipo "com^Dman^Dd".  "In order to process a command, you have to first aggregate the received packets in order to rebuild it." não entendi qual o problema do servider de receber uma mensagem assim, mas blz
// # Channels
// - classes de channels
// - comandos de channels
// - broadcast de mensagens em channels
// # Operators
// - classes de operators
// - comandos de operators

Server::Server(std::string port, std::string password): password(password), port_str(port){
	this->port = std::atoi(port.c_str());
};

Server::~Server(){
	for (std::size_t i = 0; i < this->poll_fds.size(); ++i) {
		close(this->poll_fds[i].fd);
	}

	// Clean up channels
	for (std::map<std::string, Channel*>::iterator it = channels.begin(); it != channels.end(); ++it) {
		delete it->second;
	}
	channels.clear();
};

int setNonBlocking(int fd){
	int flags = fcntl(fd, F_GETFL, 0);
	if (flags == -1)
		return -1;
	if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1)
		return -1;
	return 0;
}

void Server::init(){
	this->sock = socket(AF_INET, SOCK_STREAM, 0);
	if (this->sock == -1){
		Logger::panic("socket() failed", 1);
	}

	int n = 1;
	if (setsockopt(this->sock, SOL_SOCKET, SO_REUSEADDR, &n, sizeof(n)) == -1){
		close(this->sock);
		Logger::panic("setsockopt() failed", 1);
	}
	fcntl(this->sock, F_SETFL, O_NONBLOCK);

	struct sockaddr_in addr;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(this->port);
	addr.sin_addr.s_addr = INADDR_ANY;

	if (bind(this->sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
		close(this->sock);
		Logger::panic("bind() failed: ", 1);
	}

	if (listen(this->sock, SOMAXCONN) == -1) {
		close(this->sock);
		Logger::panic("listen() failed: ", 1);
	}

	pollfd poll_fd;
	poll_fd.fd = this->sock;
	poll_fd.events = POLLIN;
	this->poll_fds.push_back(poll_fd);
	Logger::info("Server listening at :" + numToString(this->port));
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

void Server::authenticate_user(char *buffer, User *user){
	// TODO: refact to use Message class
	std::vector<std::string> splited_buffer = split_by_whitespace(buffer);
	if (splited_buffer[0] == "PASS"){
		if (splited_buffer[1] != this->password){
			std::string msg = "Invalid password";
			this->send_message(user->fd, msg);
			return;
		}
		user->is_authenticated = true;
		return;
	}
	if (splited_buffer[0] == "NICK"){
		//TODO: validate nickname characters
		std::map<int, User*>::iterator it;
		for (it = this->fd_users.begin(); it != this->fd_users.end(); ++it) {
			if(it->second->nickname == splited_buffer[1]){
				std::string msg = "Nickname " + splited_buffer[1] + " is already in use";
				this->send_message(user->fd, msg);
				return;
			}
		}
		user->nickname = splited_buffer[1];
		return;
	}
	if (splited_buffer[0] == "USER"){
		// TODO: validate user characters and existence
		std::string msg = "User registered.";
		this->send_message(user->fd, msg);
		this->nick_users[user->nickname] = user;
		user->prefix = user->nickname + "!" + user->username + "@" + user->ip_addr;
		user->is_registered = true;
		return;
	}
	this->send_message(user->fd, "You have not registered");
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
	// TODO: substituir pelo addr do server
	message = "<SERVER_HOST> " + message + "\r\n";
	send(target_fd, message.c_str(), message.size(), 0);
}

void Server::proccess_message(char *buffer, User *user){
	const std::string str_msg = std::string(buffer);
	Message msg(str_msg);

	if (msg.command == "JOIN"){
		if (msg.params.size() < 1) {
			// Erro: parâmetro obrigatório faltando
			std::string error_msg = "461 " + user->nickname + " JOIN :Not enough parameters";
			this->send_message(user->fd, error_msg);
			return;
		}

		std::string channel_name = msg.params[0];
		std::string password = "";

		// Se uma senha foi fornecida
		if (msg.params.size() >= 2) {
			password = msg.params[1];
		}

		// Validar nome do canal (deve começar com # ou &)
		if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&')) {
			std::string error_msg = "403 " + user->nickname + " " + channel_name + " :No such channel";
			this->send_message(user->fd, error_msg);
			return;
		}

		bool join_success = false;
		if (password.empty()) {
			join_success = this->join_channel(user, channel_name);
		} else {
			join_success = this->join_channel(user, channel_name, password);
		}

		if (join_success) {
			Logger::info("User " + user->nickname + " joined channel " + channel_name);
		} else {
			// Verificar se é erro de senha ou canal não existe
			Channel* channel = this->get_channel(channel_name);
			if (channel && channel->hasPassword()) {
				std::string error_msg = "475 " + user->nickname + " " + channel_name + " :Cannot join channel (+k)";
				this->send_message(user->fd, error_msg);
			} else {
				std::string error_msg = "403 " + user->nickname + " " + channel_name + " :No such channel";
				this->send_message(user->fd, error_msg);
			}
		}
		return;
	}
	else if (msg.command == "PART"){
		if (msg.params.size() < 1) {
			// Erro: parâmetro obrigatório faltando
			std::string error_msg = "461 " + user->nickname + " PART :Not enough parameters";
			this->send_message(user->fd, error_msg);
			return;
		}

		std::string channel_name = msg.params[0];

		if (this->part_channel(user, channel_name)) {
			Logger::info("User " + user->nickname + " left channel " + channel_name);
		} else {
			// Erro ao fazer part
			std::string error_msg = "442 " + user->nickname + " " + channel_name + " :You're not on that channel";
			this->send_message(user->fd, error_msg);
		}
		return;
	}
	else if (msg.command == "PRIVMSG"){
		if (msg.params.size() < 2) {
			std::string error_msg = "461 " + user->nickname + " PRIVMSG :Not enough parameters";
			this->send_message(user->fd, error_msg);
			return;
		}

		std::string target = msg.params[0];
		std::string message = msg.params[1];

		// Verificar se é mensagem para canal
		if (target[0] == '#' || target[0] == '&') {
			Channel *channel = this->get_channel(target);
			if (!channel) {
				std::string error_msg = "403 " + user->nickname + " " + target + " :No such channel";
				this->send_message(user->fd, error_msg);
				return;
			}

			if (!channel->hasUser(user)) {
				std::string error_msg = "404 " + user->nickname + " " + target + " :Cannot send to channel";
				this->send_message(user->fd, error_msg);
				return;
			}

			// Enviar mensagem para todos no canal
			std::string channel_msg = ":" + user->prefix + " PRIVMSG " + target + " :" + message;
			const std::vector<User*>& users = channel->getUsers();
			for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
				if (*it != user) { // Não enviar para o próprio usuário
					this->send_message((*it)->fd, channel_msg);
				}
			}
		} else {
			// Mensagem para usuário específico
			User *target_usr = this->get_user_by_nickname(target);
			if (!target_usr){
				std::string error_msg = "401 " + user->nickname + " " + target + " :No such nick/channel";
				this->send_message(user->fd, error_msg);
				return;
			}
			user->send_message_to_user(target_usr, message);
		}
		return;
	}
	else if (msg.command == "NAMES"){
		if (msg.params.size() < 1) {
			// Se não especificar canal, listar todos (implementação básica)
			std::string error_msg = "461 " + user->nickname + " NAMES :Not enough parameters";
			this->send_message(user->fd, error_msg);
			return;
		}

		std::string channel_name = msg.params[0];
		Channel *channel = this->get_channel(channel_name);

		if (!channel) {
			// Canal não existe, retorna lista vazia
			std::string end_names = "366 " + user->nickname + " " + channel_name + " :End of /NAMES list";
			this->send_message(user->fd, end_names);
			return;
		}

		// Send user list
		std::string users_list = channel->getUsersListString();
		std::string names_msg = "353 " + user->nickname + " = " + channel_name + " :" + users_list;
		this->send_message(user->fd, names_msg);

		// Send end of names
		std::string end_names = "366 " + user->nickname + " " + channel_name + " :End of /NAMES list";
		this->send_message(user->fd, end_names);
		return;
	}
	else if (msg.command == "MODE"){
		if (msg.params.size() < 1) {
			std::string error_msg = "461 " + user->nickname + " MODE :Not enough parameters";
			this->send_message(user->fd, error_msg);
			return;
		}

		std::string target = msg.params[0];

		// Verificar se é um canal
		if (target[0] == '#' || target[0] == '&') {
			Channel* channel = this->get_channel(target);
			if (!channel) {
				std::string error_msg = "403 " + user->nickname + " " + target + " :No such channel";
				this->send_message(user->fd, error_msg);
				return;
			}

			// Check if user is in the channel
			if (!channel->hasUser(user)) {
				std::string error_msg = "442 " + user->nickname + " " + target + " :You're not on that channel";
				this->send_message(user->fd, error_msg);
				return;
			}

			// Se não há mais parâmetros, mostrar modes atuais
			if (msg.params.size() == 1) {
				std::string modes = "+";
				if (channel->isInviteOnly()) modes += "i";
				if (channel->isTopicRestricted()) modes += "t";
				if (channel->hasPassword()) modes += "k";
				if (channel->getUserLimit() > 0) modes += "l";

				std::string mode_params = "";
				if (channel->hasPassword()) mode_params += " *"; // Don't reveal actual password
				if (channel->getUserLimit() > 0) mode_params += " " + numToString(channel->getUserLimit());

				std::string mode_msg = "324 " + user->nickname + " " + target + " " + modes + mode_params;
				this->send_message(user->fd, mode_msg);
				return;
			}

			// Check if user is operator for mode changes
			if (!channel->isOperator(user)) {
				std::string error_msg = "482 " + user->nickname + " " + target + " :You're not channel operator";
				this->send_message(user->fd, error_msg);
				return;
			}

			// Processar mudanças de modo
			std::string mode_change = msg.params[1];
			bool adding = true;
			size_t param_index = 2;
			std::string confirmed_modes = "";
			std::string confirmed_params = "";

			for (size_t i = 0; i < mode_change.length(); ++i) {
				char mode_char = mode_change[i];

				if (mode_char == '+') {
					adding = true;
					confirmed_modes += "+";
				} else if (mode_char == '-') {
					adding = false;
					confirmed_modes += "-";
				} else if (mode_char == 'i') {
					// Invite-only mode
					channel->setInviteOnly(adding);
					confirmed_modes += "i";
				} else if (mode_char == 't') {
					// Topic restriction mode
					channel->setTopicRestricted(adding);
					confirmed_modes += "t";
				} else if (mode_char == 'k') {
					// Channel key (password) mode
					if (adding) {
						if (param_index < msg.params.size()) {
							channel->setPassword(msg.params[param_index]);
							confirmed_modes += "k";
							confirmed_params += " " + msg.params[param_index];
							param_index++;
						} else {
							// Not enough parameters
							std::string error_msg = "461 " + user->nickname + " MODE :Not enough parameters";
							this->send_message(user->fd, error_msg);
						}
					} else {
						channel->removePassword();
						confirmed_modes += "k";
					}
				} else if (mode_char == 'o') {
					// Operator privilege mode
					if (param_index < msg.params.size()) {
						std::string target_nick = msg.params[param_index];
						User* target_user = channel->getUserByNick(target_nick);
						
						if (target_user) {
							if (adding) {
								if (channel->addOperator(target_user)) {
									confirmed_modes += "o";
									confirmed_params += " " + target_nick;
								}
							} else {
								if (channel->removeOperator(target_user)) {
									confirmed_modes += "o";
									confirmed_params += " " + target_nick;
								}
							}
						} else {
							std::string error_msg = "401 " + user->nickname + " " + target_nick + " :No such nick/channel";
							this->send_message(user->fd, error_msg);
						}
						param_index++;
					} else {
						// Not enough parameters
						std::string error_msg = "461 " + user->nickname + " MODE :Not enough parameters";
						this->send_message(user->fd, error_msg);
					}
				} else if (mode_char == 'l') {
					// User limit mode
					if (adding) {
						if (param_index < msg.params.size()) {
							std::string limit_str = msg.params[param_index];
							// Check if limit is a valid number
							bool is_valid_number = true;
							for (size_t j = 0; j < limit_str.length(); ++j) {
								if (!std::isdigit(limit_str[j])) {
									is_valid_number = false;
									break;
								}
							}
							
							if (is_valid_number && !limit_str.empty()) {
								size_t limit = std::atoi(limit_str.c_str());
								if (limit > 0) {
									channel->setUserLimit(limit);
									confirmed_modes += "l";
									confirmed_params += " " + limit_str;
								}
							}
							param_index++;
						} else {
							// Not enough parameters
							std::string error_msg = "461 " + user->nickname + " MODE :Not enough parameters";
							this->send_message(user->fd, error_msg);
						}
					} else {
						channel->removeUserLimit();
						confirmed_modes += "l";
					}
				} else {
					// Unknown mode
					std::string error_msg = "472 " + user->nickname + " " + mode_char + " :is unknown mode char to me";
					this->send_message(user->fd, error_msg);
				}
			}

			// Confirmar mudança de modo para todos no canal (só se houve mudanças)
			if (!confirmed_modes.empty() && confirmed_modes != "+" && confirmed_modes != "-") {
				std::string mode_msg = ":" + user->nickname + "!" + user->username + "@" + user->ip_addr + " MODE " + target + " " + confirmed_modes + confirmed_params;

				const std::vector<User*>& users = channel->getUsers();
				for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
					this->send_message((*it)->fd, mode_msg);
				}
			}
		} else {
			// User mode (not implemented for this project)
			std::string error_msg = "502 " + user->nickname + " :Cannot change mode for other users";
			this->send_message(user->fd, error_msg);
		}
		return;
	}
	this->send_message(user->fd, "421 " + user->nickname + " " + msg.command + " :Unknown command");
}

void Server::run(){
	char buffer[BUFFER_SIZE];

	while (true){
		int poll_count = poll(&this->poll_fds[0], this->poll_fds.size(), -1); // FIX: adicionar timeout?
		if (poll_count < 0) {
			Logger::error("poll() failed");
			break;
		}
		for (std::size_t i = 0; i < this->poll_fds.size(); i++){
			pollfd current_pollfd = this->poll_fds[i];
			if (current_pollfd.revents & POLLIN) { // TODO: tem um tal de POLLHUP tambem que temos que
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
				} else {
					std::memset(buffer, 0, BUFFER_SIZE);
					int bytes_recv = recv(current_pollfd.fd, buffer, BUFFER_SIZE - 1, 0);
					if (bytes_recv < 0){
						Logger::warning("continued on recv");
						continue;
						// FIX: acho que isso ta errado, mas pelo que entendi do subject a gnt n
						// pode usar o errno, n ta nem na lista de coisas permitidas (na webserv tava só
						// que tinha uma regra de quando não pode usar). Mas se puder o ideal aqui é checar
						// por EAGAIN ou EWOULDBLOCK
					} else if (bytes_recv == 0){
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

// Channel management methods
Channel* Server::create_channel(const std::string& channel_name) {
	// Check if channel already exists
	if (channels.find(channel_name) != channels.end()) {
		return channels[channel_name];
	}

	// Create new channel
	Channel* new_channel = new Channel(channel_name);
	channels[channel_name] = new_channel;
	return new_channel;
}

Channel* Server::create_channel(const std::string& channel_name, const std::string& password) {
	// Check if channel already exists
	if (channels.find(channel_name) != channels.end()) {
		return channels[channel_name];
	}

	// Create new channel with password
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

	// Channel names must start with # or &
	if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&')) {
		return false;
	}

	// Get or create channel
	Channel* channel = get_channel(channel_name); // NOTE: aqui dava pra fazer channel[channel_name], n precisa iterar pelo mapa.
	if (!channel) {
		channel = create_channel(channel_name);
		channel->addOperator(user); // O primeiro a criar o canal vira operador
	}

	// Add user to channel
	if (channel->addUser(user)) {
		// Send JOIN message to all users in channel (including the one joining)
		std::string join_msg = ":" + user->prefix + " JOIN " + channel_name;
		const std::vector<User*>& users = channel->getUsers();
		for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
			send_message((*it)->fd, join_msg);
		}

		// Send user list (names) to the user who joined
		std::string users_list = channel->getUsersListString();
		std::string names_msg = "353 " + user->nickname + " = " + channel_name + " :" + users_list;
		send_message(user->fd, names_msg);

		// Send end of names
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

	// Channel names must start with # or &
	if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&')) {
		return false;
	}

	// Get or create channel
	Channel* channel = get_channel(channel_name);
	if (!channel) {
		// Se uma senha foi fornecida, criar canal com senha
		if (!password.empty()) {
			channel = create_channel(channel_name, password);
		} else {
			channel = create_channel(channel_name);
		}
		channel->addOperator(user); // O primeiro a criar o canal vira operador
	}

	// Add user to channel with password check
	if (channel->addUser(user, password)) {
		// Send JOIN message to all users in channel (including the one joining)
		std::string join_msg = ":" + user->prefix + " JOIN " + channel_name;
		const std::vector<User*>& users = channel->getUsers();
		for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
			send_message((*it)->fd, join_msg);
		}

		// Send user list (names) to the user who joined
		std::string users_list = channel->getUsersListString();
		std::string names_msg = "353 " + user->nickname + " = " + channel_name + " :" + users_list;
		send_message(user->fd, names_msg);

		// Send end of names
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

	// Send PART message to all users in channel
	std::string part_msg = ":" + user->prefix + " PART " + channel_name;
	const std::vector<User*>& users = channel->getUsers();
	for (std::vector<User*>::const_iterator it = users.begin(); it != users.end(); ++it) {
		send_message((*it)->fd, part_msg);
	}

	// Remove user from channel
	channel->removeUser(user);

	// If channel is empty, delete it
	if (channel->isEmpty()) {
		channels.erase(channel_name);
		delete channel;
	}

	return true;
}
