
// // // // // // // // // // // // // // // // // // // // // // // //
// PRINT DATE TIME
// // // // // // // // // // // // // // // // // // // // // // // //
void SimulateClock()
{
    // Atualiza a hora baseada em millis()
    time_t simulatedTime = getSimulatedTime();

    // Converte para formato legível
    struct tm timeinfo;
    gmtime_r(&simulatedTime, &timeinfo);

    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &timeinfo);

    currentDate = buffer;

    // Imprimir a hora simulada para depuração
    //if (DEBUG) Serial.println("Hora simulada atual: " + String(currentDate));

    // Remover milissegundos e 'Z' do formato ISO na data de validade
    String sanitizedDate = currentValidUntil;
    int dotIndex = sanitizedDate.indexOf('.');
    if (dotIndex != -1) {
        sanitizedDate = sanitizedDate.substring(0, dotIndex);
    }

    //if (DEBUG) Serial.println("Data de validade (sanitizada): " + sanitizedDate);

    // Conversão da string currentValidUntil para time_t
    struct tm validUntil_tm;
    if (strptime(sanitizedDate.c_str(), "%Y-%m-%dT%H:%M:%S", &validUntil_tm) == NULL) {
      if (DEBUG) Serial.println("Erro ao converter data de validade!");
      if (DEBUG) Serial.println("String recebida: " + sanitizedDate);
      if (DEBUG) Serial.println("Formato esperado: %Y-%m-%dT%H:%M:%S");
        period_is_valid = false;
        return;
    }

    // Converte a struct tm para time_t para comparação
    time_t validUntil = mktime(&validUntil_tm);

    // Imprimir o valor convertido para verificação
    //if (DEBUG) Serial.println("Epoch de validade: " + String(validUntil));

    // Formatar a data convertida para verificação
    char validUntilStr[30];
    strftime(validUntilStr, sizeof(validUntilStr), "%Y-%m-%dT%H:%M:%S", &validUntil_tm);
    //if (DEBUG) Serial.println("Data de validade convertida: " + String(validUntilStr));

    // Verificação de validade do período
    if (currentPinCode != "null" && simulatedTime < validUntil) {
        period_is_valid = true;
        //if (DEBUG) Serial.println("Período válido.");
    } else {
        period_is_valid = false;
        //if (DEBUG) Serial.println("Período inválido ou PIN não definido.");
    }
}



// Função para sincronizar com o NTP
void syncWithNTP() {
  struct tm timeinfo;

  Serial.println("Sincronizando com NTP...");

  // Espera até conseguir obter a hora
  int tentativas = 5;
  while (!getLocalTime(&timeinfo) && tentativas > 0) {
    Serial.println("Aguardando resposta do NTP...");
    delay(1000);  // Espera 1 segundo antes de tentar novamente
    tentativas--;
  }

  // Se ainda falhou após várias tentativas, aborta
  if (tentativas == 0) {
    Serial.println("Falha ao obter hora do NTP");
    return;
  }

  // Hora válida obtida
  currentEpoch = time(nullptr);  // Obtém o timestamp Unix atual
  lastSyncMillis = millis();
  lastNtpSync = millis();

  // Formatar a hora para visualização
  char buffer[30];
  strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S.000Z", &timeinfo);

  currentDate = buffer;

  Serial.println("Hora NTP sincronizada: " + String(currentDate));
  Serial.println("Epoch time: " + String(currentEpoch));
}

// Função para simular o relógio baseado em millis()
time_t getSimulatedTime() {
  return currentEpoch + ((millis() - lastSyncMillis) / 1000);  // Calcula o tempo atualizado
}


String isoToNumeric(String isoDate) {
    Serial.println();
    Serial.println("isoToNumeric()");
    String numericDate = isoDate.substring(0, 4) +  // Ano
                         isoDate.substring(5, 7) +  // Mês
                         isoDate.substring(8, 10) + // Dia
                         isoDate.substring(11, 13) + // Hora
                         isoDate.substring(14, 16) + // Minuto
                         isoDate.substring(17, 19); // Segundo
    return numericDate;
}
