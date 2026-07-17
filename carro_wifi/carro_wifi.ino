#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "VIVOFIBRA-WIFI6-DC61";
const char* password = "UT4rZJDpRxmwgUr";

WebServer server(80);

const int rightWheelPin = 18;
const int leftWheelPin = 19;

void turnOn(int pin) {
  digitalWrite(pin, HIGH);
}

void turnOff(int pin) {
  digitalWrite(pin, LOW);
}

void handleLeft() {
  turnOn(leftWheelPin);
  server.send(200, "text/plain", "LEFT ON");
}

void handleRight() {
  turnOn(rightWheelPin);
  server.send(200, "text/plain", "RIGHT ON");
}

void handleForward() {
  turnOn(leftWheelPin);
  turnOn(rightWheelPin);
  server.send(200, "text/plain", "FORWARD");
}

void stop(){
  turnOff(leftWheelPin);
  turnOff(rightWheelPin);
}

void setup() {
  Serial.begin(115200);

  pinMode(rightWheelPin, OUTPUT);
  pinMode(leftWheelPin, OUTPUT);
  digitalWrite(rightWheelPin, LOW);
  digitalWrite(leftWheelPin, LOW);

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());


  server.on("/left", []() {
  handleLeft();
});

server.on("/right", []() {
  handleRight();
});

server.on("/forward", []() {
  handleForward();
});

server.on("/stop", []() {
  stop();
  server.send(200, "text/plain", "STOPPED");
});

  server.begin();

  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}