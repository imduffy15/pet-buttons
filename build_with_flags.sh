#!/bin/bash

DEVICE_ID="0x$(printf "%05X" $((RANDOM % 1048576)))"
DEVICE_ID_DEC=$((DEVICE_ID))
PACKET_DATA_HEX=$(printf "%06X" $(((DEVICE_ID_DEC << 4) | 0x1)))

echo "Device ID: \"$(echo "$PACKET_DATA_HEX" | cut -c2-)\""

export PLATFORMIO_BUILD_FLAGS="-DDEVICE_ID=$DEVICE_ID"

if [ "$RF_DATA_PIN" ]; then
    export PLATFORMIO_BUILD_FLAGS="$PLATFORMIO_BUILD_FLAGS -DRF_DATA_PIN=$RF_DATA_PIN"
    echo "RF Data Pin: $RF_DATA_PIN"
fi

if [ "$BUTTON_PIN" ]; then
    export PLATFORMIO_BUILD_FLAGS="$PLATFORMIO_BUILD_FLAGS -DBUTTON_PIN=$BUTTON_PIN"
    echo "Button Pin: $BUTTON_PIN"
fi

uvx platformio run "$@"
