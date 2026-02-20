

// // // // // // // // // // // // // // // // // // // // // // // //
// OPEN LOCK
// // // // // // // // // // // // // // // // // // // // // // // //
void OpenLock() {
    if (OpenLock_Chrono.hasPassed(250)) {
      if (LockControl < 1) {
        //if (DEBUG) Serial.println("open lock");
        OpenLock_Chrono.restart();
        LockControl++;
        digitalWrite(LOCK_PIN, HIGH);
        return;
      } else {
        //if (DEBUG) Serial.println("close lock");
        OpenLock_Chrono.stop();
        LockControl++;
        digitalWrite(LOCK_PIN, LOW);
        OpenTheLock = false;
        return;
      }
    }
  }
  
  void LockSensor() {
    toogle_state = digitalRead(LOCK_SENSOR);  //LOCK_PIN);
  
    // Se o estado mudou e já passou o tempo de espera
    if (toogle_state != toogle_state_previous && millis() - lastToggleTime > debounceDelay) {
      toogle_state_previous = toogle_state;
      toogle_counter++;
      lastToggleTime = millis();  // Atualiza o tempo da última mudança
  
      //if (DEBUG) Serial.println("Counter : toogle_state");
      //if (DEBUG) Serial.println(String(toogle_counter) + "\t" + String(toogle_state));
  
      desiredLockerIsChanged = true;
  
      if (toogle_state == 1) {
        currentLockerStatus = "unlocked";
        desiredLockerIsChanged = true;
      } else {
        currentLockerStatus = "locked";
        desiredLockerIsChanged = true;
      }
      reportState();
    }

    //
  }