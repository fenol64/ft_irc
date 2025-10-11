# Comando PRIVMSG - IRC Server

## Funcionalidade
O comando PRIVMSG permite que um usuário envie mensagens privadas para outro usuário ou canal.

### Sintaxe
```
PRIVMSG nick :mensagem
PRIVMSG #canal :mensagem
```

### Restrições
- O destinatário deve ser um usuário válido ou um canal existente.
- O usuário deve estar no canal para enviar mensagens.

### Respostas
- **401 ERR_NOSUCHNICK**: Usuário ou canal não existe.
- **404 ERR_CANNOTSENDTOCHAN**: Não é possível enviar mensagem para o canal.

### Exemplo
```
Cliente: PRIVMSG #geral :Olá, pessoal!
Servidor: :nick!user@host PRIVMSG #geral :Olá, pessoal!
```
