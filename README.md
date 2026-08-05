# Gerenciador de Senhas

Aplicação de linha de comando em C para cadastrar, listar e deletar credenciais (serviço, usuário e senha), com persistência em arquivo — os dados não se perdem ao fechar o programa.


## Funcionalidades

- Cadastrar nova credencial
- Listar todas as credenciais salvas
- Deletar uma credencial específica
- Dados salvos automaticamente em `senhas.txt`, carregados sempre que o programa inicia

## Como compilar e rodar

```bash
gcc main.c -o gerenciador
./gerenciador
```

## Tecnologias

- C (linguagem base)
- Manipulação de arquivos (`fopen`, `fprintf`, `fgets`) para persistência
- Structs para organizar os dados de cada credencial

## Possíveis melhorias futuras
"
- Criptografar as senhas antes de salvar (hoje ficam em texto puro no arquivo)
- Buscar credencial por nome do serviço

## Autor

Nycolas Araújo Lopes Caetano

---

Desenvolvido com apoio do Claude (Anthropic) como ferramenta de aprendizado para revisão de código, correção de bugs e boas práticas em C.