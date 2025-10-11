# Comando KICK - IRC Server

## Funcionalidade
O comando KICK permite que um operador remova um usuário de um canal.

### Sintaxe
```
KICK #canal nick :motivo
```

### Restrições
- Apenas operadores podem usar o comando.
- O usuário deve estar no canal.

### Respostas
- **441 ERR_USERNOTINCHANNEL**: Usuário não está no canal.
- **482 ERR_CHANOPRIVSNEEDED**: Permissão negada.

### Exemplo
```
Cliente: KICK #geral nick :Comportamento inadequado
Servidor: :localhost KICK #geral nick :Comportamento inadequado
```
