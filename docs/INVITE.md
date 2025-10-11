# Comando INVITE - IRC Server

## Funcionalidade
O comando INVITE permite que um usuário convide outro para um canal.

### Sintaxe
```
INVITE nick #canal
```

### Restrições
- Apenas operadores podem convidar para canais `invite-only` (+i).

### Respostas
- **341 RPL_INVITING**: Convite enviado com sucesso.
- **442 ERR_NOTONCHANNEL**: Usuário não está no canal.
- **482 ERR_CHANOPRIVSNEEDED**: Permissão negada.

### Exemplo
```
Cliente: INVITE nick #geral
Servidor: :localhost 341 nick #geral
```
