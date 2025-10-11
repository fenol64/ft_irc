# Comando JOIN - IRC Server

## Funcionalidade
O comando JOIN permite que um usuário entre em um canal existente ou crie um novo canal.

### Sintaxe
```
JOIN #canal
JOIN #canal senha
```

### Restrições
- O nome do canal deve começar com `#`.
- Se o canal for protegido por senha, a senha deve ser fornecida.
- Se o canal for `invite-only` (+i), o usuário deve ser convidado.

### Respostas
- **331 RPL_NOTOPIC**: Nenhum tópico definido para o canal.
- **332 RPL_TOPIC**: Tópico atual do canal.
- **403 ERR_NOSUCHCHANNEL**: Canal não existe.
- **475 ERR_BADCHANNELKEY**: Senha incorreta.
- **471 ERR_CHANNELISFULL**: Canal atingiu o limite de usuários.
- **473 ERR_INVITEONLYCHAN**: Canal é somente para convidados.

### Exemplo
```
Cliente: JOIN #geral
Servidor: :localhost 332 nick #geral :Bem-vindo ao canal geral!
```
