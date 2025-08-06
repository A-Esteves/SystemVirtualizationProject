#!/bin/bash

# Create necessary directories

# server
if [ ! -d "/opt/isel/tvs/tvsctl-srv/bin" ]; then
  mkdir -p /opt/isel/tvs/tvsctl-srv/bin
else
  echo "Directory /opt/isel/tvs/tvsctl-srv/bin already exists."
fi

# scripts server
if [ ! -d "/opt/isel/tvs/tvsctl-srv/bin/scripts" ]; then
  mkdir -p /opt/isel/tvs/tvsctl-srv/bin/scripts
else
  echo "Directory /opt/isel/tvs/tvsctl-srv/bin/scripts already exists."
fi

# cliente
if [ ! -d "/opt/isel/tvs/tvsctl-cli/bin" ]; then
  mkdir -p /opt/isel/tvs/tvsctl-cli/bin
else
  echo "Directory /opt/isel/tvs/tvsctl-cli/bin already exists."
fi


if [ ! -d "/run/isel/tvsctld" ]; then
  mkdir -p /run/isel/tvsctld
else
  echo "Directory /run/isel/tvsctld already exists."
fi

# Copy binaries
cp tvsctl-srv/src/tvsctld /opt/isel/tvs/tvsctl-srv/bin/
cp tvsctl-cli/src/tvsctl /opt/isel/tvs/tvsctl-cli/bin/




# Copy scripts
cp tvsctl-srv/bin/scripts/tvsapp-reset.sh /opt/isel/tvs/tvsctl-srv/bin/scripts
cp tvsctl-srv/bin/scripts/tvsapp-inc.sh /opt/isel/tvs/tvsctl-srv/bin/scripts
cp tvsctl-srv/bin/scripts/tvsapp-dec.sh /opt/isel/tvs/tvsctl-srv/bin/scripts
cp tvsctl-srv/bin/scripts/tvsapp-stop.sh /opt/isel/tvs/tvsctl-srv/bin/scripts
cp tvsctl-srv/bin/scripts/tvsapp-start.sh /opt/isel/tvs/tvsctl-srv/bin/scripts
cp tvsctl-srv/bin/scripts/tvsapp-status.sh /opt/isel/tvs/tvsctl-srv/bin/scripts


# Copy systemd unit files
cp tvsctl-srv/etc/tvsctld.service /etc/systemd/system/
cp tvsctl-srv/etc/tvsctld.socket /etc/systemd/system/

# Set permissions
chown root:tvsgrp /opt/isel/tvs/tvsctl-srv/bin/tvsctld
chown root:tvsgrp /opt/isel/tvs/tvsctl-cli/bin/tvsctl
chmod 750 /opt/isel/tvs/tvsctl-srv/bin/tvsctld
chmod 750 /opt/isel/tvs/tvsctl-cli/bin/tvsctl

# Reload systemd and enable services
systemctl daemon-reload
systemctl enable tvsctld.service
systemctl enable tvsctld.socket
systemctl start tvsctld.socket
systemctl start tvsctld.service
