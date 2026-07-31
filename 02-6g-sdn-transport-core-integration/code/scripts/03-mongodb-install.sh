#!/bin/bash
# Install MongoDB 4.4, required by Open5GS (for Ubuntu 20.04 Focal)

sudo apt install curl -y

# Register repository (older method — see fallback below if this fails)
echo "deb [ arch=amd64,arm64 ] https://repo.mongodb.org/apt/ubuntu focal/mongodb-org/4.4 multiverse" \
  | sudo tee /etc/apt/sources.list.d/mongodb-org-4.4.list

# ---- If the above fails (e.g. GPG errors), use this instead ----
sudo rm -f /etc/apt/sources.list.d/mongodb-org-4.4.list
sudo install -d -m 0755 /etc/apt/keyrings
curl -fsSL https://www.mongodb.org/static/pgp/server-4.4.asc | sudo gpg --dearmor -o /etc/apt/keyrings/mongodb-archive-keyring.gpg
echo "deb [arch=amd64,arm64 signed-by=/etc/apt/keyrings/mongodb-archive-keyring.gpg] https://repo.mongodb.org/apt/ubuntu focal/mongodb-org/4.4 multiverse" \
  | sudo tee /etc/apt/sources.list.d/mongodb-org-4.4.list
sudo apt-get update
sudo apt-get install -y mongodb-org
