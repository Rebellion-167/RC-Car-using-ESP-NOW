// Including the necessary libraries
#include <esp_now.h>
#include <WiFi.h>

// Defining the pins for motor control
#define IN1 19
#define IN2 21
#define IN3 22
#define IN4 23

// Structure to receive data
typedef struct command {
  char ch;
} command;

// Declaring an object of the struct
command myCommand;

// Callback function that will be executed
// when data is received
void onDataRecv(const uint8_t *mac_addr, const uint8_t *incomingData, int len) {
  memcpy(&myCommand, incomingData, sizeof(myCommand));
  if(myCommand.ch == 'S')
    stopMotors();
  else if(myCommand.ch == 'F')
    moveForward();
  else if(myCommand.ch == 'B')
    moveBackwards();
  else if(myCommand.ch == 'L')
    turnLeft();
  else if(myCommand.ch == 'R')
    turnRight();
}

void setup() {
  // Initializing the Serial Monitor
  Serial.begin(115200);

  // Declaring the pin modes for motor
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Initially stopping the motors
  stopMotors();
  // Setting device as a WiFi station
  WiFi.mode(WIFI_STA);

  // Initializing ESP-NOW
  if(esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    ESP.restart();
    delay(2000);
  }

  esp_now_register_recv_cb(esp_now_recv_cb_t(onDataRecv));
}

void loop() {
  // put your main code here, to run repeatedly:
}

// Function to stop the motors
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Function to move the car forward
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Function to move the car backwards
void moveBackwards() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Function to turn the car right
void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Function to turn the car left
void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}