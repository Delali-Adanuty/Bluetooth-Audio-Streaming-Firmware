import serial
import time
import sys

PORT = "COM6"
BAUD = 115200
OUTPUT_FILE = "test/monitor_log.txt"

print(f"Capturing from {PORT} to {OUTPUT_FILE}")
print("Connect/disconnect your phone 20+ times, then press Ctrl+C to stop\n")

with serial.Serial(PORT, BAUD, timeout=1) as ser, \
     open(OUTPUT_FILE, "w", encoding="utf-8") as f:
    try:
        while True:
            line = ser.readline().decode("utf-8", errors="replace").strip()
            if line:
                print(line)
                f.write(line + "\n")
                f.flush()
    except KeyboardInterrupt:
        print(f"\nDone. Saved to {OUTPUT_FILE}")