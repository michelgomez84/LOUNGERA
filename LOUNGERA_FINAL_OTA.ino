// // // // // // // // // // // // // // // // // // // // // // // //

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * 

OTA

Generate bin file
Update .txt file with new version
Commit and push to github

On the webapp click "Check for Updates"

*/

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * 

Include an image on the HTML Page
Use Arduino 1819 + LittleFS plugin


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * 

TROUBLESHOOTING:

1.
There's no AWS message incomming
No callback , nothing

this is easily detected when in the end of setup(), on the serial console
you will only see:
GetShadowPending true
shadow get -> {}

normally, after shadow get -> {}
you should see the topics being received and processed

If you are uploading with library PubSubClient freshly installed
locate Arduino/libraries/PubSubClient.h and change the buffer to 1024
line 26 - #define MQTT_MAX_PACKET_SIZE 1024

COMPILING ISSUES

1.
Compiler error:
undefined reference to `mbedtls_md5_starts'
Open WebAuthentication.cpp
rename instance of `mbedtls_md5_starts` to `mbedtls_md5_starts_ret`, it should fix the problem.
https://esp32.com/viewtopic.php?t=29305

2.
ESP continouslly restarts

2.1
Check GPIO, if the pin is instantiated on PinMode and there isn'n any 
physical pin it will conflict with ESP core

2.2
Check Libraries conflicts and Boards Version

// Boards Manager
//esp32 by Espressif - 2.0.17

// AsyncTCP @ 3.2.14 by ESP32ASync ?
#include <ESPAsyncWebServer.h>  //3.1.0 // lacamara
#include <PubSubClient.h>  // 2.8.0 by Nick 0'Leary
#include <ArduinoJson.h>        // 6.21.5 Benoit Blanchon
#include <Adafruit_NeoPixel.h>  // 1.12.3
#include <Chrono.h>  //1.2.0

/////////////
BATTERY
max voltage: 8.14V 4095.00
min voltage: 5.14V 2758.30


* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include <HardwareSerial.h>
#include "SoftwareSerial.h"  // https://github.com/plerup/espsoftwareserial

#include <Chrono.h>  //1.2.0

/*
// ESP32C3
#define RX2 6
#define TX2 7
#define RX1 18
#define TX1 19

#define TOTAL_LEDS 4
#define NEOPIXEL_PIN 1

#define BATT1 0

#define LOCK_SENSOR 3
#define LOCK_PIN 10
/**/

/**/
// ESP32DEV

// Atom Serial
#define RX1 21
#define TX1 22

// Nano Serial
#define RX2 16
#define TX2 17

#define TOTAL_LEDS 7
#define NEOPIXEL_PIN 25

#define BATT1 34
#define BATT2 39

#define LOCK_PIN 32
#define LOCK_SENSOR 33

#define NANOPOWER_PIN 15

/**/
EspSoftwareSerial::UART swSer1;

bool DEBUG = false;
bool nanonfc;

// Boards Manager
//esp32 by Espressif - 2.0.17

// AsyncTCP @ 3.2.14 by Me-No-Dev

#include <WiFi.h>
#include <ESPAsyncWebServer.h>  //3.1.0
#include <AsyncTCP.h>
AsyncWebServer server(80);

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Update.h>

// locate Arduino/libraries/PubSubClient.h and change the buffer to 1024

#include <PubSubClient.h>  // 2.8.0 by Nick 0'Leary
#define MQTT_MAX_PACKET_SIZE 1024
#include <ArduinoJson.h>        // 6.21.5 Benoit Blanchon
#include <Adafruit_NeoPixel.h>  // 1.12.3
#include "secret.h"
#include "time.h"

#include "LittleFS.h"


// // // // // // // // // // // // // // // // // // // // // // // //
// PREFERENCES
// // // // // // // // // // // // // // // // // // // // // // // //

#include <Preferences.h>
Preferences preferences;

// // // // // // // // // // // // // // // // // // // // // // // //
// OTA
// // // // // // // // // // // // // // // // // // // // // // // //

String currentVersion, newVersion;

bool fw = false;
Chrono LEDS_OTA_Chrono;
bool ledsota;

// // // // // // // // // // // // // // // // // // // // // // // //
// ARDUINO NANNO POWER CONTROL
// // // // // // // // // // // // // // // // // // // // // // // //

Chrono ArduinoNanoPower_Chrono;
int NanoPowerDuration = 5000;
int NanoPowerState = 1;

// // // // // // // // // // // // // // // // // // // // // // // //
// PROTOTYPE HW
// // // // // // // // // // // // // // // // // // // // // // // //

/**/
// // // // // // // // // // // // // // // // // // // // // // // //
// ADAFRUIT NEOPIXEL
// // // // // // // // // // // // // // // // // // // // // // // //

Adafruit_NeoPixel pixels(TOTAL_LEDS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);
bool period_is_valid = false;
bool period_is_valid_previous = true;

Chrono LedsFeedback_Chrono;
bool LedsFeedback_state = false;  // aceso apagado
bool GiveLedsFeedback = false;
int LedsFeedback_counter = 0;
int LedsFeedbackBlinkTimes;
int LedsFeedback_Pulse;
bool LedsFeedback_sequence;
int CurrentLed;
int LedsBrightness = 10;

/**/
// // // // // // // // // // // // // // // // // // // // // // // //
// AWS SHADOW
// // // // // // // // // // // // // // // // // // // // // // // //

// normal mode true - kiosk mode
// normal mode false
bool normalMode;

// atraso aleatório no envio do GET
bool GetShadowPending, GetShadowReady = false;
unsigned long GetShadow_DelayDuration;

Chrono GetShadow_chrono;

Chrono WhileReconnectWIFI_chrono;
Chrono RetryWIFIConnection_chrono;

bool WIFIConnectionSuccess = false;
int connection_counter;



// // // // // // // // // // // // // // // // // // // // // // // //
// NTP
// // // // // // // // // // // // // // // // // // // // // // // //

// Configuração do servidor NTP
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 0;  // Ajustar para o teu fuso horário
const int daylightOffset_sec = 3600;

// Variáveis para controle do tempo
time_t currentEpoch = 0;                     // Guarda a última hora válida do NTP
unsigned long lastSyncMillis = 0;            // Guarda millis() na última sincronização
unsigned long lastNtpSync = 0;               // Tempo em millis() da última sincronização
const unsigned long syncInterval = 3600000;  // 1 hora em millis (3600 segundos)

Chrono InternalClockUpdate_Chrono;
Chrono GetNTP_Chrono;

// Variaveis Data Hora
String syncCurrentDate;
String currentDate;
String desiredValidUntil;
String desiredValidFrom;
String currentValidUntil;
//String currentValidFrom;

// // // // // // // // // // // // // // // // // // // // // // // //
// AWS
// // // // // // // // // // // // // // // // // // // // // // // //

// timer and timeout to recconnect to aws
unsigned long lastReconnectAttempt = 0;
const unsigned long reconnectInterval = 5000;

// // // // // // // // // // // // // // // // // // // // // // // //
// ID
// // // // // // // // // // // // // // // // // // // // // // // //

// Node ID - Shadow Thing
String String_NodeID;
String NodeID_Last3Digits;

// // // // // // // // // // // // // // // // // // // // // // // //
// CHAIR HW - BATTERY, LOCK, ETC
// // // // // // // // // // // // // // // // // // // // // // // //

// Battery Level
Chrono ReadBatt1_Chrono;
Chrono Batt1_LOG_Chrono; // REMOVE 

const int MaxBatteryReadings = 10;  // Número de leituras a fazer para calcular a média
int current_BaterryCounter = 0;
float TotalBatt_1_Readings, TotalBatt_2_Readings;
float battery_1_Voltage, battery_2_Voltage;
int previousBattery_1_Level = 100; 
int previousBattery_2_Level = 100;          // Armazena o último nível de bateria reportado
float battery_1_Percent, battery_2_Percent;
const int triggerLevels[] = { 10, 5, 1 };  // Níveis de trigger
int lastSent_Bat_1_Level = -1;
int lastSent_Bat_2_Level = -1;

// // // // // // // // // // // // // // // // // // // // // // // //
// LOCK PIN
// // // // // // // // // // // // // // // // // // // // // // // //

// Locker Pin Variables
Chrono OpenLock_Chrono;

String currentLockerStatus;
String desiredPinCode, currentPinCode;

char receivedPin[5];
int receivedPin_reference; // just to show on webapp, nothing else
uint8_t indexSerial = 0;
uint8_t LockControl = 0;
bool OpenTheLock = false;
bool NFC_Opens_Lock = false;

// variaveis de confirmação de mudança de valores
bool desiredLockerIsChanged = false;
bool desiredPinIsChanged = false;
bool desiredValidFromIsChanged = false;
bool desiredValidUntilIsChanged = false;

int toogle_state;
int toogle_state_previous = 1;
int toogle_counter;
unsigned long lastToggleTime = 0;          // Guarda o tempo do último evento
const unsigned long debounceDelay = 1000;  // Espera 2 segundos antes de permitir nova mudança
String currentDrawerState;

Chrono NFC_Atom_Chrono;
bool NFC_Atom_Ready = true;
bool NFC_Atom_Complete = false; 

int tags_inside_drawer;

// // // // // // // // // // // // // // // // // // // // // // // //
// SETUP
// // // // // // // // // // // // // // // // // // // // // // // //
void setup() {
  Serial.begin(115200);
  if (DEBUG) Serial.println("le setup");

  if (DEBUG) Serial.println("Bluetooth Disable");
  //btStop();

  // GPIO
  pinMode(LOCK_SENSOR, INPUT_PULLUP);
  pinMode(LOCK_PIN, OUTPUT);
  pinMode(NANOPOWER_PIN, OUTPUT);
  //digitalWrite(NANOPOWER_PIN, HIGH);

  pixels.begin();
  LedsSetupAnimation();

  // Get Chip ID
  GetChipID();
  delay(1000);

  // Preferences
  LoadPreferences();
  delay(1000);

  // Inicia AP
  AP_Start();
  delay(1000);

  // Inicia Web Server
  if (!LittleFS.begin(true)) {
    Serial.println("Erro ao montar o LittleFS!");
    return;
  }
  ListLittleFSFiles();
  WebInterface_Start();
  delay(1000);

  // NFC / RFID
  // ATOM - checks Pin validation
  Serial1.begin(9600, SERIAL_8N1, RX1, TX1);
  OpenLock_Chrono.stop();
  // Arduino Nano
  swSer1.begin(9600, EspSoftwareSerial::SWSERIAL_8N1, RX2, TX2, false, 256);

  // Connect to WIFI Router
  WhileReconnectWIFI_chrono.restart();
  ConnectWIFI();
  delay(1000);

  // NTP
  if (WIFIConnectionSuccess) {
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    syncWithNTP();
  }

  // Connect to AWS
  if (WIFIConnectionSuccess)
    ConnectAWS();

  LockSensor();

  // // // // // // // // // // //
  // VERSION CONTROL

  currentVersion = LoadCurrentVersion();
  Serial.println("FW currentVersion: "+String(currentVersion));
  delay(100);

  delay(1000);
}

// // // // // // // // // // // // // // // // // // // // // // // //
// LOOP
// // // // // // // // // // // // // // // // // // // // // // // //
void loop() {
  client.loop();  // Processa mensagens MQTT

  // Verifica a ligação ao AWS IoT e tenta religar se necessário
  if (!client.connected() && WIFIConnectionSuccess == true) {
    if (millis() - lastReconnectAttempt >= reconnectInterval) {
      lastReconnectAttempt = millis();
      if (DEBUG) Serial.println(client.state());
      ConnectAWS();
    }
    return;  // Sai do loop enquanto tenta a ligação
  }

  // if !WIFIConnectionSuccess try every 5 minutes
  if (WIFIConnectionSuccess == false && RetryWIFIConnection_chrono.hasPassed(300000)) {
    RetryWIFIConnection_chrono.restart();
    WhileReconnectWIFI_chrono.restart();
    ConnectWIFI();
  }

  Leds_Update();

  if (GiveLedsFeedback)
    LedsFeedback(LedsFeedback_Pulse, LedsFeedback_Pulse, LedsFeedbackBlinkTimes);

  SerialConsole();

  // Checks for Serial Comm
  if (NFC_Atom_Chrono.hasPassed(2500)) {
    NFC_Atom_Chrono.stop();
    NFC_Atom_Complete = false;
    NFC_Atom_Ready = true;
  }

  if (NFC_Atom_Ready)
    NFCReader_Serial();

  if (OpenTheLock)
    OpenLock();

  LockSensor();

  // // // // // // // // low priority tasks

  // Se passaram 3600 segundos (~1 hora), faz nova sincronização NTP
  if (GetNTP_Chrono.hasPassed(syncInterval)) {
    GetNTP_Chrono.restart();
    syncWithNTP();
  }

  if (InternalClockUpdate_Chrono.hasPassed(1000)) {
    InternalClockUpdate_Chrono.restart();
    SimulateClock();
  }

  // Get Shadow com atraso aleatório
  if (GetShadowPending || GetShadowReady)
    GetShadow();

  // 10 minutos = 10 × 60 × 1000 = 600000 ms
  if (ReadBatt1_Chrono.hasPassed(600000)) {
    ReadBatt1_Chrono.restart();
    ReadBattery_Voltage();
  }


  /**/
  if (ArduinoNanoPower_Chrono.hasPassed(NanoPowerDuration))
  {
    if (NanoPowerState == 1)
    {
      NanoPowerDuration = 5000; // time to be on
      NanoPowerState = 2;
      digitalWrite(NANOPOWER_PIN, HIGH);
      //Serial.println("HIGH");
    }
    else
    {
      NanoPowerDuration = 5000; // time to be off
      NanoPowerState = 1;
      digitalWrite(NANOPOWER_PIN, LOW);
      //Serial.println("LOW");
    }

    //Serial.println("NanoPowerState: "+String(NanoPowerState));
    ArduinoNanoPower_Chrono.restart();
  }
  /**/

  // REMOVE 
  /*if (Batt1_LOG_Chrono.hasPassed(3600000))
  {
    Batt1_LOG_Chrono.restart();
    Batt1_LOG();
  }*/

  if (fw) 
    checkForUpdate();

}

// REMOVE 
/*
void Batt1_LOG()
{
  Serial.println();
  Serial.println("Batt1_LOG()");
  Serial.print(currentDate);
  Serial.print(" - Battery Voltage: ");
  Serial.print(battery_1_Voltage);
  Serial.print(" - Battery Percent: ");
  Serial.print(battery_1_Percent);

  String topic = "$aws/things/" + String_NodeID + "/shadow/update";
  StaticJsonDocument<512> doc;
  doc["state"]["reported"]["battery_1_Voltage"] = battery_1_Voltage;
  doc["state"]["reported"]["battery_1_Percent"] = battery_1_Percent;
  doc["state"]["reported"]["currentDate"] = currentDate;
  String payload;
  serializeJson(doc, payload);
  client.publish(topic.c_str(), payload.c_str());
}
  */

// // // // // // // // // // // // // // // // // // // // // // // //
// PREFERENCES
// // // // // // // // // // // // // // // // // // // // // // // //
void LoadPreferences() {
  if (DEBUG) Serial.println();
  if (DEBUG) Serial.println("LoadPreferences()");

  LedsLoadFuncions(1);

  preferences.begin("appSettings", true);
  STA_ssid = preferences.getString("ssidname", "jackthemaker");
  STA_password = preferences.getString("passw", "WIFI_JTM_2020#");
  currentValidUntil = preferences.getString("validUntil", "20000000000001");
  currentPinCode = preferences.getString("currentPin", "1");
  nanonfc = preferences.getInt("nanonfc", 1);
  LedsBrightness = preferences.getInt("leds", 10);
  DEBUG = preferences.getInt("debug", 0);
  currentVersion = preferences.getString("version", "1.0.0");
      
  //normalMode = preferences.getInt("mode", false);
  
  preferences.end();

  if (DEBUG) Serial.println("Preferences Stored Data:");
  if (DEBUG) Serial.println("STA_ssid: " + String(STA_ssid));
  if (DEBUG) Serial.println("STA_password: " + String(STA_password));
  if (DEBUG) Serial.println("currentValidUntil: " + String(currentValidUntil));
  if (DEBUG) Serial.println("currentPinCode: " + String(currentPinCode));
  if (DEBUG) Serial.println("nanonfc: " + String(nanonfc));
  //if (DEBUG) Serial.println("normalMode: " + String(normalMode));

  if (DEBUG) Serial.println();
}
