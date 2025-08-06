#!/bin/bash

# Valores padrão para delta
delta=1

# Argumentos
if [ $# -ge 1 ]; then
    delta=$1
fi

# Obter lista de portas ativas em ordem decrescente
active_ports=$(systemctl list-units --type=service --state=active | grep -oP 'tvsapp@\K[0-9]+' | sort -nr)

# Contar o número de instâncias ativas
active_count=$(echo "$active_ports" | wc -l)

# Garantir que pelo menos uma instância permaneça
if [ $active_count -le 1 ]; then
    echo "Não é possivel realizar a operação, pois não existem ports ativas ou existe só uma."
    exit 1
fi

# Número de instâncias a remover, garantindo que pelo menos 1 permanece
to_remove=$((delta > (active_count - 1) ? (active_count - 1) : delta))

# Remover as instâncias de maior porta
for port in $(echo "$active_ports" | head -n $to_remove); do
    echo "Remover serviço tvsapp na porta $port"
    
    # Parar o serviço
    sudo systemctl stop tvsapp@$port.service
    sudo systemctl disable tvsapp@$port.service
done

echo "Operação de remove terminada"
