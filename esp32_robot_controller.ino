#include <WiFi.h>

// WiFi Credentials
const char* ssid = "Airtel_anur_0309";
const char* password = "air78474";

// Setup a TCP server
WiFiServer server(80);

// Motor control pins
const int motorPin1 = 12;
const int motorPin2 = 14;
const int motorPin3 = 26;
const int motorPin4 = 27;

// Onboard LED pin
const int ledPin = 2;  // Built-in LED (GPIO 2)

void blinkLED() {
  digitalWrite(ledPin, HIGH);
  delay(150);  // short blink
  digitalWrite(ledPin, LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(motorPin3, OUTPUT);
  pinMode(motorPin4, OUTPUT);
  pinMode(ledPin, OUTPUT);

  // Stop motors initially
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, LOW);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client connected");
    if (client.connected()) {
      if (client.available()) {
        char command = client.read();
        Serial.print("Command received: ");
        Serial.println(command);

        blinkLED();  // 👈 Blink for every valid command

        if (command == '1') {
          // Motor ON / FORWARD
          digitalWrite(motorPin1, HIGH);
          digitalWrite(motorPin2, LOW);
          digitalWrite(motorPin3, HIGH);
          digitalWrite(motorPin4, LOW);
        } 
        else if (command == '0') {
          // Motor OFF
          digitalWrite(motorPin1, LOW);
          digitalWrite(motorPin2, LOW);
          digitalWrite(motorPin3, LOW);
          digitalWrite(motorPin4, LOW);
        }
        else if (command == '2') {
          // Turn LEFT
          digitalWrite(motorPin1, LOW);
          digitalWrite(motorPin2, HIGH);
          digitalWrite(motorPin3, HIGH);
          digitalWrite(motorPin4, LOW);
        }
        else if (command == '3') {
          // Turn RIGHT
          digitalWrite(motorPin1, HIGH);
          digitalWrite(motorPin2, LOW);
          digitalWrite(motorPin3, LOW);
          digitalWrite(motorPin4, HIGH);
        }
        else if (command == '5') {
          // Move BACKWARD
          digitalWrite(motorPin1, LOW);
          digitalWrite(motorPin2, HIGH);
          digitalWrite(motorPin3, LOW);
          digitalWrite(motorPin4, HIGH);
        }
      }
    }
    client.stop();
    Serial.println("Client disconnected");
  }
}
