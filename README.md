# Desafio WAR Estruturado – Tema 1

Trabalho da disciplina de Programação Estruturada da Estácio. Este projeto apresenta uma versão simplificada do jogo WAR, implementada em linguagem C utilizando conceitos de programação estruturada.

A aplicação demonstra o uso de variáveis, vetores, estruturas (struct), funções, condicionais, loops e geração de números aleatórios. O objetivo é criar um jogo básico no qual dois jogadores disputam territórios, realizam ataques e tentam conquistar todas as regiões do oponente.

## Regras Simplificadas
- Dois jogadores: Jogador 1 e Jogador 2.
- Cada jogador inicia com três territórios, cada um contendo cinco exércitos.
- Em seu turno, o jogador pode atacar um território inimigo ou passar a vez.
- A batalha é decidida pelo sorteio de dois números (1 a 6), simulando dados.
- O território atacante perde 1 exército se perder a rodada.
- O território defensor perde 1 exército se perder a rodada; caso chegue a zero, o território é conquistado.
- O jogo termina quando um dos jogadores perde todos os seus territórios.

## Estrutura do Projeto
O projeto contém os seguintes arquivos:

- main.c — código-fonte principal do jogo.
- README.md — este arquivo de documentação.

## Como Compilar e Executar
Para rodar o jogo, é necessário ter o compilador GCC instalado.

### Windows (MinGW)
Abra o terminal dentro da pasta do projeto e execute:

gcc main.c -o war.exe  
war.exe

### Linux / WSL / MacOS
gcc main.c -o war  
./war

## Observações
Este projeto tem finalidade exclusivamente acadêmica e faz parte da avaliação da disciplina. O foco está nos conceitos de programação estruturada, não na implementação completa do jogo original WAR.
