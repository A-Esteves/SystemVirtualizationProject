#!/bin/bash

echo "Status of nginx-web_apps-elasticsearch:"

# Verificar o estado do Nginx
if systemctl is-active --quiet nginx; then
    echo "Serviço@nginx: ativo"
else
    echo "Serviço@nginx: inativo"
fi

# Verificar as instâncias da aplicação web
web_apps=$(systemctl list-units --type=service --state=running | grep -oP 'tvsapp@\K[0-9]+')
if [ -n "$web_apps" ]; then
    echo "Serviço@WebApps: Serviço ativo nos ports: $web_apps"
else
    echo "Serviço@WebApps: inativo"     # Nenhuma instância ativa
fi

# Verificar o estado do banco de dados
if systemctl is-active --quiet elasticsearch; then
    echo "Serviço@elasticsearch: ativo"
else
    echo "Serviço@elasticsearch: inativo"
fi
