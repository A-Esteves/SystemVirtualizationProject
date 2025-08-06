#!/bin/bash

# Valores padrão para scale e base
scale=1
base=35000

# Argumentos
if [ $# -ge 1 ]; then
    scale=$1
fi
if [ $# -ge 2 ]; then
    base=$2
fi

# Iterar pelas portas em instâncias consecutivas
for ((i = 0; i < scale; i++)); do
    port=$((base + i))
    echo "Configurar o serviço tvsapp na porta $port"

    # Parar e desabilitar o serviço
    sudo systemctl stop tvsapp@$port.service 2>/dev/null
    sudo systemctl disable tvsapp@$port.service 2>/dev/null
done

echo "Operação de configuração terminada"
