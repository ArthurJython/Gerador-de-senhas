# Gerador de Senhas

Gera senhas pseudoaleatórias em C usando `rand()`.

## Caracteres suportados

- **Especiais:** `! @ # $ % & *`
- **Maiúsculas:** `A–Z`
- **Minúsculas:** `a–z`

## Uso

- `--help` → mostra ajuda.
- `--gerar` → gera uma senha padrão (16 caracteres, todos os grupos ativados).
- `--gerar -T <n>` → define o tamanho da senha (1 a 256).
- `--gerar -M <0|1>` → ativa ou desativa letras maiúsculas.
- `--gerar -m <0|1>` → ativa ou desativa letras minúsculas.
- `--gerar -E <0|1>` → ativa ou desativa caracteres especiais.

Sem flags, os três grupos vêm ativados (`-E 1 -M 1 -m 1`).

As flags `-T`, `-M`, `-m` e `-E` só funcionam junto com `--gerar`.

## Exemplo

    ./senha --gerar -T 26 -M 0 -m 1 -E 1

## Compilar

    gcc gerador-de-senhas.c -o senha -Wall -Wextra -Werror

## Sobre

Projeto de estudo da linguagem C, aprofundando cada vez mais.