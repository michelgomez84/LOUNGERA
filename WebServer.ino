// Página HTML com formulários para configuração Wi-Fi

const char html_page[] PROGMEM = R"rawliteral(
    <!DOCTYPE html>
    <html lang="pt">
    <head>
        <meta charset="UTF-8">
        <meta name="viewport" content="width=device-width, initial-scale=1.0">
        <title>Configuração Wi-Fi</title>
        <style>
            body {
                font-family: Arial, sans-serif;
                background-color: #f4f4f4;
                text-align: center;
                margin: 0;
                padding: 0;
            }
            h1 {
                color: #333;
            }
            p {
                color: #555;
            }
            form {
                background: white;
                padding: 20px;
                margin: 20px auto;
                width: 80%;
                max-width: 400px;
                border-radius: 10px;
                box-shadow: 0 0 10px rgba(0, 0, 0, 0.1);
            }
            input[type="text"], input[type="password"], input[type="number"] {
                width: 100%;
                padding: 10px;
                margin: 10px 0;
                border: 1px solid #ddd;
                border-radius: 5px;
            }
            input[type="submit"] {
                background: #28a745;
                color: white;
                border: none;
                padding: 10px;
                width: 100%;
                cursor: pointer;
                border-radius: 5px;
            }
            input[type="submit"]:hover {
                background: #218838;
            }
            img {
                width: 80%;
                height: auto;
                margin: 20px 0;
            }
        </style>
    </head>
    <body>
    
        <img src="/logo.png" alt="Logo">  <!-- Logo carregado do SPIFFS -->
    
        <h1>WIFI Setup</h1>
        <p>Enter Your WiFi Router Credentials to connect to the Internet</p>
        <form action="/setWiFiConfig" method="GET">
            <label for="ssidname">SSID:</label>
            <input type="text" id="ssidname" name="ssidname" value="%SSIDNAME%">
            <br><br>
            <label for="passw">Password:</label>
            <input type="password" id="passw" name="passw" value="%PASSW%" minlength="8" maxlength="20" required>
            <br><br>
            <input type="submit" value="Save">
        </form>
    
        <h1>LEDs Brightness</h1>
        <p>Use a value between 0 and 255</p>
        <form action="/setLedbrightness">
            <label for="ledBrightness">Ledbrightness :</label>
            <input type="number" id="ledBrightness" name="ledBrightness" value="%LEDBRIGHTNESS%">
            <input type="submit" value="Save">
        </form>
    
        <h1>Open Lock</h1>
        <p>Click the button to open the lock</p>
        <form action="/setOpenLock">
            <input type="submit" value="Open Lock">
        </form>
    
        <h1>Device Information:</h1>
        <p><strong>ID:</strong> %ID%</p>
        <strong>Pin Code:</strong> %PINCODE%<br>
        <strong>Period valid until:</strong> %PERIODUNTIL%<br>
        <strong>Period is valid:</strong> %PERIOD%<br>
    
        <h1>PIN on Tag:</h1>
        <p><strong>Last Pin on RFID Tag:</strong> %READPIN%</p>
    
        <h1>Battery Status:</h1>
        <strong>Battery 1 Voltage:</strong> %BATT1V% V<br>
        <strong>Battery 1 Percent:</strong> %BATT1% %<br>
        <strong>Battery 2 Voltage:</strong> %BATT2V% V<br>
        <strong>Battery 2 Percent:</strong> %BATT2% %<br>
    
        <h1>Tags Inside the Drawer:</h1>
        <p>%NUMTAGS%</p>
    
        <h1>Current Version:</h1>
        <p>%VERSION%</p>
        <br>
        Click the button to check for new version<br>
        This action might take a few minutes, depending on the internet connection
        <br>
        <form action="/CheckFW">
            <input type="submit" value="Check FW">
        </form>
    
    </body>
    </html>
    )rawliteral";
    

