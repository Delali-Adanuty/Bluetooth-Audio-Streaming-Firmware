import sys
import csv
import re

def parse_log(filename):
    results = []
    last_disconnect_time = None
    cycle = 0

    with open(filename, "r", encoding="utf-8", errors="replace") as f:
        for line in f:
            if "A2DP connection state: Connected" in line:
                match = re.search(r'I \((\d+)\)', line)
                if match:
                    connect_time = int(match.group(1))
                    reconnect_time = None
                    if last_disconnect_time is not None:
                        reconnect_time = round((connect_time - last_disconnect_time) / 1000, 3)
                    cycle += 1
                    results.append({
                        "cycle": cycle,
                        "connect_time_ms": connect_time,
                        "reconnect_time_s": reconnect_time if reconnect_time is not None else "first_connection"
                    })
                    print(f"Cycle {cycle}: connected at {connect_time}ms, reconnect took {reconnect_time}s")

            elif "A2DP connection state: Disconnected" in line:
                match = re.search(r'I \((\d+)\)', line)
                if match:
                    last_disconnect_time = int(match.group(1))
                    print(f"  Disconnected at {last_disconnect_time}ms")

    if not results:
        print("No connection events found.")
        return

    with open("reconnect_log.csv", "w", newline="") as f:
        writer = csv.DictWriter(f,
            fieldnames=["cycle", "connect_time_ms", "reconnect_time_s"])
        writer.writeheader()
        writer.writerows(results)

    numeric = [r["reconnect_time_s"] for r in results
               if isinstance(r["reconnect_time_s"], float)]
    if numeric:
        print(f"\nTotal cycles: {cycle}")
        print(f"Average reconnect time: {sum(numeric)/len(numeric):.2f}s")
        print(f"Fastest: {min(numeric):.2f}s")
        print(f"Slowest: {max(numeric):.2f}s")
    print("Saved to reconnect_log.csv")

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python test_reconnect.py <monitor_log.txt>")
    else:
        parse_log(sys.argv[1])