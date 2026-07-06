/*
 * ESP32 Maze Runner Robot
 * Board: ESP32 DevKit V1
 * Motor Driver: TB6612FNG
 * Control: Wi-Fi Web Server + Ultrasonic
 * Author: Karthik S
 */

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "MazeRunner";
const char* password = "12345678";

WebServer server(80);

// TB6612FNG Motor Pins
#define AIN1 26
#define AIN2 27
#define PWMA 25

#define BIN1 14
#define BIN2 12
#define PWMB 13

#define STBY 33

// Ultrasonic Sensor
#define TRIG 5
#define ECHO 18

int speedValue = 180;

// ---------- Motor Functions ----------
void stopRobot() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);

  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
}

void forward() {
  digitalWrite(STBY, HIGH);

  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);

  analogWrite(PWMA, speedValue);
  analogWrite(PWMB, speedValue);
}

void backward() {

  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);

  analogWrite(PWMA, speedValue);
  analogWrite(PWMB, speedValue);
}

void left() {

  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);

  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);

  analogWrite(PWMA, speedValue);
  analogWrite(PWMB, speedValue);
}

void right() {

  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);

  analogWrite(PWMA, speedValue);
  analogWrite(PWMB, speedValue);
}
// ---------- Ultrasonic ----------
long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);
  long distance = duration * 0.034 / 2;

  return distance;
}

// ---------- Web Page ----------
String webpage =
"<html><head><title>ESP32 Maze Runner</title></head><body>"
"<h2>ESP32 Maze Runner Robot</h2>"
"<a href=\"/forward\"><button>Forward</button></a><br><br>"
"<a href=\"/backward\"><button>Backward</button></a><br><br>"
"<a href=\"/left\"><button>Left</button></a>"
"<a href=\"/right\"><button>Right</button></a><br><br>"
"<a href=\"/stop\"><button>Stop</button></a>"
"</body></html>";

// ---------- Setup ----------
void setup() {

  Serial.begin(115200);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  digitalWrite(STBY, HIGH);

  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.print("Access Point IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html", webpage);
  });

  server.on("/forward", []() {
    forward();
    server.send(200, "text/html", webpage);
  });

  server.on("/backward", []() {
    backward();
    server.send(200, "text/html", webpage);
  });

  server.on("/left", []() {
    left();
    server.send(200, "text/html", webpage);
  });

  server.on("/right", []() {
    right();
    server.send(200, "text/html", webpage);
  });

  server.on("/stop", []() {
    stopRobot();
    server.send(200, "text/html", webpage);
  });

  server.begin();

  Serial.println("Maze Runner Ready");
}

// ---------- Loop ----------
void loop() {

  server.handleClient();

  long distance = getDistance();

  if (distance > 0 && distance < 20) {
    stopRobot();
  }
}