#ifndef COMMANDMANAGER_HPP
#define COMMANDMANAGER_HPP

#include <map>
#include <string>
#include "Command.hpp"

class Server;
class User;
class Message;

class CommandManager {
private:
    std::map<std::string, Command*> commands;

public:
    CommandManager();
    ~CommandManager();
	CommandManager(const CommandManager& src);
	CommandManager& operator=(const CommandManager& src);

    // Registra um comando
    void registerCommand(Command* command);

    // Executa um comando se ele existir
    bool executeCommand(const std::string& command_name, Server* server, User* user, const Message& msg);

    // Verifica se um comando existe
    bool hasCommand(const std::string& command_name) const;

private:
    // Inicializa todos os comandos
    void initializeCommands();

    // Limpa todos os comandos
    void cleanup();
};

#endif
