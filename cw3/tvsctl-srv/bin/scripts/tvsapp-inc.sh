#!/bin/bash

# Valor padrão para delta
delta=1

# Argumentos
if [ $# -ge 1 ]; then
    delta=$1
fi


# Determinar a maior porta configurada e ativa
last_port=$(systemctl list-units --type=service --state=active | grep -oP 'tvsapp@\K[0-9]+' | sort -n | tail -1)

# Se nenhuma porta estiver configurada, começar pela port base 35000
if [ -z "$last_port" ]; then
    last_port=34999
fi

# Adicionar novas instâncias
for ((i = 1; i <= delta; i++)); do
    port=$((last_port + i))
    echo "Adicionar serviço tvsapp na port $port"

    # Iniciar o novo serviço
    sudo systemctl enable tvsapp@$port.service
    sudo systemctl start tvsapp@$port.service
done

echo "Operação de de start de serviço terminada"