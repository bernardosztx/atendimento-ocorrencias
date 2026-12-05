# Sistema de Controle de Atendimento de Ocorrências Policiais

Segundo trabalho prático da disciplina de Linguagem de Programação I (UFSC - Araranguá).

O sistema controla a frota de viaturas de uma delegacia, as ocorrências registradas e o atendimento dessas ocorrências pelas viaturas. É uma evolução do primeiro trabalho: os vetores foram trocados por listas encadeadas e os dados agora ficam salvos em arquivos.

## Funcionalidades

**Cadastro de frota**
- Incluir viatura (código gerado automaticamente)
- Listar todas as viaturas / listar viaturas ativas
- Listar viaturas por modelo
- Dar baixa em uma viatura
- Consultar viatura por código
- Excluir viatura

**Cadastro de ocorrência**
- Incluir ocorrência (código gerado automaticamente)
- Listar todas / atendidas / pendentes
- Consultar ocorrência por código ou por tipo
- Excluir ocorrência

**Atendimento de ocorrência**
- Atender uma ocorrência pendente com uma viatura ativa
- Listar ocorrências atendidas por viatura, por tipo ou por intervalo de data

## Como clonar, compilar e executar

Clonar o repositório:

> git clone https://github.com/bernardosztx/trabalho

Entrar na pasta do projeto:

> cd trabalho

Criar a pasta dos arquivos objeto (ela não vai para o repositório):

> mkdir objs

Compilar:

> make

Executar (Windows):

> ./trabalho.exe

Executar (Linux):

> ./trabalho

Para apagar os arquivos objeto:

> make remover

## Estrutura do projeto

```text
├── arquivos
│   ├── frotas.bin            dados das viaturas
│   └── ocorrencias.bin       dados das ocorrências
├── include
│   ├── arquivos.h
│   ├── conf.h                caminhos dos arquivos
│   ├── consultas.h
│   ├── listas.h
│   ├── menus.h
│   ├── relatorios.h
│   ├── tipos.h               structs dos dados, dos nós e de controle das listas
│   └── utils.h
├── relatorios
│   ├── lista_frotas.html
│   └── lista_ocorrencias.html
├── src
│   ├── arquivos.c            salvar/ler binários, liberar listas e exportar HTML
│   ├── consultas.c           buscas, baixa de viatura e atendimento
│   ├── listas.c              cadastro, inserção e exclusão nas listas
│   ├── main.c                listas, menu principal, leitura e gravação dos dados
│   ├── menus.c               menus e submenus
│   ├── relatorios.c          listagens na tela e em CSV
│   └── utils.c               maiúscula e escolha da saída (tela ou CSV)
├── Makefile
└── README.md
```

## Autor

Bernardo de Souza Teixeira - Engenharia de Computação, UFSC Araranguá.