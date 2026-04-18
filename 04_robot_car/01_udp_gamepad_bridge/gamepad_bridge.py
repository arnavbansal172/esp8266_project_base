import pygame
import socket
import time
import json
import sys
import socket
import time
# The Drone generates its own network now, so the IP is permanently fixed!
UDP_IP = "192.168.4.1"
UDP_PORT = 4210

print("Initializing UDP Flight socket...")
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

print("Initializing Pygame Joystick Module...")
pygame.init()
pygame.joystick.init()

# Check if controller is connected
if pygame.joystick.get_count() == 0:
    print("Error: No joystick/gamepad found! Please plug in the 2.4GHz USB receiver.")
    sys.exit(1)

# Initialize the first gamepad
js = pygame.joystick.Joystick(0)
js.init()
print(f"Detected Gamepad: {js.get_name()}")

def transmit_state(state):
    """Sends control state as JSON to ESP8266"""
    payload = json.dumps(state).encode('utf-8')
    try:
        sock.sendto(payload, (UDP_IP, UDP_PORT))
    except Exception as e:
        print(f"UDP Error: {e}")

try:
    print("\nStarting Control Loop. Press Ctrl+C to stop.")
    while True:
        # Pump event queue to update joystick values
        pygame.event.pump()
        
        # Read Axis (0 and 1 usually Left Stick X/Y, 2 and 3 Right Stick, varies by controller)
        # Normalizing to -100 to 100 for easy understanding
        axis_x = int(js.get_axis(0) * 100) 
        axis_y = int(js.get_axis(1) * -100) # Inverted Y-axis usually
        
        # Read a button (e.g., button 0 usually 'A' or 'X')
        btn_a = js.get_button(0)
        
        state = {
            "x": axis_x,
            "y": axis_y,
            "btn_a": btn_a
        }
        
        # Give the user visual feedback in the terminal!
        sys.stdout.write(f"\rSending to {UDP_IP} -> X: {axis_x:4} | Y: {axis_y:4} | Button A: {btn_a}")
        sys.stdout.flush()
        
        # Send approx 20 times a second
        transmit_state(state)
        time.sleep(0.05)

except KeyboardInterrupt:
    print("\nExiting Control Loop...")
finally:
    pygame.quit()
    sock.close()
