#!/bin/bash

# Valor padrão para o elasticsearch
stop_db=false

# Processar argumentos
if [ "$1" == "-db" ]; then
    stop_db=true
fi

# Desativar o site no Nginx
echo "Desativar o site no Nginx..."
unlink /etc/nginx/sites-enabled/tvsapp.conf 2>/dev/null
sudo systemctl reload nginx

# Parar instâncias da aplicação web
active_ports=$(systemctl list-units --type=service --state=active | grep -oP 'tvsapp@\K[0-9]+')
if [ -z "$active_ports" ]; then     # caso de não haver ports ativas
    echo "Nenhuma instância ativa encontrada."
else
    for port in $active_ports; do
        echo "Parar serviço tvsapp@$port"
        sudo systemctl stop tvsapp@$port.service
    done
fi

# Opcionalmente parar o Elasticsearch
if [ "$stop_db" = true ]; then
    echo "Parar o Elasticsearch..."
    sudo systemctl stop elasticsearch.service
fi

echo "Operação de stop terminada."
