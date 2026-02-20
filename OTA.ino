// Função para carregar a versão

String LoadCurrentVersion() {

  Serial.println();
  Serial.println("LoadCurrentVersion()");

  preferences.begin("firmware", true);                                 // Apenas leitura
  String _currentVersion = preferences.getString("version", "1.0.0");  // Valor padrão
  preferences.end();

  Serial.println("Current Version: " + String(_currentVersion));

  //delay(1000);
  return _currentVersion;
}

void saveVersion(const String& version) {

  Serial.println();
  Serial.println("saveVersion() " + String(version));

  preferences.begin("firmware", false);  // Escrita habilitada
  preferences.putString("version", version);
  preferences.end();

  Serial.println("New Version Saved: " + String(version));
}

// USE THE FUNCTIONS BELOW FOR PRIVATE REPOS

void checkForUpdate() {
  Serial.println("\ncheckForUpdate()");

  WiFiClientSecure client;
  client.setInsecure();  // Para ignorar certificação SSL/TLS

  HTTPClient http;
  http.begin(client, version_url);

  // Adiciona autenticação
  http.addHeader("Authorization", String("token ") + GITHUB_TOKEN);
  http.addHeader("Cache-Control", "no-cache");

  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    newVersion = http.getString();
    newVersion.trim();
    Serial.println("FW available: " + newVersion);

    if (newVersion > currentVersion) {
      Serial.println("Starting download...");
      performOTA();
    } else {
      Serial.println("No update needed.");
    }
  } else {
    Serial.println("Error checking update: " + String(httpCode));
  }
  fw = false;
  http.end();
}


void performOTA() {
    Serial.println();
    Serial.println("performOTA()");

    WiFiClientSecure client;
    client.setInsecure();  // Ignora SSL

    HTTPClient http;
    http.begin(client, firmware_url);
    http.addHeader("Authorization", String("token ") + GITHUB_TOKEN);

    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {
        
        int contentLength = http.getSize();
        if (contentLength <= 0) {
            Serial.println("Erro: Tamanho do firmware inválido.");
            return;
        }
        Serial.printf("Tamanho do arquivo: %d bytes\n", contentLength);

        WiFiClient* stream = http.getStreamPtr();

        if (!Update.begin(contentLength)) {
            Serial.printf("Erro ao iniciar atualização OTA: %s\n", Update.errorString());
            return;
        }

        size_t written = 0;
        uint8_t progress = 0;
        uint8_t lastProgress = 0;

        Serial.println("Iniciando download...");

        // Animação de Início - Todos os LEDs azuis
        for (int i = 0; i < TOTAL_LEDS; i++) {
            pixels.setPixelColor(i, pixels.Color(0, 0, 255));  // Azul
        }
        pixels.show();

        while (stream->connected() && written < contentLength) {
            uint8_t buff[512];
            size_t size = stream->readBytes(buff, sizeof(buff));

            if (size > 0) {
                size_t bytesWritten = Update.write(buff, size);
                if (bytesWritten != size) {
                    Serial.printf("Erro ao gravar bloco de %d bytes (gravado: %d): %s\n", size, bytesWritten, Update.errorString());
                }
                written += bytesWritten;

                // Atualiza o progresso na consola
                progress = (written * 100) / contentLength;
                if (progress != lastProgress) {
                    Serial.printf("Progresso: %d%% (Bytes escritos: %d)\n", progress, written);
                    lastProgress = progress;

                    // Animação de Progresso - LEDs Verdes Conforme o Progresso
                    int ledsOn = (progress * TOTAL_LEDS) / 100;
                    for (int i = 0; i < TOTAL_LEDS; i++) {
                        if (i < ledsOn) {
                            pixels.setPixelColor(i, pixels.Color(0, 255, 0));  // Verde
                        } else {
                            pixels.setPixelColor(i, pixels.Color(0, 0, 255));  // Azul (ainda não completo)
                        }
                    }
                    pixels.show();
                }
            } else {
                Serial.println("Erro ao ler o fluxo de dados ou fim inesperado.");
                // Animação de Erro - Todos os LEDs Vermelhos
                for (int i = 0; i < TOTAL_LEDS; i++) {
                    pixels.setPixelColor(i, pixels.Color(255, 0, 0));  // Vermelho
                }
                pixels.show();
                break;
            }
        }

        Serial.printf("Bytes escritos: %d/%d\n", written, contentLength);

        if (written == contentLength) {
            Serial.println("Atualização bem-sucedida!");
            if (Update.end()) {
                Serial.println("Guarda nova versão: " + String(newVersion));
                saveVersion(newVersion);
                Serial.println("Reiniciando...");

                // Animação de Sucesso - Todos os LEDs Verdes
                for (int i = 0; i < TOTAL_LEDS; i++) {
                    pixels.setPixelColor(i, pixels.Color(0, 255, 0));  // Verde
                }
                pixels.show();
                delay(2000);
                ESP.restart();
            } else {
                Serial.printf("Erro ao finalizar a atualização: %s\n", Update.errorString());
                // Animação de Erro - Todos os LEDs Vermelhos
                for (int i = 0; i < TOTAL_LEDS; i++) {
                    pixels.setPixelColor(i, pixels.Color(255, 0, 0));  // Vermelho
                }
                pixels.show();
            }
        } else {
            Serial.println("Atualização incompleta.");
            // Animação de Erro - Todos os LEDs Vermelhos
            for (int i = 0; i < TOTAL_LEDS; i++) {
                pixels.setPixelColor(i, pixels.Color(255, 0, 0));  // Vermelho
            }
            pixels.show();
            Update.end();
        }
    } else {
        Serial.printf("Erro ao iniciar OTA. Código HTTP: %d\n", httpCode);
        // Animação de Erro - Todos os LEDs Vermelhos
        for (int i = 0; i < TOTAL_LEDS; i++) {
            pixels.setPixelColor(i, pixels.Color(255, 0, 0));  // Vermelho
        }
        pixels.show();
    }

    http.end();
}
