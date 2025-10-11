#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <vector>

class Server;
class User;
class Message;

class Command {
public:
    Command();
    virtual ~Command();
	Command(const Command& src);
	Command& operator=(const Command& src);
    // Método virtual puro que cada comando deve implementar
    virtual void execute(Server* server, User* user, const Message& msg) = 0;

    // Método para obter o nome do comando
    virtual std::string getName() const = 0;

protected:
    // Métodos auxiliares que podem ser úteis para todos os comandos
    void sendError(Server* server, User* user, const std::string& code, const std::string& message);
    void sendReply(Server* server, User* user, const std::string& code, const std::string& message);
};

#endif