// Função para inicializar o servidor web
void WebInterface_Start() {
    if (DEBUG) Serial.println();
    if (DEBUG) Serial.println("WebInterface_Start()");

    LedsLoadFuncions(4);
    
    // Página principal "/"
    server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
        String htmlContent = html_page;
        htmlContent.replace("%SSIDNAME%", STA_ssid);
        htmlContent.replace("%PASSW%", STA_password);
        htmlContent.replace("%LEDBRIGHTNESS%", String(LedsBrightness));
        htmlContent.replace("%OPENLOCK%", String(LockControl));

        htmlContent.replace("%ID%", String_NodeID);
        htmlContent.replace("%PERIODUNTIL%", String(currentValidUntil));
        htmlContent.replace("%PERIOD%", String(period_is_valid));
        htmlContent.replace("%PINCODE%", String(currentPinCode));

        htmlContent.replace("%BATT1V%", String(battery_1_Voltage));
        htmlContent.replace("%BATT1%", String(battery_1_Percent));
        htmlContent.replace("%BATT2V%", String(battery_2_Voltage));
        htmlContent.replace("%BATT2%", String(battery_2_Percent));

        htmlContent.replace("%NUMTAGS%", String(tags_inside_drawer));
        htmlContent.replace("%READPIN%", String(receivedPin_reference));

        htmlContent.replace("%VERSION%", String(currentVersion));

        request->send(200, "text/html", htmlContent);
    });

    server.on("/setWiFiConfig", HTTP_GET, [](AsyncWebServerRequest* request) {

        // Verifica se os parâmetros existem; caso contrário, redireciona para a página principal.
        if (!request->hasParam("ssidname") || !request->hasParam("passw")) {
            request->redirect("/");
            return;  // Encerra o callback para evitar ações adicionais.
        }

        // Obtém os valores enviados pelo formulário.
        String ssidParam = request->getParam("ssidname")->value();
        String passwParam = request->getParam("passw")->value();

        // Valida a senha: se a senha tiver menos de 8 caracteres, envia uma resposta de erro.
        if (passwParam.length() < 8) {
            request->send(400, "text/html", "<h1>Erro: Password muito curta! (mínimo 8 caracteres)</h1>");
            return;
        }

        // Atualiza as variáveis globais com os novos valores.
        STA_ssid = ssidParam;
        STA_password = passwParam;

        if (DEBUG) {
            if (DEBUG) Serial.println("Nova configuração Wi-Fi recebida:");
            if (DEBUG) Serial.print("SSID: ");
            if (DEBUG) Serial.println(STA_ssid);
            if (DEBUG) Serial.print("Password: ");
            if (DEBUG) Serial.println(STA_password);
        }

        // Salva as configurações na memória utilizando a biblioteca Preferences.
        preferences.begin("appSettings", false);
        preferences.putString("ssidname", STA_ssid);
        preferences.putString("passw", STA_password);
        preferences.end();

        if (DEBUG) Serial.println("Wifi Settings Saved. Rebooting..");

        // Envia a resposta de sucesso ao cliente.
        request->send(200, "text/html", "<h1>Wifi Settings Saved. Rebooting..</h1>");

        // Após enviar a resposta, aguarda 2 segundos para que o usuário veja a mensagem
        // e então reinicia o ESP32.
        delay(2000);
        ESP.restart();
        
    });

    /**/
    server.on("/setLedbrightness", HTTP_GET, [](AsyncWebServerRequest* request) {
        if (request->hasParam("ledBrightness")) {
            LedsBrightness = request->getParam("ledBrightness")->value().toInt();
            Serial.println("Ledbrightness Value: " + String(LedsBrightness));

            preferences.begin("appSettings", false);
            preferences.putInt("leds", LedsBrightness);
            preferences.end();

            delay(10);
            Leds_Update_Single();

            if (DEBUG) Serial.println("LedsBrightness Saved to: "+String(LedsBrightness));
        }
        request->redirect("/");
    });
    /**/

    server.on("/setOpenLock", HTTP_GET, [](AsyncWebServerRequest* request) {
        // Quando o botão for pressionado, isso será acionado
        Serial.println("Unlock from webapp");
        OpenTheLock = true;  // Altere o estado para indicar que o lock deve ser aberto
        LockControl = 0;     // Reinicie o controle de lock após acionar
    
        delay(10);  // Pode ser ajustado ou removido dependendo do seu código
    
        // Redireciona para a página principal (ou outra página de sua escolha)
        request->redirect("/");
    });

    server.on("/refresh", HTTP_GET, [](AsyncWebServerRequest* request) {
        refreshPage(request);
    });

    server.on("/CheckFW", HTTP_GET, [](AsyncWebServerRequest* request) {
        // Quando o botão for pressionado, isso será acionado
        Serial.println("Check FW");
        fw = true;       
        
        // Redireciona para a página principal (ou outra página de sua escolha)
        request->redirect("/");
    });

    server.on("/refresh", HTTP_GET, [](AsyncWebServerRequest* request) {
        refreshPage(request);
    });

    // Servir a imagem logo.png usando LittleFS
    server.on("/logo.png", HTTP_GET, [](AsyncWebServerRequest* request) {
        request->send(LittleFS, "/logo.png", "image/png");
    });

    server.begin();
}


void refreshPage(AsyncWebServerRequest* request) {
    request->redirect("/");
    if (DEBUG) Serial.println("Página redirecionada para a principal!");
}

void RefreshWebAPP() {
    WiFiClient client;
    HTTPClient http;
    String url = "http://" + WiFi.localIP().toString() + "/refresh";
    http.begin(client, url);
    int httpResponseCode = http.GET();
    if (DEBUG) Serial.println("Refresh chamado, código de resposta: " + String(httpResponseCode));
    http.end();
}


void ListLittleFSFiles()
{
    Serial.println("Ficheiros no LittleFS:");
    File root = LittleFS.open("/");
    File file = root.openNextFile();
    while (file) {
        Serial.print("Nome: ");
        Serial.println(file.name());
        file = root.openNextFile();
    }
}
