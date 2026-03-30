# ESP32 Bluetooth Speaker Firmware

A Bluetooth A2DP audio sink implementation on the ESP32, allowing any phone or
computer to stream audio to the ESP32 over Classic Bluetooth — similar to how a
Bluetooth speaker works.

## Hardware

- ESP32 development board (tested on ESP32-WROOM, chip revision v3.1)
- 3.5mm stereo headphone jack breakout board
- 3x jumper wires

### Wiring

| ESP32 Pin | Jack Pin     |
| --------- | ------------ |
| GPIO25    | Tip (Left)   |
| GPIO26    | Ring (Right) |
| GND       | Sleeve       |

## Software

Built with ESP-IDF v5.5.3 using the Bluedroid Bluetooth stack.

### Project Structure

```
bt_speaker/
├── main/
│   ├── main.c              # Entry point, Bluetooth callbacks
│   ├── audio_output.c      # Audio pipeline, stats logging
│   └── audio_output.h
├── test/
│   ├── capture_monitor.py  # Captures serial monitor output to file
│   └── test_reconnect.py   # Parses monitor log, produces reconnect_log.csv
└── README.md
```

### How It Works

1. ESP32 advertises itself as a Classic Bluetooth device named "ESP32 Speaker"
2. Phone pairs and connects via A2DP (Advanced Audio Distribution Profile)
3. Phone streams SBC-compressed audio, ESP32 decodes it internally
4. Decoded PCM samples are written to the I2S peripheral driving the DAC
5. Audio outputs on GPIO25/26 to the 3.5mm jack

## Building and Flashing

Requires ESP-IDF v5.x. Run from the ESP-IDF Command Prompt:

```bash
idf.py set-target esp32
idf.py -p COM6 flash monitor
```

## Reconnect Testing

The test suite measures Bluetooth reconnection reliability and timing.

### Running Tests

1. Flash firmware and open serial monitor:

```bash
python test/capture_monitor.py
```

2. Connect and disconnect your phone 5+ times while audio is playing

3. Press Ctrl+C to stop capture, then parse results:

```bash
python test/test_reconnect.py test/monitor_log.txt
```

Results are saved to `reconnect_log.csv`.

### Results

| Metric            | Value  |
| ----------------- | ------ |
| Total cycles      | 6      |
| Average reconnect | 9.22s  |
| Fastest reconnect | 5.76s  |
| Slowest reconnect | 13.01s |

Reconnect variance is caused by the ESP32 entering Bluetooth sniff mode between
connections — cycles where sniff interval was 500ms were consistently slower than
cycles where the link supervision timeout was shorter.

## Known Issues / Future Work

- [ ] Physical audio output pending (3.5mm breakout board)
- [ ] AVRCP not initialized — play/pause/skip buttons on headphones don't work
- [ ] Reconnect time variance could be reduced by tuning sniff mode parameters
- [ ] Python test harness limited to manual connect/disconnect cycles on Windows
      due to lack of Classic Bluetooth API support in modern Python libraries
