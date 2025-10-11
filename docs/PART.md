# Comando PART - IRC Server

## Funcionalidade
O comando PART permite que um usuário saia de um canal.

### Sintaxe
```
PART #canal
```

### Restrições
- O usuário deve estar no canal para sair.

### Respostas
- **442 ERR_NOTONCHANNEL**: Usuário não está no canal.

### Exemplo
```
Cliente: PART #geral
Servidor: :localhost PART nick #geral
```
