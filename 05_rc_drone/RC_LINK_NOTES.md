# Phase 1 / 04 Robot Car Documentation & Notes

## Objective
Establish a foundational "Python Laptop -> UDP -> ESP8266" bridging architecture using a 2.4GHz Gamepad, specifically to control a robot car chassis.

## Hardware List
- NodeMCU v3 (ESP-12E)
- 2.4GHz USB Gamepad (connected to Laptop)
- Laptop running Python 3 (pygame + socket)

## Execution, Error, & Test Log

### 1. Hardware Pin Physics Errors
*   **The DTR Freezing Bug:** We attempted to read the ESP IP address via standard linux tools (`cat /dev/ttyUSB0` and `stty`). This unexpectedly hard-froze the NodeMCU. *Root Cause:* Opening the raw serial port dropped the USB DTR line, which on a NodeMCU is directly tied to `GPIO0`, forcing it into an indefinite bootloader reset loop! 
*   **Solution:** Bypass the Serial Monitor completely by hardcoding Static IPs and using Network Auto-Discovery.

### 2. Environment & Compiler Errors
*   **Root Isolation Bug:** Compiling the C++ code using `su` or `# root` completely isolated `arduino-cli` from its `/home/randombro/.arduino15` compiler chains, causing `Unknown platform esp8266` errors.
*   **Permission Fixes:** Kept the compiler inside the `randombro` terminal, but used the `root` terminal exclusively for temporarily unlocking the physical port via `sudo chmod a+rw /dev/ttyUSB0`.
*   **Python Virtualization:** Eliminated `ModuleNotFoundError: pygame` by wrapping the joystick scanner entirely inside an isolated `python3 -m venv .venv` sandbox.

### 3. Networking & UDP Topology Discoveries
*   **Test 1 (Static IP):** Failed. Modern routers usually reject arbitrary IP (`192.168.29.200`) assignments.
*   **Test 2 (UDP Auto-Discovery Base):** We configured the ESP8266 to blast `"ESP8266_CORE:"` to `255.255.255.255:4211` upon connecting to DHCP.
*   **Error 2A (Bad Credentials):** The ping timed out permanently. Discovered the hardcoded password `timepass` was wrong, preventing the ESP from ever logging into `Bansal-Home` to send the ping.
*   **Error 2B (Band Isolation):** After fixing the password and pressing `RST` to sync timing, the UDP broadcast continued to timeout. *Root Cause:* The Laptop was on a 5GHz band while the ESP8266 hardware is strictly 2.4GHz. The `Bansal-Home` router blocked UDP broadcasts from crossing the VLAN boundary (client isolation).

### 4. Final Successful Architecture (SoftAP)
*   Instead of fighting the home router's firewall and latency, we completely discarded it! We configured the ESP8266 to generate its own private `DRONE_NETWORK` Access Point (`192.168.4.1`). 
*   **Result:** Connecting the laptop directly to the drone yields mathematically zero router-hop latency, ignores all 5GHz conflicts, and allows flawless 10-bit PWM mapping from the Gamepad joystick to the built-in LED in real-time.

## Circuit Diagram Plan
(No external circuits yet - Just ESP8266 connected via generic USB power)
