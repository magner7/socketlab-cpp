# SocketLab

![License](https://img.shields.io/badge/license-MIT-blue.svg)

## Visão geral

O **SocketLab** é um pequeno laboratório de programação de redes desenvolvido em C++20.

Criei este projeto para ajudar quem está começando a entender como funciona a comunicação entre um cliente e um servidor. Em vez de focar apenas na teoria, a ideia é mostrar tudo acontecendo na prática, desde a criação de uma conexão TCP até a troca de mensagens entre os dois lados.

Muitos sistemas utilizam exatamente esses conceitos, seja em jogos online, aplicações distribuídas, APIs ou qualquer software que precise se comunicar pela rede.

> Este é um projeto de estudo criado para organizar esses conceitos de forma simples, didática e fácil de acompanhar.

## O que você vai encontrar

O projeto aborda alguns dos principais conceitos envolvidos em uma aplicação cliente-servidor, como:

- criação e gerenciamento de sockets TCP;
- aceitação de conexões pelo servidor;
- conexão de clientes;
- troca de mensagens entre cliente e servidor;
- enquadramento (framing) de mensagens utilizando um cabeçalho com tamanho;
- leitura de mensagens recebidas parcialmente;
- organização de um projeto de redes em C++;
- uso de RAII para gerenciamento automático de recursos do sistema.

## Como funciona

O servidor permanece escutando em uma porta aguardando novas conexões.

Sempre que um cliente se conecta, uma nova sessão é criada. Durante essa sessão ocorre a troca de mensagens utilizando um protocolo extremamente simples criado exclusivamente para o SocketLab.

Cada mensagem começa com um cabeçalho de quatro bytes contendo o tamanho do conteúdo. Em seguida são enviados os dados propriamente ditos.

Essa abordagem demonstra um conceito importante: o TCP não envia mensagens prontas, apenas um fluxo contínuo de bytes. Cabe à aplicação reconstruir cada mensagem corretamente.

## Tecnologias utilizadas

- C++20
- CMake
- Sockets POSIX
- TCP
- CTest

## Como executar

Compile o projeto:

```bash
cmake -S . -B build
cmake --build build
```

Em um terminal, inicie o servidor:

```bash
./build/socketlab_server 5000 2
```

Em outro terminal, execute o cliente:

```bash
./build/socketlab_client 5000
```

Você pode abrir vários clientes para observar o comportamento do servidor.

Para executar os testes:

```bash
ctest --test-dir build --output-on-failure
```

## Objetivo

O SocketLab está sendo desenvolvido de forma incremental.

Cada nova etapa introduz apenas alguns conceitos novos, permitindo que o projeto evolua de maneira natural e que o código continue simples de estudar.

A principal intenção é que qualquer pessoa consiga abrir os arquivos, acompanhar a implementação e entender não apenas **o que** o código faz, mas principalmente **por que** cada decisão foi tomada.# socketlab-cpp
