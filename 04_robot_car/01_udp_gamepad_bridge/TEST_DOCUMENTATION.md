# Test 1: UDP Gamepad Bridge Verification

## Objective
To verify that Python (`pygame`) can capture 2.4GHz Gamepad analog signals from the laptop and serialize them into UDP JSON packets. The ESP8266 must intercept these Wi-Fi packets and deserialize the JSON in real-time, proving a low-latency communication bridge for RC toys.

## Hardware & Connections
- ESP8266 (Standalone, powered via USB, no external circuits)
- EvoFox 2.4GHz Gamepad (Plugged into Laptop PC)
- Router Wi-Fi Network (`bansal home`)

## Software Components
- `01_udp_receiver.ino`: C++ Firmware running on ESP8266. Connects to `bansal home`, starts UDP listener on Port 4210.
- `gamepad_bridge.py`: Python script running on Laptop. Polls Xbox/PC Controller inputs and pushes them to ESP8266 IP over Port 4210.

## Execution Requirements
1. The ESP8266 must be flashed with `01_udp_receiver.ino`.
2. The user must read the Serial Monitor to identify the dynamically assigned local IP.
3. The user must manually input this IP address into `gamepad_bridge.py`.
4. The user must execute `python3 gamepad_bridge.py`.

## Testing Log & Results
- **[Status]**: Pending Flashing. Waiting on USB port permissions.
