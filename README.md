# DIWIS: Dhaka Integrated Waste Intelligence System

An IoT system for city waste collection in Dhaka. Smart transfer stations report how full they are and warn about methane, collection trucks are watched for fuel theft, and routes are planned around real traffic.

Built for CSE 3204 (Digital System Design Lab) at Bangladesh University, supervised by Akash Kumar Pal. Team FrionX: Md Shahriar Rifat (first author), Anas Haq, Saidur Rahman Shishir and Fuad Joarder.

## What it does

- **Fill level:** HC-SR04 ultrasonic sensors measure waste height at each Secondary Transfer Station to about ±0.5 cm.
- **Gas safety:** MQ-2 sensors raise an alert when methane passes 300 ppm, with a response under 2 seconds.
- **Wet and dry sorting:** a moisture sensor separates wet from dry waste with about 85% accuracy.
- **Fuel Guardian:** an ultrasonic level sensor in each truck's tank flags a drop of more than 5% within 10 seconds as theft, with a buzzer and SMS alert.
- **Route planning:** Dijkstra's shortest path over transfer stations, weighted with Google Maps traffic, cut route distance by 12 to 18% and travel time by 15 to 25% in the study.

## In this repository

| Path | What it is |
|---|---|
| `firmware/fill_level_monitor/` | Arduino Nano sketch for the level-sensing prototype: HC-SR04 reading, percentage on a 128×64 SSD1306 OLED, and an alarm when the container is nearly full or empty |
| `docs/DIWIS-report.pdf` | Full project paper: design, hardware, experiments, cost and impact analysis |

## Running the level monitor

Wiring: HC-SR04 trig to D9, echo to D10; OLED SDA to A4, SCL to A5; buzzer or LED to A3.

1. Install the **Adafruit SSD1306** and **Adafruit GFX** libraries in the Arduino IDE.
2. Set `TANK_DEPTH` and `FULL_GAP` in the sketch to match your container, in centimetres.
3. Upload to an Arduino Nano or Uno and open the Serial Monitor at 9600 baud if the display stays blank.
