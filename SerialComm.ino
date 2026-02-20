
// // // // // // // // // // // // // // // // // // // // // // // //
// SERIAL
// // // // // // // // // // // // // // // // // // // // // // // //
void SerialConsole() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');  // Lê a linha completa até ENTER
    command.trim();                                 // Remove espaços extras

    if (command == "debug 1") {
      DEBUG = 1;
      if (DEBUG) Serial.println("Debug Enabled");
      preferences.begin("appSettings", false);
      preferences.putInt("debug", DEBUG);
      preferences.end();
    } else if (command == "debug 0") {
      DEBUG = 0;
      if (DEBUG) Serial.println("Debug Disabled");
      preferences.begin("appSettings", false);
      preferences.putInt("debug", DEBUG);
      preferences.end();
    }

    else if (command == "fw") {
      if (fw == false)
        fw = true;
      Serial.println("Check FW");
    }

    else if (command == "asknano") {
      if (DEBUG) Serial.println("Ask NANO how many tags");
      if (DEBUG) swSer1.println("1111"); 
    }

    else if (command == "period") {
      Serial.println();
      Serial.println("Period: "+String(period_is_valid));
    }

    else if (command == "pincode") {
      Serial.println();
      Serial.println("Pin Code: "+String(currentPinCode));
    }

    else if (command == "nanonfc 1") {
      nanonfc = 1;
      preferences.begin("appSettings", false);
      preferences.putInt("nanonfc", nanonfc);
      preferences.end();
      if (DEBUG) Serial.println("NANO NFC COUNTER Enabled");
    } else if (command == "nanonfc 0") {
      nanonfc = 0;
      preferences.begin("appSettings", false);
      preferences.putInt("nanonfc", nanonfc);
      preferences.end();
      if (DEBUG) Serial.println("NANO NFC COUNTER Disabled");
    }

    else if (command == "unlock") {  // open lock
      if (DEBUG) Serial.println();
      if (DEBUG) Serial.println("unlock from Serial");
      OpenTheLock = true;  // if true calls OpenLock() in the loop();
      LockControl = 0;     // used to manage the lock control
    }

    else if (command.startsWith("wifiname ")) {   // Comando para guardar SSID
      String wifiID = command.substring(9);       // Obtém o valor após "wifiID "
      preferences.begin("appSettings", false);    // Inicia Preferences na namespace "wifi"
      preferences.putString("ssidname", wifiID);  // Guarda o SSID
      preferences.end();
      if (DEBUG) Serial.println("WiFi SSID saved: " + wifiID);
    }

    else if (command.startsWith("wifipass ")) {  // Comando para guardar Password
      String wifiPass = command.substring(9);    // Obtém o valor após "wifiPass "
      preferences.begin("appSettings", false);
      preferences.putString("passw", wifiPass);
      preferences.end();
      if (DEBUG) Serial.println("WiFi Password saved: " + wifiPass);

    } else if (command == "showwifi") {  // Comando para mostrar credenciais guardadas
      preferences.begin("wifi", true);   // Abre em modo leitura
      String storedSSID = preferences.getString("ssid", "Not set");
      String storedPass = preferences.getString("password", "Not set");
      preferences.end();
      if (DEBUG) Serial.println("Stored WiFi Credentials:");
      if (DEBUG) Serial.println("SSID: " + storedSSID);
      if (DEBUG) Serial.println("Password: " + storedPass);

    } 

    /*else if (command.startsWith("leds ")) {
      command.trim();
      String ledsbright = command.substring(5);    // Obtém o valor após "leds "
      int ledsValue = ledsbright.toInt(); // converte para int
      preferences.begin("appSettings", false);
      preferences.putInt("leds", ledsValue);
      preferences.end();
      delay(10);
      LedsBrightness = ledsValue;
      Leds_Update_Single();
      if (DEBUG) Serial.println("ledsbright saved: " + ledsValue);
    }*/

    
    else if (command == "battery") {
      ReadBattery_Voltage();
    }

    else if (command == "restart") {
      ESP.restart();
    }

    else if (command == "get") {
      if (client.connected()) {
        if (DEBUG) Serial.println("Conectado ao broker MQTT.");
      } else {
        if (DEBUG) Serial.println("Falha na conexão MQTT.");
      }
      String topic = "$aws/things/" + String_NodeID + "/shadow/get";
      client.publish(topic.c_str(), "{}");
    }

    else if (command == "memory") {
      if (DEBUG) Serial.printf("RAM livre: %d bytes\n", esp_get_free_heap_size());
      if (DEBUG) Serial.printf("Menor heap disponível: %d bytes\n", esp_get_minimum_free_heap_size());
      if (DEBUG) Serial.printf("Heap 8-bit disponível: %d bytes\n", heap_caps_get_free_size(MALLOC_CAP_8BIT));
    }

    else {
      if (DEBUG) Serial.println();
      if (DEBUG) Serial.println("Invalid command - use:");
      //if (DEBUG) Serial.println("'debug 1' or 'debug 0'");
      if (DEBUG) Serial.println("'wifiname <SSID>' to set WiFi SSID");
      if (DEBUG) Serial.println("'wifipass <PASSWORD>' to set WiFi Password");
      if (DEBUG) Serial.println("'showwifi' to display stored credentials");
      if (DEBUG) Serial.println("'restart' restarts ESP");
      if (DEBUG) Serial.println("'get' checks AWS connections and publish to shadow/get");
      if (DEBUG) Serial.println("'memory' reports memory");
      if (DEBUG) Serial.println("'unlock' unlocks the lock");
      if (DEBUG) Serial.println("'nanonfc 1 or 0' enables/disables nano nfc serial reader");
      if (DEBUG) Serial.println("'asknano' ask nano how many tags");
    }
  }
}

