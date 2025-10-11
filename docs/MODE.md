# Comando MODE - IRC Server

## Funcionalidade
O comando MODE permite que um usuário visualize ou altere as configurações de um canal.

### Sintaxe
```
MODE #canal
MODE #canal +modes
MODE #canal -modes
```

### Modos Suportados
- **+i**: Canal somente para convidados.
- **+t**: Apenas operadores podem alterar o tópico.
- **+k**: Define uma senha para o canal.
- **+l**: Define um limite de usuários.

### Restrições
- Apenas operadores podem alterar modos.

### Respostas
- **324 RPL_CHANNELMODEIS**: Modos atuais do canal.
- **482 ERR_CHANOPRIVSNEEDED**: Permissão negada.

### Exemplo
```
Cliente: MODE #geral +i
Servidor: :localhost MODE #geral +i
```
