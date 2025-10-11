#include "commands/CommandManager.hpp"
#include "commands/JoinCommand.hpp"
#include "commands/PartCommand.hpp"
#include "commands/PrivmsgCommand.hpp"
#include "commands/NamesCommand.hpp"
#include "commands/ModeCommand.hpp"
#include "commands/KickCommand.hpp"
#include "commands/InviteCommand.hpp"
#include "commands/TopicCommand.hpp"
#include "Server.hpp"
#include "User.hpp"
#include "Message.hpp"

CommandManager::CommandManager() {
    initializeCommands();
}

CommandManager::CommandManager(const CommandManager& src) {
	*this = src;
}

CommandManager& CommandManager::operator=(const CommandManager& src) {
	if (this != &src) {
		cleanup(); // VALIDAR
		this->commands = src.commands;
	}
	return *this;
}

CommandManager::~CommandManager() {
    cleanup();
}

void CommandManager::initializeCommands() {
    registerCommand(new JoinCommand());
    registerCommand(new PartCommand());
    registerCommand(new PrivmsgCommand());
    registerCommand(new NamesCommand());
    registerCommand(new ModeCommand());
    registerCommand(new KickCommand());
    registerCommand(new InviteCommand());
    registerCommand(new TopicCommand());
}

void CommandManager::registerCommand(Command* command) {
    if (command) {
        commands[command->getName()] = command;
    }
}

bool CommandManager::executeCommand(const std::string& command_name, Server* server, User* user, const Message& msg) {
    std::map<std::string, Command*>::iterator it = commands.find(command_name);

    if (it != commands.end()) {
        it->second->execute(server, user, msg);
        return true;
    }

    return false;
}

bool CommandManager::hasCommand(const std::string& command_name) const {
    return commands.find(command_name) != commands.end();
}

void CommandManager::cleanup() {
    for (std::map<std::string, Command*>::iterator it = commands.begin(); it != commands.end(); ++it) {
        delete it->second;
    }
    commands.clear();
}
