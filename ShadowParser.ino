/**/
void callback(char* topic, byte* payload, unsigned int length) {
  if (DEBUG) Serial.println();
  if (DEBUG) Serial.print("Shadow Callback: ");
  if (DEBUG) Serial.println(topic);

  // Converte o payload em uma string
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  // Verificar se o tópico ou o payload estão vazios
  if (strlen(topic) == 0 || length == 0) {
    if (DEBUG) Serial.println("Erro: tópico ou payload vazio.");
    return;
  }

  /*
  // Verificar se o tópico termina com "/shadow/update/accepted"
  if (String(topic).endsWith("/accepted")) {
    if (DEBUG) Serial.println("update/accepted  -> Do Nothing");
    return;
  }

  if (String(topic).endsWith("/rejected")) {
        if (DEBUG) Serial.println("update/rejected -> Do Nothing");
      return;
  }
  */

  // Exibir o tópico e o payload para depuração
  if (DEBUG) Serial.print("Tópico: ");
  if (DEBUG) Serial.println(topic);
  if (DEBUG) Serial.print("Payload: ");
  if (DEBUG) Serial.println(message);

  if (String(topic).endsWith("update/delta")) 
  {
    if (DEBUG) Serial.println("update/delta process delta");
    processShadow(message);
  } 
  else if (String(topic).endsWith("get/accepted")) 
  {
    if (DEBUG) Serial.println("get/accepted -> process desired");
    processShadow(message);
  }
  else if (String(topic).endsWith("update/accepted")) 
  {
    if (DEBUG) Serial.println("update/accepted -> Do Nothing");
  }
  else if (String(topic).endsWith("update/rejected")) 
  {
    if (DEBUG) Serial.println("update/rejected -> Verifica as permissões ou formato do payload.");
  } 
  else 
  {
    if (DEBUG) Serial.println("Tópico não esperado.");
  }

}

// // // // // // // // // // // // // // // // // // // // // // // //
// PROCESS SHADOW
// // // // // // // // // // // // // // // // // // // // // // // //
void processShadow(String payload) {
  if (DEBUG) Serial.println();
  if (DEBUG) Serial.println("processShadow()");
  if (DEBUG) Serial.println(String(payload));

  StaticJsonDocument<2048> doc;
  DeserializationError error = deserializeJson(doc, payload);

  if (error) {
    if (DEBUG) Serial.println("Erro ao fazer parse do JSON: " + String(error.c_str()));
    return;
  }

  bool stateChanged = false;

  // 1. Update - Verificar se existe "state.desired" e processar alterações solicitadas
  if (doc["state"].containsKey("desired")) {
    JsonObject desired = doc["state"]["desired"];
    if (DEBUG) Serial.println("stateChanged = processState(desired)");
    stateChanged = processState(desired);
  }

  // 2. Delta - Se não existir "desired", processar diretamente "state"
  else if (doc.containsKey("state")) {
    JsonObject delta = doc["state"];
    if (DEBUG) Serial.println("stateChanged = processState(delta)");
    stateChanged = processState(delta);
  }

  // 3. Reportar o estado atualizado, se necessário
  if (stateChanged) {
    if (DEBUG) Serial.println("reportState()");
    reportState();
    delay(500);
  } else {
    if (DEBUG) Serial.println("Nothing Changed. Nothing to process.");
  }
}

