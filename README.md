# Parking Slot Availability Checking System using OTA

My BTech mini project at Vidya Academy of Science and Technology, Thrissur (University of Calicut), April 2017.

## What it is about

In a big car park, drivers waste time driving down every lane looking for a free space. This system shows which slots are free before the driver goes in.

- An **ultrasonic sensor** in each parking slot detects if a car is there.
- An **IR sensor** at the entrance detects cars coming in.
- The slot status is sent to the web, so the driver can check which slots are free and go straight to one.

## Code

- `firmware/parking_slot_ota.ino` is the Arduino code for the ESP8266 (NodeMCU) board.

How the code works:
- The ESP8266 joins the WiFi network and runs a small web server on port 80.
- Two HC-SR04 ultrasonic sensors (pins D0/D1 and D2/D3) measure the distance in slots 1 and 2. If the distance is more than 10 cm, the slot is shown as "Available" in green. Otherwise it is shown as "NOT" in red.
- The page shows a table of the slots and the number of free slots, and refreshes itself every 5 seconds.

The code is copied from the appendix of the report. I only fixed things that would stop it compiling: curly quotes changed to straight quotes and one `printin` changed to `println`. Put your own WiFi name and password in the `ssid` and `password` lines before uploading it from the Arduino IDE.

## Report

- `BTech_Parking_Slot_OTA_Mini_Project_2017.pdf` is the full project report.

## Author

Vijeesh Kakkadan. [Portfolio](https://vijeesh-kakkadan.github.io) | [LinkedIn](https://www.linkedin.com/in/vijeeshkakkadan)
