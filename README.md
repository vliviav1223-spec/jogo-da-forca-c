# Jogo da Forca em C

Projeto de jogo da forca desenvolvido em linguagem C no terminal.

## Funcionalidades

- Escolha aleatória de palavras
- Sistema de tentativas e erros
- Desenho dinâmico da forca
- Leitura de palavras através de arquivo `.txt`
- Possibilidade de adicionar novas palavras ao banco de dados
- Verificação de vitória e derrota

---

## Tecnologias utilizadas

- Linguagem C
- Biblioteca padrão da linguagem
- Manipulação de arquivos (`FILE`)
- Strings (`string.h`)
- Geração de números aleatórios (`time.h`)
- Estruturas condicionais e loops

---

## Estrutura do projeto

```txt
📁 jogo-da-forca-c
 ├── jogodeforca.c
 ├── cabecario.h
 ├── palavras.txt
 └── prototipo008.exe
```

---

## Como executar

### Compilar

```bash
gcc jogodeforca.c -o forca
```

### Executar

```bash
./forca
```

No Windows:

```bash
forca.exe
```

---

## Como funciona o banco de palavras

O arquivo `palavras.txt` armazena todas as palavras do jogo.

Exemplo:

```txt
5
banana
cachorro
computador
teclado
internet
```

A primeira linha representa a quantidade de palavras cadastradas.

---

## Conceitos praticados

Durante o desenvolvimento deste projeto foram praticados conceitos como:

- Ponteiros
- Arrays
- Funções
- Variáveis globais
- Manipulação de arquivos
- Loops
- Condicionais
- Modularização
- Lógica de programação

---

## Melhorias futuras

- Interface gráfica
- Sistema de dificuldade
- Ranking de jogadores
- Sistema de pontuação
- Remover palavras duplicadas
- Aceitar acentos e caracteres especiais

---

## Autor

Desenvolvido por Livia.