// // // // // // // // // // // // // // // // // // // // // // // //
// PROCESS STATE
// // // // // // // // // // // // // // // // // // // // // // // //
bool processState(JsonObject state) {
  if (DEBUG) Serial.println();
  if (DEBUG) Serial.println("processState() " + String(state));

  bool stateChanged = false;

  // estas vars também estão a false no fim do ReportState()
  desiredLockerIsChanged = false;
  desiredPinIsChanged = false;
  //desiredValidFromIsChanged = false;
  desiredValidUntilIsChanged = false;

  // // // // // // // // // // // // // // // // // // // // // // // //
  // LOCKER STATUS
  // // // // // // // // // // // // // // // // // // // // // // // //
   // Verificar e atualizar o estado locker, se necessário
  if (state.containsKey("lockerStatus")) {
    if (DEBUG) Serial.println();
    String desiredLockerStatus = state["lockerStatus"].as<String>();
    
    if (DEBUG) Serial.println("desiredLockerStatus: " + String(desiredLockerStatus) + " - currentLockerStatus: " + String(currentLockerStatus));
    
    if (desiredLockerStatus == "unlocked" && currentLockerStatus == "locked") {
        desiredLockerIsChanged = true;
        OpenTheLock = true; // if true calls OpenLock() in the loop();
        LockControl = 0; // used to manage the lock control
        NFC_Opens_Lock = false;
        //stateChanged = true; // to call the reportState() - not used here - it is called in the LockSensor() function
      }

      //if (DEBUG) Serial.println("currentLockerStatus alterado para: " + String(currentLockerStatus));
    }
    //else
      //if (DEBUG) Serial.println("desiredLockerStatus not changed");
  
  
  /**/

  // // // // // // // // // // // // // // // // // // // // // // // //
  // CODE PIN
  // // // // // // // // // // // // // // // // // // // // // // // //

  // Verificar e atualizar o pincode, se necessário
  if (state.containsKey("code") && !state["code"]["pin"].isNull()) {
    if (DEBUG) Serial.println();
    String desiredPinCode = state["code"]["pin"].as<String>();
    normalMode = false;

    // aqui reportamos o pin porque ele pode já estar guardado nas Preferences
    desiredPinIsChanged = true;
    stateChanged = true;

    if (DEBUG) Serial.println("desiredPinCode: " + desiredPinCode + " - currentPinCode: " + currentPinCode);
    if (desiredPinCode != currentPinCode) {
      currentPinCode = desiredPinCode;
      
      preferences.begin("appSettings", false);
        preferences.putString("currentPin", currentPinCode);
      preferences.end();
      
      if (DEBUG) Serial.println("currentPinCode alterado para: " + currentPinCode);
    }
    else
      if (DEBUG) Serial.println("currentPinCode not changed");
  } else {
    //if (DEBUG) Serial.println("Campo pin não está presente ou é null.");
  }

  // // // // // // // // // // // // // // // // // // // // // // // //
  // CODE VALID UNTIL
  // // // // // // // // // // // // // // // // // // // // // // // //

  if (state.containsKey("code") && !state["code"]["validUntil"].isNull()) {
    if (DEBUG) Serial.println();
    desiredValidUntil = state["code"]["validUntil"].as<String>();

    if (DEBUG) Serial.println("desiredValidUntil: " + desiredValidUntil + " currentValidUntil: " + currentValidUntil);
    
    if (desiredValidUntil != currentValidUntil) { 
      currentValidUntil = desiredValidUntil;

      preferences.begin("appSettings", false);
        preferences.putString("validUntil", currentValidUntil);
      preferences.end();

      desiredValidUntilIsChanged = true;
      stateChanged = true;
      if (DEBUG) Serial.println("currentValidUntil alterado para: " + currentValidUntil);
    }
    else
      if (DEBUG) Serial.println("currentValidUntil not changed");
  } else {
    //if (DEBUG) Serial.println("Campo validUntil não está presente ou é null.");
  }



// // // // // // // // // // // // // // // // // // // // // // // //
// NORMAL MODE
// // // // // // // // // // // // // // // // // // // // // // // //
// Verificar e atualizar o pincode, se necessário
if (state.containsKey("staticCode") && !state["staticCode"]["pin"].isNull()) {
  if (DEBUG) Serial.println();
  String desiredPinCode = state["staticCode"]["pin"].as<String>();
  
  normalMode = true;

  // aqui reportamos o pin porque ele pode já estar guardado nas Preferences
  desiredPinIsChanged = true;
  stateChanged = true;

  if (DEBUG) Serial.println("desiredPinCode: " + desiredPinCode + " - currentPinCode: " + currentPinCode);
  if (desiredPinCode != currentPinCode) {
    currentPinCode = desiredPinCode;
    
    preferences.begin("appSettings", false);
      preferences.putString("currentPin", currentPinCode);
    preferences.end();
    
    if (DEBUG) Serial.println("currentPinCode alterado para: " + currentPinCode);
  }
  else
    if (DEBUG) Serial.println("currentPinCode not changed");
} else {
  //if (DEBUG) Serial.println("Campo pin não está presente ou é null.");
}



// // // // // // // // // // // // // // // // // // // // // // // //
// CODE VALID UNTIL
// // // // // // // // // // // // // // // // // // // // // // // //

if (state.containsKey("staticCode") && !state["staticCode"]["validUntil"].isNull()) {
  if (DEBUG) Serial.println();

  desiredValidUntil = state["staticCode"]["validUntil"].as<String>();

  if (DEBUG) Serial.println("desiredValidUntil: " + desiredValidUntil + " currentValidUntil: " + currentValidUntil);
  
  if (desiredValidUntil != currentValidUntil) { 
    currentValidUntil = desiredValidUntil;

    preferences.begin("appSettings", false);
      preferences.putString("validUntil", currentValidUntil);
    preferences.end();

    desiredValidUntilIsChanged = true;
    stateChanged = true;
    if (DEBUG) Serial.println("currentValidUntil alterado para: " + currentValidUntil);
  }
  else
    if (DEBUG) Serial.println("currentValidUntil not changed");
} else {
  //if (DEBUG) Serial.println("Campo validUntil não está presente ou é null.");
}

  // is true reportState()
  return stateChanged;
}

