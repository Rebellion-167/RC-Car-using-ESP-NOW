// Including the necessary libraries
#include <WiFi.h>
#include <esp_now.h>

// Defining pins for sending command
const int BTN_FWD = 19;
const int BTN_BKD = 21;
const int BTN_LFT = 22;
const int BTN_RGT = 23;

// Receiver MAC Address
uint8_t receiverAddress[6] = {0xc0, 0xcd, 0xd6, 0x85, 0xee, 0xb0};

// Defining structure to send the command
typedef struct command {
  char ch;
} command;

// Creating an object of the structure
command myCommand;

esp_now_peer_info_t peerInfo;

// Callback function when data is sent
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Command : ");
  Serial.println(myCommand.ch);
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Failure");
}

void setup() {
  // Initializing Serial Monitor
  Serial.begin(115200);

  // Setting the buttons as input pins
  pinMode(BTN_FWD, INPUT_PULLUP);
  pinMode(BTN_BKD, INPUT_PULLUP);
  pinMode(BTN_LFT, INPUT_PULLUP);
  pinMode(BTN_RGT, INPUT_PULLUP);

  // Setting device as a WiFi Station
  WiFi.mode(WIFI_STA);

  // Initializing ESP-NOW
  if(esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP_NOW");
    ESP.restart();
    delay(5000);
  }

  // Calling the callback function to get the status of data sent
  esp_now_register_send_cb(esp_now_send_cb_t(onDataSent));

  // Registering peer
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  // Adding peer
  if(esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    ESP.restart();
    delay(2000);
  }
}

void loop() {
  static char lastCommand = 'S';
  char currentCommand = 'S';

  if(!digitalRead(BTN_FWD)) currentCommand = 'F';
  else if(!digitalRead(BTN_BKD)) currentCommand = 'B';
  else if(!digitalRead(BTN_LFT)) currentCommand = 'L';
  else if(!digitalRead(BTN_RGT)) currentCommand = 'R';

  // Sending only if the current command is different
  if(currentCommand != lastCommand) {
    myCommand.ch = currentCommand;

    esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&myCommand, sizeof(myCommand));

    if(result == ESP_OK) {
      Serial.println("Successfully sent!");
      lastCommand = currentCommand;
    }
    else
      Serial.println("Error Sending!");

  }
  delay(30);
}
