# Testes etapa 5

Este diretório contém casos de teste para a geração de código ILOC.
Cada arquivo `.src` é um programa na linguagem fonte. O arquivo `.expect` associado contém o prefixo esperado do código ILOC (linhas iniciais essenciais).

Script `run_tests.sh`:

- Compila etapa5
- Para cada teste, roda o parser e captura o ILOC
- Compara prefixo esperado

Adapte os `.expect` conforme evoluir a gramática (ex.: controle de fluxo ainda será refinado).