// // // // // // // // // // // // // // // // // // // // // // // //
// CREATE A REPORT
// // // // // // // // // // // // // // // // // // // // // // // //
unsigned long lastReportTime = 0;

void reportState() {

  /*
  if (millis() - lastReportTime < 1000) {  // Aguarda 1 segundo entre os reportes
    return;
  }
  */

  if (DEBUG) Serial.println();
  if (DEBUG) Serial.println("reportState()");

  //String topic = "$aws/things/" + nodeID + "/shadow/update";
  String topic = "$aws/things/"+String_NodeID+"/shadow/update";

  if (desiredLockerIsChanged) {
    if (DEBUG) Serial.println("desiredLockerIsChanged: " + String(desiredLockerIsChanged));
    if (DEBUG) Serial.println("currentLockerStatus: " + String(currentLockerStatus));
  }
  if (desiredPinIsChanged)
    if (DEBUG) Serial.println("desiredPinIsChanged: " + String(desiredPinIsChanged));
  //if (desiredValidFromIsChanged)
    //if (DEBUG) Serial.println("desiredValidFromIsChanged: " + String(desiredValidFromIsChanged));
  if (desiredValidUntilIsChanged)
    if (DEBUG) Serial.println("desiredValidUntilIsChanged: " + String(desiredValidUntilIsChanged));

  StaticJsonDocument<512> doc;

  //doc["state"]["desired"] = nullptr; // limpa o "desired" ??

  if (desiredLockerIsChanged)
  {

    // here the control comes from AWS
    if (currentLockerStatus == "unlocked" && NFC_Opens_Lock == false) 
    {
      doc["state"]["reported"]["lockerStatus"] = currentLockerStatus;
      if (DEBUG) Serial.println("doc[state][reported][lockerStatus] = "+String(currentLockerStatus));
    }
    // here the control comes from NFC TAG READER
    else if (currentLockerStatus == "unlocked" && NFC_Opens_Lock == true) 
    {
      doc["state"]["desired"]["lockerStatus"] = currentLockerStatus;
      if (DEBUG) Serial.println("doc[state][desired][lockerStatus] = "+String(currentLockerStatus));
    }
    
    if (currentLockerStatus == "locked") 
    {
      doc["state"]["desired"]["lockerStatus"] = currentLockerStatus;
      doc["state"]["reported"]["lockerStatus"] = currentLockerStatus;
      if (DEBUG) Serial.println("doc[state][desired][lockerStatus] = "+String(currentLockerStatus));
    }
    
  }
  if (desiredPinIsChanged)
  {
    if (!normalMode)
      doc["state"]["reported"]["code"]["pin"] = currentPinCode;
    else
      doc["state"]["reported"]["staticCode"]["pin"] = currentPinCode;
  }
  //if (desiredValidFromIsChanged)
    //doc["state"]["reported"]["code"]["validFrom"] = currentValidFrom;
  if (desiredValidUntilIsChanged)
  {
    if (!normalMode)
      doc["state"]["reported"]["code"]["validUntil"] = currentValidUntil;
    else
      doc["state"]["reported"]["staticCode"]["validUntil"] = currentValidUntil;
  }

  // garantir que o report não vai vazio
  if (doc["state"]["reported"].size() == 0 && doc["state"]["desired"].size() == 0) {
    if (DEBUG) Serial.println("reported.size = " + String ( doc["state"]["reported"].size()));
    if (DEBUG) Serial.println("desired.size = " + String ( doc["state"]["desired"].size()));
    if (DEBUG) Serial.println("Report is empty");
    return;
  }

  String payload;
  serializeJson(doc, payload);

  client.publish(topic.c_str(), payload.c_str());

  if (DEBUG) Serial.println("Shadow Report on topic: " + topic);
  if (DEBUG) Serial.println("Shadow Report Payload: " + payload);

  lastReportTime = millis();

  // estas vars também estão a false no inicio do ProcessShadow()
  desiredLockerIsChanged = false;
  desiredPinIsChanged = false;
  //desiredValidFromIsChanged = false;
  desiredValidUntilIsChanged = false;
}