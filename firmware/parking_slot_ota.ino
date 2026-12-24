// Parking Slot Availability Checking System using OTA
// BTech mini project, Vidya Academy of Science and Technology, 2017
// ESP8266 (NodeMCU) web server with two HC-SR04 ultrasonic sensors.
// Code taken from the appendix of the project report.

#include <ESP8266WiFi.h>
const char* ssid = "wifi name";
const char* password = "passsword";

int const trigPin = D0;
int const echoPin = D1;
int const trigPin1 = D2;
int const echoPin1 = D3;

WiFiServer server(80);
int duration, distance, duration1, distance1;
int count = 1;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  server.begin();
  Serial.println("Web server running. Waiting for the ESP IP...");
  delay(1000);
  Serial.println(WiFi.localIP());
}

void loop() {

  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client");
    boolean blank_line = true;
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        if (c == '\n' && blank_line) {
          client.println("<!DOCTYPE html>");

          // Read slot 1 sensor
          digitalWrite(trigPin, HIGH);
          delay(1);
          digitalWrite(trigPin, LOW);
          duration = pulseIn(echoPin, HIGH);
          distance = (duration / 2) / 29.1;
          delay(60);

          // Read slot 2 sensor
          digitalWrite(trigPin1, HIGH);
          delay(1);
          digitalWrite(trigPin1, LOW);
          duration1 = pulseIn(echoPin1, HIGH);
          distance1 = (duration1 / 2) / 29.1;
          delay(60);
          count = 1;

          client.println("<html>");
          client.println("<head>");
          client.println("<title>Deathstroke</title>");
          client.println("</head>");
          client.println("<h1 style=fontfamily:Sansserif;color:black;fontsize:35px;text-align:center; CAR PARKING MONITORING SYSTEM</h1>");
          client.println("<body style=background-color:salmon;>");
          client.println("<p style=font-family:Sans-serif;color:white;fontsize:20px;text-align:center;> Car Parking Details... </p>");
          client.println("</body>");
          client.println("<br><br><br><br>");
          client.println("<center>");
          //client.println("<table font-family:Times NewRoman text-align: center font-size: 40px;>");
          // client.println("<table border=5px cellspacing=10 style=width:30%; height:60px;>");
          client.println("<table border=3 cellpadding=15 cellspacing=12 text-align: center font-size:40px;>");
          client.println("<tr style=backgroundcolor:blueviolet;height:30px;width:65%;font-family:Sans-serif;color:white; >");
          client.println("<th>Slots</th>");
          client.println("<th>Status</th>");
          client.println("</tr>");

          // Slot 1
          client.println("<tr style=backgroundcolor:white;height:30px;width:65%;font-family:Sans - serif;color:black;>");
          client.println("<td>Slot-1</td>");
          if (distance > 10) {
            client.println("<td style=backgroundcolor:green;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            client.println("Available");
            count = count + 1;
          }
          else {
            client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            client.println("NOT");
            count = count - 1;
          }
          client.println("</td>");
          client.println("</tr>");

          // Slot 2
          client.println("<tr style=backgroundcolor:white;height:30px;width:65%;font-family:Sans - serif;color:black>");
          client.println("<td>Slot-2</td>");
          if (distance1 > 10) {
            client.println("<td style=backgroundcolor:green;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            client.println("Available");
            count = count + 1;
          }
          else {
            client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            client.println("NOT");
            count = count - 1;
          }
          client.println("</td>");
          client.println("</tr>");

          // Slots 3 and 4 (no sensor in this code, always shown as NOT)
          client.println("<tr style=backgroundcolor:white;height:30px;width:65%;font-family:Sans - serif;color:black>");
          client.println("<td>Slot-3</td>");
          client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
          client.println("NOT");
          client.println("</td>");
          client.println("</tr>");
          client.println("<tr style=backgroundcolor:white;height:30px;width:65%;font-family:Sans- serif;color:black>");
          client.println("<td>Slot-4</td>");
          client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
          client.println("NOT");
          client.println("</td>");
          client.println("</tr>");

          // Remaining free slots
          client.println("<tr style=backgroundcolor:white;height:30px;width:65%;font-family:Sans- serif;color:black>");
          client.println("<td>Remaining</td>");
          if (count >= 3) {
            client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            count = count - 1;
            client.println(count);
          }
          else if (count <= 0) {
            client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            count = count + 1;
            client.println(count);
          }
          else {
            client.println("<td style=backgroundcolor:red;height:30px;width:65%;font-family:Sans- serif;color:white;>");
            client.println(count);
          }

          client.println("</td>");
          client.println("</tr>");
          client.println("</center>");
          client.println("</table>");
          client.println("</body>");
          client.println("<meta http-equiv=\"refresh\" content=\"5\">");

          break;
        }
        if (c == '\n') {
          blank_line = true;
        }
        else if (c != '\r') {
          blank_line = false;
        }
      }
    }
    delay(1);
    client.stop();
    Serial.println("Client disconnected.");
  }
}
