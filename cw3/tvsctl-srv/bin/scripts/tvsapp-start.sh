#!/bin/bash

# Iniciar o Elasticsearch
echo "Inciar o Elasticsearch..."
sudo systemctl start elasticsearch.service || echo "Erro ao iniciar o Elasticsearch."

# Iniciar todas as instâncias da aplicação web
echo "Iniciando instâncias da aplicação web..."
inactive_ports=$(systemctl list-units --type=service --state=loaded | grep -oP 'tvsapp@\K[0-9]+' | sort -n)

if [ -z "$inactive_ports" ]; then
    echo "Nenhuma instância configurada encontrada."
else
    for port in $inactive_ports; do
        echo "Iniciar o serviço tvsapp@$port"
        sudo systemctl start tvsapp@$port.service
    done
fi

# Reativar o site no Nginx
echo "Ativar o site no Nginx..."
if [ -f /etc/nginx/sites-available/tvsapp ]; then
    sudo ln -sf /etc/nginx/sites-available/tvsapp /etc/nginx/sites-enabled/tvsapp
    sudo systemctl reload nginx
else
    echo "Configuração do site Nginx não encontrada em /etc/nginx/sites-available/tvsapp."
fi

echo "Operação de start terminada."