
// // // // // // // // // // // // // // // // // // // // // // // //
// BATT READING
// // // // // // // // // // // // // // // // // // // // // // // //

int bat1_voltage, bat2_voltage;

#define NUM_READINGS 10

int battery1Readings[NUM_READINGS];  // Buffer para bateria 1
int battery2Readings[NUM_READINGS];  // Buffer para bateria 2
int readIndex = 0;  // Índice atual no buffer
int total1 = 0;     // Soma dos valores no buffer da bateria 1
int total2 = 0;     // Soma dos valores no buffer da bateria 2


void ReadBattery_Voltage() {
    Serial.println("ReadBattery_Voltage()");

    // Ler a tensão das baterias
    int bat1_voltage = analogRead(BATT1);
    int bat2_voltage = analogRead(BATT2);

    // Remover a leitura antiga do total
    total1 -= battery1Readings[readIndex];
    total2 -= battery2Readings[readIndex];

    // Guardar a nova leitura no buffer
    battery1Readings[readIndex] = bat1_voltage;
    battery2Readings[readIndex] = bat2_voltage;

    // Adicionar a nova leitura ao total
    total1 += bat1_voltage;
    total2 += bat2_voltage;

    // Calcular a média
    battery_1_Voltage = total1 / NUM_READINGS;
    battery_2_Voltage = total2 / NUM_READINGS;

    // Avançar o índice, com wrap-around
    readIndex = (readIndex + 1) % NUM_READINGS;

    // Converter ADC para percentagem
    battery_1_Percent = map(battery_1_Voltage, 2758, 4095, 0, 100);
    battery_2_Percent = map(battery_2_Voltage, 2758, 4095, 0, 100);

    battery_1_Percent = constrain(battery_1_Percent, 0, 100);
    battery_2_Percent = constrain(battery_2_Percent, 0, 100);

    if (DEBUG) {
        Serial.println("Battery 1 Voltage: " + String(battery_1_Voltage) + " - Battery 1 Percent: " + String(battery_1_Percent));
        Serial.println("Battery 2 Voltage: " + String(battery_2_Voltage) + " - Battery 2 Percent: " + String(battery_2_Percent));
    }

    // Função para verificar e enviar MQTT se a bateria atingir nível de trigger
    CheckAndSendBatteryLevel(1, battery_1_Percent, previousBattery_1_Level, lastSent_Bat_1_Level);
    CheckAndSendBatteryLevel(2, battery_2_Percent, previousBattery_2_Level, lastSent_Bat_2_Level);

}


// Função para verificar os níveis de trigger e enviar MQTT
// Atualiza a função para usar int em vez de float
void CheckAndSendBatteryLevel(int batteryNumber, int batteryPercent, int &previousBatteryLevel, int &lastSentBatteryLevel) {
    for (int i = 0; i < sizeof(triggerLevels) / sizeof(triggerLevels[0]); i++) {
        if (batteryPercent <= triggerLevels[i] && previousBatteryLevel > triggerLevels[i]) {
            if (lastSentBatteryLevel != triggerLevels[i]) {  // Evita repetição

                if (DEBUG) {
                    Serial.print("Trigger at ");
                    Serial.print(triggerLevels[i]);
                    Serial.print("% battery ");
                    Serial.print("Battery ");
                    Serial.println(batteryNumber);
                }

                // Enviar para MQTT
                String topic = "$aws/things/" + String_NodeID + "/shadow/update";
                StaticJsonDocument<512> doc;
                if (batteryNumber == 1)
                    doc["state"]["reported"]["batteryLevel"] = triggerLevels[i];
                else if (batteryNumber == 2)
                    doc["state"]["reported"]["phoneChargerBatteryLevel"] = triggerLevels[i];

                String payload;
                serializeJson(doc, payload);

                if (client.publish(topic.c_str(), payload.c_str())) {
                    if (DEBUG) Serial.println("Battery " + String(batteryNumber) + " Reading sent to MQTT");
                    lastSentBatteryLevel = triggerLevels[i];
                } else {
                    if (DEBUG) Serial.println("Failed to send Battery " + String(batteryNumber) + " MQTT message!");
                }
            }
        }
    }
    previousBatteryLevel = batteryPercent;
}
