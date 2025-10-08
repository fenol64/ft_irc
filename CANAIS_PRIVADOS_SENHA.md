# Canais Públicos e Privados com Senha - IRC Server

## Funcionalidades Implementadas

### Tipos de Canal

1. **Canais Públicos** - Sem senha, qualquer usuário pode entrar
2. **Canais com Senha** - Requer senha para entrar
3. **Canais Privados** - Modo +p (não aparecem em listas públicas)
4. **Canais Secretos** - Modo +s (completamente ocultos)
5. **Canais por Convite** - Modo +i (somente por convite)

### Comandos Implementados

#### 1. JOIN - Entrar em Canal
```
JOIN #canal                    # Canal público
JOIN #canal senha              # Canal com senha
```

**Códigos de Resposta:**
- **Sucesso:** Mensagem JOIN enviada para todos no canal
- **475:** Cannot join channel (+k) - Senha incorreta
- **403:** No such channel - Canal inválido
- **461:** Not enough parameters

#### 2. MODE - Configurar Canal
```
MODE #canal                    # Ver modos atuais
MODE #canal +k senha           # Definir senha
MODE #canal -k                 # Remover senha
MODE #canal +p                 # Canal privado
MODE #canal -p                 # Remover modo privado
MODE #canal +s                 # Canal secreto
MODE #canal -s                 # Remover modo secreto
MODE #canal +i                 # Somente convite
MODE #canal -i                 # Remover modo convite
MODE #canal +psi senha         # Múltiplos modos
```

**Modos Disponíveis:**
- **+k** - Canal com senha (key)
- **+p** - Canal privado (private)
- **+s** - Canal secreto (secret)
- **+i** - Somente convite (invite-only)

#### 3. PART - Sair do Canal
```
PART #canal
```

#### 4. PRIVMSG - Mensagens
```
PRIVMSG #canal :mensagem       # Mensagem para canal
PRIVMSG usuario :mensagem      # Mensagem privada
```

#### 5. NAMES - Listar Usuários
```
NAMES #canal
```

### Exemplos de Uso

#### Criando um Canal com Senha
```
Cliente -> Servidor: JOIN #secreto minhasenha
Servidor -> Cliente: :nick!user@host JOIN #secreto
Servidor -> Cliente: 353 nick = #secreto :nick
Servidor -> Cliente: 366 nick #secreto :End of /NAMES list
```

#### Configurando Modos de Canal
```
Cliente -> Servidor: MODE #secreto +ps novasenha
Servidor -> Todos no canal: :nick!user@host MODE #secreto +ps novasenha
```

#### Tentativa de Entrada com Senha Errada
```
Cliente -> Servidor: JOIN #secreto senhaerrada
Servidor -> Cliente: 475 nick #secreto :Cannot join channel (+k)
```

### Fluxo de Autenticação

1. **Canal sem senha:** Entrada imediata
2. **Canal com senha:**
   - Verifica se senha foi fornecida
   - Compara com senha do canal
   - Permite ou nega entrada
3. **Canal inexistente:**
   - Se sem senha: cria canal público
   - Se com senha: cria canal protegido

### Segurança e Validação

✅ **Validação de nomes:** Canais devem começar com # ou &
✅ **Verificação de senhas:** Comparação exata de strings
✅ **Proteção de entrada:** Senha obrigatória em canais +k
✅ **Modos persistentes:** Configurações mantidas durante vida do canal
✅ **Limpeza automática:** Canais vazios são removidos

### Códigos de Erro IRC

- **324:** Channel mode (resposta ao MODE sem parâmetros)
- **403:** No such channel
- **461:** Not enough parameters
- **475:** Cannot join channel (+k) - Senha incorreta

### Exemplo de Teste Completo

```bash
# Terminal 1 - Servidor
./ircserv 8080 password

# Terminal 2 - Usuário 1 (Admin)
nc localhost 8080
PASS password
NICK admin
USER admin admin localhost :Admin User
JOIN #test
MODE #test +k secretpass
PRIVMSG #test :Canal agora tem senha!

# Terminal 3 - Usuário 2 (Tentativa sem senha)
nc localhost 8080
PASS password
NICK user1
USER user1 user1 localhost :User One
JOIN #test
# Resultado: 475 user1 #test :Cannot join channel (+k)

# Tentativa com senha correta
JOIN #test secretpass
# Resultado: Entrada bem-sucedida

# Terminal 4 - Usuário 3 (Testando modos)
nc localhost 8080
PASS password
NICK user2
USER user2 user2 localhost :User Two
JOIN #test secretpass
MODE #test +p
MODE #test
# Resultado: 324 user2 #test +pk
```

### Estrutura de Classes

#### Channel Class
```cpp
private:
    std::string password;      // Senha do canal
    bool is_private;          // Modo +p
    bool is_secret;           // Modo +s
    bool invite_only;         // Modo +i

public:
    bool hasPassword() const;
    bool checkPassword(const std::string& password) const;
    void setPassword(const std::string& password);
    void setPrivate(bool mode);
    // ... outros métodos
```

#### Server Class
```cpp
public:
    Channel* create_channel(const std::string& name);
    Channel* create_channel(const std::string& name, const std::string& password);
    bool join_channel(User* user, const std::string& channel);
    bool join_channel(User* user, const std::string& channel, const std::string& password);
```

Esta implementação fornece um sistema completo de canais com controle de acesso, seguindo as especificações do protocolo IRC.
