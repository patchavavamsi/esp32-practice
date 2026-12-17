# ESP32 GPIO Pinout and Safety

### 1. Input-only pins
GPIO 34, 35, 36, 37, 38 and 39 are input-only pins. They cannot be configured as outputs and do not have internal pull-up or pull-down resistors.

### 2. Strapping pins
The classic ESP32 has five strapping pins:
- GPIO 0 – Boot mode
- GPIO 2 – Boot mode
- GPIO 5 – SDIO timing
- GPIO 12 (MTDI) – Flash voltage selection
- GPIO 15 (MTDO) – Boot-time UART printing configuration

These pins are sampled during startup. Incorrect external logic levels can affect normal booting.

### 3. GPIO output current
Typical datasheet values:
- Source current: 40 mA for CPU/RTC domains.
- Source current: 20 mA for SDIO domain.
- Sink current: 28 mA.

These are typical electrical test values, not recommended continuous operating limits. Use low GPIO currents and external drivers for high-current devices.

### Conclusion
Understanding GPIO restrictions and current limits helps prevent hardware damage and ESP32 boot problems.