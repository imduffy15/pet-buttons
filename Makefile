.PHONY: help build upload clean

# Default target
all: build

# Default target
help:
	@echo "433MHz Transmitter Build System"
	@echo "Usage: make build RF_DATA_PIN=PB2 BUTTON_PIN=PB3"


# Build the firmware
build:
	@echo "Building firmware for ATTINY85..."
	@./build_with_flags.sh

# Upload firmware to the microcontroller
upload:
	@./build_with_flags.sh -t upload


# Clean build artifacts
clean:
	@echo "Cleaning build files..."
	uvx platformio run clean
