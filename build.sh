#!/bin/bash

LAST_PLAT_FILE=.last_platform

if [ -n "$1" ]; then
    PHYTIUM_PLAT=$1
    echo "$PHYTIUM_PLAT" > $LAST_PLAT_FILE
    echo "Platform set to: $PHYTIUM_PLAT"
else
    if [ -f "$LAST_PLAT_FILE" ]; then
        PHYTIUM_PLAT=$(cat $LAST_PLAT_FILE)
        echo "Using last platform: $PHYTIUM_PLAT"
    else
        echo "Error: No platform specified and no default found."
        echo "Usage: $0 <platform>"
        echo "Example: $0 a"
        exit 1
    fi
fi

if [ -z "$PHYTIUM_PLAT" ]; then
    echo "Error: Platform is empty!"
    exit 1
fi

mkdir -p plat/phytium/common 
cp plat/phytium/$PHYTIUM_PLAT/tests.xml plat/phytium/common/

make PLAT=$PHYTIUM_PLAT  CROSS_COMPILE=aarch64-none-elf- all