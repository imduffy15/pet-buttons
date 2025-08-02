# Smart Dog Training Button - 433MHz RF Transmitter Mod

Transform ordinary dog training buttons into smart home triggers! This project modifies ATPWONZ dog training buttons by adding an ATtiny85 microcontroller and SYN115 433MHz transmitter module. When pressed, the button maintains its original recordable functionality while also emitting RF signals for home automation integration.

Perfect for creating a "walkies button" that your dog can press to notify you it's time for a walk, or any other smart home automation you can imagine.

## Demo

![Demo Video](images/demo.MOV)
*Watch the button in action - demonstrates both the original audio functionality and the RF transmission*

## Features

- **Preserves original functionality** - Dog training button still records and plays audio
- **Smart home integration** - RF transmission triggers Home Assistant automations
- **Pet-safe modification** - No changes to external button design or safety
- **Ultra-low power consumption** - ATtiny85 with power-down sleep mode
- **Multiple button support** - Each button can have unique RF codes
- **Easy installation** - Fits inside existing button housing
- **Home Assistant ready** - Direct MQTT integration via Sonoff RF Bridge

## Hardware Requirements

### Base Hardware to Modify

- **ATPWONZ 4PCS Dog Buttons Talk Training** - [Amazon UK](https://www.amazon.co.uk/dp/B0CBKB4LJQ)
  - Available in Pink, Dark Blue, Yellow, and Green colors
  - Recordable dog training buttons with built-in speaker and microphone
  - Each button can store your custom audio message

### Electronics Components to Add

- **Digispark ATtiny85 Development Board** - [AliExpress](https://www.aliexpress.com/item/1005007952196292.html)
- **433MHz SYN115 Wireless Transmitter Module** - [AliExpress](https://www.aliexpress.com/item/1005006462071598.html)

### Integration Hardware (Receiver Side)

- **Sonoff RF Bridge 433** - [Tasmota Documentation](https://tasmota.github.io/docs/devices/Sonoff-RF-Bridge-433/)
- **Template Configuration** - [Blakadder Template](https://templates.blakadder.com/sonoff_RF_bridge.html)
- **Portisch Firmware** - [RF-Bridge-EFM8BB1](https://github.com/Portisch/RF-Bridge-EFM8BB1)

## Wiring Diagram

### Installation Photos

The following images show the actual installation inside the dog training button:

![Wiring Installation - View 1](images/wiring.JPG)
*ATtiny85 and SYN115 transmitter module installed inside the dog button housing*

![Wiring Installation - View 2](images/wiring_2.JPG)
*Close-up view showing the wiring connections and component placement*

### ATtiny85 Pin Configuration

| ATtiny85 Pin | Function | Connection | Description |
|--------------|----------|------------|-------------|
| P1 | RF Data | SYN115 Data Pin | 433MHz transmitter data input |
| P2 | Button Input | Dog Button Switch | Detects button press |
| 5V | Power | +3.3V | Power supply positive |
| GND | Ground | Common Ground | Power supply negative |

### SYN115 Transmitter Connections

| SYN115 Pin | Connection | Description |
|------------|------------|-------------|
| VCC | +3.3V | Power supply (3.3V recommended) |
| GND | Common Ground | Power supply negative |
| Data | ATtiny85 PB1 | RF data signal input |
| ANT | Wire Antenna | 17.3cm wire for 433MHz |

## Building

**Build and upload**

Each build generates a unique device ID, ensure each button has a unique device ID:

```bash
make upload
```

## Technical Implementation

### Protocol Details

The transmitter follows the [0xA4 protocol](https://github.com/Portisch/RF-Bridge-EFM8BB1/wiki/0xA4) for RF communication with fixed codes (no rolling codes).

## Home Assistant Setup

### Sonoff RF Bridge Configuration

1. **Flash Portisch firmware** on your Sonoff RF Bridge following the [installation guide](https://github.com/Portisch/RF-Bridge-EFM8BB1)

2. **Configure Tasmota** with the bridge template from [Blakadder](https://templates.blakadder.com/sonoff_RF_bridge.html)

3. **Add the Sonoff Bridge Rule** in Tasmota console:
   ```
   Rule1 ON RfReceived#Data=2EE961 DO Publish homeassistant/events/walkies_button {"event":"button_press","data":"2EE961","timestamp":"%timestamp%"} ENDON
   Rule1 1
   ```

### Home Assistant Automation

Add this automation to your `configuration.yaml`:

```yaml
automation:
  - alias: "Walkies Time!"
    description: "Triggered when the walkies button is pressed"
    trigger:
      - platform: mqtt
        topic: "homeassistant/events/walkies_button"
    action:
      - service: notify.persistent_notification
        data:
          title: "🐕 Walkies Time!"
          message: "Button pressed! RF Data: {{ trigger.payload_json.data }}"
```

### Multiple Button Configuration

For additional buttons, create separate rules and automations:

```
# Blue button (device ID: 0x3FF47)
Rule2 ON RfReceived#Data=3FF471 DO Publish homeassistant/events/food_button {"event":"button_press","data":"3FF471","timestamp":"%timestamp%"} ENDON
Rule2 1

# Yellow button (device ID: 0x4AA58)
Rule3 ON RfReceived#Data=4AA581 DO Publish homeassistant/events/play_button {"event":"button_press","data":"4AA581","timestamp":"%timestamp%"} ENDON
Rule3 1
```

Add corresponding automations for each button type (food, play, outside, etc.) following the same pattern as the walkies automation above.

## Technical References

- [Portisch RF Protocol Documentation](https://github.com/Portisch/RF-Bridge-EFM8BB1/wiki/0xA4)
- [ATtiny85 Datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-2586-AVR-8-bit-Microcontroller-ATtiny25-ATtiny45-ATtiny85_Datasheet.pdf)
- [Tasmota RF Bridge Documentation](https://tasmota.github.io/docs/devices/Sonoff-RF-Bridge-433/)
