#!/bin/bash

# Compila o programa (opcional)
make
# ou gcc myavl.c -o myavl

# Loop pelos testes 1 a 4
for i in {1..4}; do
    echo "Executando teste $i..."
    
    # Executa o programa com entrada e saída redirecionadas
    ./myht < teste${i}.in > teste${i}.sol
    
    # Compara a saída gerada com a esperada
    diff -q teste${i}.sol teste${i}.out > /dev/null

    # Verifica o resultado do diff
    if [ $? -eq 0 ]; then
        echo "Teste $i: OK"
    else
        echo "Teste $i: Diferente"
        # Opcional: mostrar as diferenças
        diff teste${i}.sol teste${i}.out
    fi
    echo
done
