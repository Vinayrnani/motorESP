#!/bin/bash
set -e

echo "Compiling firmware..."
mkdir -p build
rm -rf build/.cache
./bin/arduino-cli compile -b esp8266:esp8266:nodemcu -j 0 --build-path build/.cache --output-dir build motorESP.ino

echo "Copying firmware to firmware.bin..."
cp build/motorESP.ino.bin firmware.bin

RELAY_URL="${RELAY_URL:-http://127.0.0.1:18000}"
RELAY_URL="${RELAY_URL%/}"

echo "Checking for ESP on relay at $RELAY_URL..."
if curl -sf -m 20 "$RELAY_URL/status" | grep -q '"tunnel":"connected"'; then
    TARGET="$RELAY_URL"
    echo "ESP reachable via relay."
else
    echo "Relay unavailable or ESP tunnel disconnected. Trying motorESP.local..."
    IP=$(ping -c 1 motorESP.local 2>/dev/null | grep -oE '[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+' | head -n 1)
    if [ -z "$IP" ]; then
        echo "Could not reach ESP via relay or motorESP.local"
        exit 1
    fi
    TARGET="http://$IP"
    echo "Found IP: $IP"
fi

echo "Deploying to $TARGET/update via OTA..."
RESP=$(curl -fsS -X POST -F "image=@firmware.bin" "$TARGET/update")
if ! printf '%s' "$RESP" | grep -q 'Update Success!'; then
    echo "OTA did not report success: $RESP"
    exit 1
fi

echo "Deployment complete."
