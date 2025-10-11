# Comando TOPIC - IRC Server

## Funcionalidade
O comando TOPIC permite que um usuário visualize ou altere o tópico de um canal.

### Sintaxe
```
TOPIC #canal
TOPIC #canal :novo tópico
```

### Restrições
- O usuário deve estar no canal para visualizar ou alterar o tópico.
- Apenas operadores podem alterar o tópico se o canal tiver o modo +t.

### Respostas
- **331 RPL_NOTOPIC**: Nenhum tópico definido para o canal.
- **332 RPL_TOPIC**: Tópico atual do canal.
- **442 ERR_NOTONCHANNEL**: Usuário não está no canal.
- **482 ERR_CHANOPRIVSNEEDED**: Permissão negada.

### Exemplo
```
Cliente: TOPIC #geral
Servidor: :localhost 332 nick #geral :Bem-vindos ao canal geral!
```
