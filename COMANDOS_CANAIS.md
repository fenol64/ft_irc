# Comandos de Canal Implementados

## Comandos Disponíveis

### 1. JOIN - Entrar em um canal
**Sintaxe:** `JOIN #canal`

**Descrição:** Permite que um usuário entre em um canal. Se o canal não existir, será criado automaticamente.

**Exemplos:**
```
JOIN #general
JOIN &local
```

**Respostas do servidor:**
- Sucesso: Mensagem JOIN é enviada para todos os usuários do canal
- Lista de usuários do canal (comando NAMES automático)
- Erro 403: Canal inválido (nome não começa com # ou &)
- Erro 461: Parâmetros insuficientes

### 2. PART - Sair de um canal
**Sintaxe:** `PART #canal`

**Descrição:** Permite que um usuário saia de um canal. Se o canal ficar vazio, é automaticamente removido.

**Exemplos:**
```
PART #general
PART &local
```

**Respostas do servidor:**
- Sucesso: Mensagem PART é enviada para todos os usuários do canal
- Erro 442: Usuário não está no canal
- Erro 461: Parâmetros insuficientes

### 3. PRIVMSG - Enviar mensagens
**Sintaxe:** `PRIVMSG #canal :mensagem` ou `PRIVMSG usuario :mensagem`

**Descrição:** Envia mensagens para canais ou usuários específicos.

**Exemplos:**
```
PRIVMSG #general :Olá pessoal!
PRIVMSG joao :Oi João, como vai?
```

**Respostas do servidor:**
- Sucesso: Mensagem é retransmitida para o destino
- Erro 401: Usuário não encontrado
- Erro 403: Canal não existe
- Erro 404: Não pode enviar para o canal (não é membro)
- Erro 461: Parâmetros insuficientes

### 4. NAMES - Listar usuários de um canal
**Sintaxe:** `NAMES #canal`

**Descrição:** Lista todos os usuários presentes em um canal.

**Exemplos:**
```
NAMES #general
```

**Respostas do servidor:**
- 353: Lista de usuários do canal
- 366: Fim da lista de usuários

## Códigos de Erro IRC

- **401**: No such nick/channel - Usuário ou canal não encontrado
- **403**: No such channel - Canal não existe ou nome inválido
- **404**: Cannot send to channel - Não pode enviar para o canal
- **421**: Unknown command - Comando não reconhecido
- **442**: You're not on that channel - Usuário não está no canal
- **461**: Not enough parameters - Parâmetros insuficientes

## Exemplo de Sessão

```
Cliente -> Servidor: JOIN #general
Servidor -> Cliente: :nick!user@host JOIN #general
Servidor -> Cliente: 353 nick = #general :nick
Servidor -> Cliente: 366 nick #general :End of /NAMES list

Cliente -> Servidor: PRIVMSG #general :Olá pessoal!
Servidor -> Outros no canal: :nick!user@host PRIVMSG #general :Olá pessoal!

Cliente -> Servidor: PART #general
Servidor -> Todos no canal: :nick!user@host PART #general
```

## Funcionalidades Implementadas

✅ Criação automática de canais  
✅ Remoção automática de canais vazios  
✅ Validação de nomes de canais (devem começar com # ou &)  
✅ Broadcast de mensagens JOIN/PART para todos os membros  
✅ Mensagens privadas para canais e usuários  
✅ Lista automática de usuários ao entrar no canal  
✅ Comando NAMES para listar usuários  
✅ Códigos de erro IRC padrão  
✅ Gerenciamento de memória automático  

## Testando os Comandos

Para testar o servidor, você pode usar um cliente IRC como `nc` (netcat) ou `telnet`:

```bash
# Terminal 1 - Iniciar o servidor
./ircserv 8080 password

# Terminal 2 - Cliente 1
nc localhost 8080
PASS password
NICK alice
USER alice alice localhost :Alice User
JOIN #test

# Terminal 3 - Cliente 2  
nc localhost 8080
PASS password
NICK bob
USER bob bob localhost :Bob User
JOIN #test
PRIVMSG #test :Olá Alice!
```
