// Exemplo de como implementar o comando JOIN no processamento de mensagens

// Este código deve ser adicionado no método proccess_message() do Server.cpp
// para processar comandos JOIN dos usuários

/*
Exemplo de uso na função proccess_message():

void Server::proccess_message(char *buffer, User *user) {
    Message msg(buffer);
    
    if (msg.command == "JOIN") {
        if (msg.params.size() < 1) {
            // Erro: parâmetro obrigatório faltando
            std::string error_msg = "461 " + user->nickname + " JOIN :Not enough parameters\r\n";
            send_message(user->fd, error_msg);
            return;
        }
        
        std::string channel_name = msg.params[0];
        
        if (join_channel(user, channel_name)) {
            Logger::info("User " + user->nickname + " joined channel " + channel_name);
        } else {
            // Erro ao fazer join
            std::string error_msg = "403 " + user->nickname + " " + channel_name + " :No such channel\r\n";
            send_message(user->fd, error_msg);
        }
    }
    else if (msg.command == "PART") {
        if (msg.params.size() < 1) {
            // Erro: parâmetro obrigatório faltando
            std::string error_msg = "461 " + user->nickname + " PART :Not enough parameters\r\n";
            send_message(user->fd, error_msg);
            return;
        }
        
        std::string channel_name = msg.params[0];
        
        if (part_channel(user, channel_name)) {
            Logger::info("User " + user->nickname + " left channel " + channel_name);
        } else {
            // Erro ao fazer part
            std::string error_msg = "403 " + user->nickname + " " + channel_name + " :No such channel\r\n";
            send_message(user->fd, error_msg);
        }
    }
    // ... outros comandos existentes
}

// Exemplo de uso por um cliente IRC:
// Para entrar em um canal: JOIN #general
// Para sair de um canal: PART #general
*/
