# Comando TOPIC - IRC Server

## Funcionalidade Implementada

O comando TOPIC foi implementado seguindo o padrão RFC 1459 do protocolo IRC e permite:

### 1. Visualizar Tópico do Canal
```
TOPIC #canal
```
- Mostra o tópico atual do canal
- Retorna 331 (No topic is set) se não há tópico
- Retorna 332 (Topic) com o tópico atual

### 2. Definir Tópico do Canal
```
TOPIC #canal :Novo tópico aqui
TOPIC #canal Tópico sem dois pontos
```
- Define um novo tópico para o canal
- Notifica todos os usuários do canal sobre a mudança

## Verificações de Segurança

### 1. Autenticação
- Usuário deve estar registrado no servidor
- Retorna 451 ERR_NOTREGISTERED caso contrário

### 2. Parâmetros
- Comando deve ter pelo menos o nome do canal
- Retorna 461 ERR_NEEDMOREPARAMS caso contrário

### 3. Canal Válido
- Nome do canal deve começar com # e ser válido
- Retorna 403 ERR_NOSUCHCHANNEL para canais inválidos

### 4. Membership no Canal
- Usuário deve estar no canal para ver/alterar tópico
- Retorna 442 ERR_NOTONCHANNEL caso contrário

### 5. Permissões de Operador
- Se canal tem modo +t, apenas operadores podem alterar tópico
- Retorna 482 ERR_CHANOPRIVSNEEDED caso contrário

## Códigos de Resposta RFC 1459

### Sucesso
- **331 RPL_NOTOPIC**: ":localhost 331 <nick> <channel> :No topic is set"
- **332 RPL_TOPIC**: ":localhost 332 <nick> <channel> :<topic>"

### Notificação de Mudança
- **TOPIC**: ":<nick>!<user>@<host> TOPIC <channel> :<new_topic>"

### Erros
- **403 ERR_NOSUCHCHANNEL**: ":localhost 403 <nick> <channel> :No such channel"
- **442 ERR_NOTONCHANNEL**: ":localhost 442 <nick> <channel> :You're not on that channel"
- **451 ERR_NOTREGISTERED**: ":localhost 451 <nick> :You have not registered"
- **461 ERR_NEEDMOREPARAMS**: ":localhost 461 <nick> TOPIC :Not enough parameters"
- **482 ERR_CHANOPRIVSNEEDED**: ":localhost 482 <nick> <channel> :You're not channel operator"

## Arquitetura

### Classe TopicCommand
- **Localização**: `includes/commands/TopicCommand.hpp` e `src/commands/TopicCommand.cpp`
- **Herança**: Herda de `Command`
- **Padrão**: Command Pattern registrado no `CommandManager`

### Métodos Principais
- `execute()`: Ponto de entrada principal do comando
- `showTopic()`: Exibe tópico atual do canal
- `setTopic()`: Define novo tópico e notifica usuários
- `isValidChannelName()`: Valida nome do canal

### Integração com Channel
- Utiliza `Channel::getTopic()` para obter tópico atual
- Utiliza `Channel::setTopic()` para definir novo tópico
- Verifica `Channel::isTopicRestricted()` para modo +t
- Verifica `Channel::isOperator()` para permissões

## Casos de Uso

### Exemplo 1: Ver Tópico
```
Cliente: TOPIC #general
Servidor: :localhost 332 nick #general :Bem-vindos ao canal geral!
```

### Exemplo 2: Canal Sem Tópico
```
Cliente: TOPIC #random
Servidor: :localhost 331 nick #random :No topic is set
```

### Exemplo 3: Definir Tópico
```
Cliente: TOPIC #general :Novo tópico do dia!
Servidor (para todos no canal): :nick!user@host TOPIC #general :Novo tópico do dia!
```

### Exemplo 4: Erro - Não está no canal
```
Cliente: TOPIC #private
Servidor: :localhost 442 nick #private :You're not on that channel
```

### Exemplo 5: Erro - Sem permissão (canal +t)
```
Cliente: TOPIC #moderated :Tentando mudar
Servidor: :localhost 482 nick #moderated :You're not channel operator
```

## Conformidade RFC 1459

O comando TOPIC implementado está em conformidade com:
- RFC 1459 Section 4.2.4 - Topic message
- Códigos de resposta numéricos padrão
- Formato de mensagens IRC
- Verificações de segurança e permissões

## Testing

O comando foi testado com:
- ✅ Compilação bem-sucedida
- ✅ Integração com CommandManager
- ✅ Validação de sintaxe
- ✅ Verificação de permissões
- ✅ Notificação broadcast para usuários do canal