// // // // // // // // // // // // // // // // // // // // // // // //
// Serial NFC READER
// // // // // // // // // // // // // // // // // // // // // // // //

String data_previous;

void NFCReader_Serial() {

  // Read from NANO if flag is true
  if (nanonfc)
    if (swSer1.available()) {
      String data = swSer1.readStringUntil('\n');  // Lê até encontrar '\n'
      data.trim();  // Remove espaços ou caracteres extras

      if (DEBUG) Serial.print("Numero de Tags detectadas: ");
      if (DEBUG) Serial.println(data);

      // Verifica se o número é 0, 1 ou 2
      if (data == "0" || data == "1" || data == "2") {
        
        // envia apenas se for diferente
        if (data != data_previous)
        {
          data_previous = data;
          tags_inside_drawer = data.toInt();

          // Envia o dado para o MQTT, se for válido
          String topic = "$aws/things/" + String_NodeID + "/shadow/update";
          StaticJsonDocument<512> doc;
          doc["state"]["reported"]["wristbandStatus"] = data;

          String payload;
          serializeJson(doc, payload);

          if (client.publish(topic.c_str(), payload.c_str())) {
              if (DEBUG) Serial.println("Wristband Status sent to MQTT");
          }

        }
      } else {
          // Se o valor não for 0, 1 ou 2, envia o erro para o Arduino repetir
          if (DEBUG) Serial.println("ERRO: Dados inválidos, enviando pedido de repetição ao Arduino...");
          swSer1.println("1111");  // Envia um caracter de erro (0xFF)
      }
  }

  // Read from ATOM
  static char receivedPin[5];  // 4 bytes + terminador
  static uint8_t index = 0;

  if (Serial1.available()) {
    
    char c = Serial1.read();

    if (c == 0xFF) {          // Verifica se é o marcador de fim
      receivedPin[4] = '\0';  // Adiciona o terminador
      if (DEBUG) Serial.print("PIN Recebido do ATOM: ");
      if (DEBUG) Serial.println(receivedPin);  // Mostrar os dados corretamente
      
      receivedPin_reference = atoi(receivedPin);
      
      if (!NFC_Atom_Complete) {
        NFC_Atom_Complete = true;

        if (strcmp(receivedPin, currentPinCode.c_str()) == 0) {
          if (DEBUG) Serial.println("PIN OK!");

          if (DEBUG) Serial.println("currentDate: " + String(currentDate));
          //if (DEBUG) Serial.println("currentValidFrom: " + String(currentValidFrom));
          if (DEBUG) Serial.println("currentValidUntil: " + String(currentValidUntil));

          if (period_is_valid) {
            if (DEBUG) Serial.println("Period is Valid - open lock");
            OpenLock_Chrono.restart();
            OpenTheLock = true;
            LockControl = 0;
            NFC_Opens_Lock = true;
            GiveLedsFeedback = true;
            LedsFeedback_sequence = true;
            LedsFeedbackBlinkTimes = 10;
            LedsFeedback_Pulse = 100;
          } else {
            if (DEBUG) Serial.println("Period NOT Valid");
            LedsFeedback_Chrono.restart();
            GiveLedsFeedback = true;
            LedsFeedbackBlinkTimes = 10;
            LedsFeedback_Pulse = 50;
            LedsFeedback_sequence = false;
          }

        } else {
          if (DEBUG) Serial.println("PIN WRONG");
          if (DEBUG) Serial.println("THE RIGHT PIN IS: " + currentPinCode);
          LedsFeedback_Chrono.restart();
          GiveLedsFeedback = true;
          LedsFeedbackBlinkTimes = 8;
          LedsFeedback_Pulse = 100;
          LedsFeedback_sequence = false;
        }

        // ⚠️ Bloqueia novas leituras por 2.5 segundos
        NFC_Atom_Ready = false;
        NFC_Atom_Chrono.restart();
      }

      // Limpa buffer para a próxima leitura
      index = 0;
      memset(receivedPin, 0, sizeof(receivedPin));

    } else {
      // Agora apenas guarda os bytes sem aplicar XOR
      receivedPin[index++] = c;

      // Garante que o índice não ultrapassa o tamanho do buffer
      if (index >= 4) index = 0;
    }
  }
}
