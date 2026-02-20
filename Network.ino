
int wificounter, wifistatecounter;

void ConnectWIFI() {
  Serial.println();
  Serial.println("ConnectWIFI()");
  Serial.println("STA_ssid: "+String(STA_ssid));
  Serial.println("STA_password: "+String(STA_password));

  LedsLoadFuncions(5);

  WiFi.begin(STA_ssid.c_str(), STA_password.c_str());
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    if (WIFIConnectionSuccess == false && WhileReconnectWIFI_chrono.hasPassed(30000))
    {
      WIFIConnectionSuccess = false;
      WhileReconnectWIFI_chrono.stop();
      Serial.println("WIFI Connection Failed...");
      Serial.println("Will try again in 5 minutes.");
      return;
    }
  }

  Serial.println("\nWi-Fi Connecting");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  WIFIConnectionSuccess = true;
  delay(1000);
}

// // // // // // // // // // // // // // // // // // // // // // // //
// GET CHIP ID
// // // // // // // // // // // // // // // // // // // // // // // //
void GetChipID() {
  Serial.println();
  Serial.println("GetChipID()");

  LedsLoadFuncions(0);

  // Buffer para armazenar o endereço MAC (6 bytes)
  uint8_t MAC[6];

  // Ler o endereço MAC da interface SoftAP
  esp_read_mac(MAC, ESP_MAC_WIFI_SOFTAP);

  // Exibir o MAC Address lido
  Serial.print("MAC Address (SoftAP): ");
  Serial.printf("%02X:%02X:%02X:%02X:%02X:%02X\n", MAC[0], MAC[1], MAC[2], MAC[3], MAC[4], MAC[5]);

  // Calcular o NodeID usando os últimos 4 bytes (Big Endian)
  uint32_t nodeID = (MAC[2] << 24) | (MAC[3] << 16) | (MAC[4] << 8) | MAC[5];

  String_NodeID = String(nodeID);

  // Exibir o NodeID
  Serial.print("NodeID: ");
  Serial.println(String_NodeID);

  NodeID_Last3Digits = String_NodeID.substring(String_NodeID.length() - 3);

  Serial.print("NodeID_Last3Digits: ");
  Serial.println(NodeID_Last3Digits);

  AP_ssid = String(AP_ssid) + "_" + String(NodeID_Last3Digits);

  Serial.print("AP_ssid: ");
  Serial.println(AP_ssid);
}



// // // // // // // // // // // // // // // // // // // // // // // //
// ACCESS POINT START
// // // // // // // // // // // // // // // // // // // // // // // //
void AP_Start() {
  if (DEBUG) Serial.println();
  if (DEBUG) Serial.println("AP_Start()");

  LedsLoadFuncions(2);

  bool apStarted = WiFi.softAP(AP_ssid.c_str(), AP_password.c_str());
  if (apStarted) {
      if (DEBUG) Serial.println("Access Point Credentials:");
      if (DEBUG) Serial.println("AP_ssid: "+String(AP_ssid));
      if (DEBUG) Serial.println("AP_password: "+String(AP_password));
      if (DEBUG) Serial.print("IP Address: ");
      if (DEBUG) Serial.println(WiFi.softAPIP());
      if (DEBUG) Serial.println();
  } else {
      if (DEBUG) Serial.println("Erro ao iniciar o Access Point.");
  }

}