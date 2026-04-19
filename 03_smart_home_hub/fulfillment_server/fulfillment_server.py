from flask import Flask, request, jsonify
import paho.mqtt.client as mqtt
import json

app = Flask(__name__)

# MQTT Setup
MQTT_BROKER = "127.0.0.1" # Local Mosquitto on Laptop
mqtt_client = mqtt.Client()
mqtt_client.connect(MQTT_BROKER, 1883, 60)
mqtt_client.loop_start()

@app.route('/fulfillment', methods=['POST'])
def fulfillment():
    req = request.get_json()
    intent = req['inputs'][0]['intent']
    
    # Google Assistant Phase 1: SYNC
    # Tells Google what devices exist
    if intent == 'action.devices.SYNC':
        return jsonify({
            "requestId": req["requestId"],
            "payload": {
                "agentUserId": "user123",
                "devices": [{
                    "id": "esp8266_led",
                    "type": "action.devices.types.SWITCH",
                    "traits": ["action.devices.traits.OnOff"],
                    "name": {"name": "ESP Board"},
                    "willReportState": False
                }]
            }
        })
        
    # Google Assistant Phase 2: EXECUTE
    # Handles "Turn ON" or "Turn OFF" voice commands
    elif intent == 'action.devices.EXECUTE':
        command = req['inputs'][0]['payload']['commands'][0]['execution'][0]
        cmd_name = command['command']
        
        # Bridge the Internet JSON payload down to local Mosquitto MQTT for the ESP8266!
        payload = json.dumps({
            "command": cmd_name,
            "params": command['params']
        })
        mqtt_client.publish('google_home/led_control', payload)
        
        return jsonify({
            "requestId": req["requestId"],
            "payload": {
                "commands": [{
                    "ids": ["esp8266_led"],
                    "status": "SUCCESS",
                    "states": {"on": command['params']['on'], "online": True}
                }]
            }
        })
        
    return jsonify({"error": "Intent not supported"})

if __name__ == '__main__':
    print("Google Home Fulfillment Cloud Server running on Port 3000...")
    app.run(host='0.0.0.0', port=3000)
