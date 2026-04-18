#!/bin/bash
set -e

echo "1. Downloading Arduino CLI locally (This is our C/C++ Compiler)..."
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh -s -- -b ./bin

echo "2. Telling the Compiler where to find the ESP8266 Hardware definitions..."
cat << EOF > arduino-cli.yaml
board_manager:
  additional_urls:
    - https://arduino.esp8266.com/stable/package_esp8266com_index.json
EOF

echo "3. Updating compiler index..."
./bin/arduino-cli core update-index --config-file arduino-cli.yaml

echo "4. Installing ESP8266 C++ Core (This might take a minute)..."
./bin/arduino-cli core install esp8266:esp8266 --config-file arduino-cli.yaml

echo "5. Compiler Setup Complete!"
