# Comando NAMES - IRC Server

## Funcionalidade
O comando NAMES lista os usuários presentes em um canal.

### Sintaxe
```
NAMES #canal
```

### Restrições
- O canal deve existir.

### Respostas
- **353 RPL_NAMREPLY**: Lista de usuários no canal.
- **366 RPL_ENDOFNAMES**: Fim da lista de usuários.

### Exemplo
```
Cliente: NAMES #geral
Servidor: :localhost 353 nick = #geral :nick1 nick2 nick3
Servidor: :localhost 366 nick #geral :End of /NAMES list.
```
