# ESP32 Smart Environmental Monitoring System

A complete IoT demonstration using an ESP32, DHT22 sensor, Wi-Fi, MQTT transport, and a browser dashboard.

## System flow

DHT22 → ESP32 → Wi-Fi → MQTT broker → Web dashboard

## Features

- Temperature and humidity sampling every five seconds
- MQTT JSON telemetry
- Wi-Fi and MQTT reconnection attempts
- MQTT Last Will status message
- Sensor-value validation
- Browser dashboard with latest readings and recent-message history
- Separate local Wi-Fi credentials file

## Hardware

- ESP32 DevKit
- DHT22 temperature and humidity sensor
- Jumper wires

### Wiring

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA / DATA | GPIO 15 |

The Wokwi circuit is described in `diagram.json`.

## Firmware setup

1. Open the firmware in Wokwi or Arduino IDE.
2. Install the `DHTesp` and `PubSubClient` libraries.
3. Copy `firmware/secrets.example.h` to a local file named `secrets.h` beside `sketch.ino`.
4. For Wokwi, use `Wokwi-GUEST` and an empty password. For a physical board, enter your local Wi-Fi credentials.
5. Compile and run the firmware.

**Security:** Never commit your real `secrets.h`. The repository `.gitignore` excludes it. The public broker is unauthenticated and is for demonstration only.

## Dashboard setup

1. Open `dashboard/index.html` in a modern browser, or serve the `dashboard` folder using a local static web server.
2. Ensure the firmware is running and publishing to the configured MQTT topics.
3. The dashboard connects to HiveMQ using MQTT over secure WebSockets (`wss://broker.hivemq.com:8884/mqtt`).

The dashboard and firmware must use the same `DEVICE_ID` and topic names. The dashboard uses the public broker, so messages on public topics may be visible to others. Use a private authenticated broker and TLS credentials for real deployments.

## MQTT topics

- `capstone/environment/esp32_environment_monitor_01/data`
- `capstone/environment/esp32_environment_monitor_01/status`

Example telemetry:

```json
{
  "device_id": "esp32_environment_monitor_01",
  "temperature": 28.00,
  "humidity": 65.00,
  "uptime_seconds": 5
}
```

## Reliability and power considerations

- Firmware retries Wi-Fi and MQTT connections without long blocking retry loops.
- MQTT Last Will marks the device offline after an unexpected disconnect.
- Sensor values are checked before publishing.
- Sampling interval is five seconds to avoid unnecessary frequent transmissions.
- For battery operation, measure actual current draw and implement a tested sleep strategy; this demo does not yet implement deep sleep or battery monitoring.

## Validation checklist

- [ ] ESP32 joins Wi-Fi
- [ ] MQTT connection succeeds
- [ ] Sensor values appear in Serial Monitor
- [ ] MQTT telemetry arrives on the data topic
- [ ] Dashboard displays readings
- [ ] Wi-Fi interruption and recovery tested
- [ ] MQTT interruption and recovery tested
- [ ] Actual screenshots added to `evidence/`

## Limitations

This is a learning and portfolio demonstration. The public MQTT broker on port 1883 is unencrypted and unauthenticated. Do not send private data or use it as a production deployment. Use a private broker with authentication and TLS for production.

## Repository structure

- `firmware/` — ESP32 firmware and safe credential template
- `dashboard/` — browser dashboard
- `diagrams/` — system architecture source
- `evidence/` — add real project screenshots
- `diagram.json` — Wokwi circuit definition

## License

MIT. See `LICENSE`.
