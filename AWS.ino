// Conect Wi-Fi
void ConnectAWS() {

  LedsLoadFuncions(6);
  
  // Configurar certificados
  net.setCACert(ca_cert);
  net.setCertificate(client_cert);
  net.setPrivateKey(private_key);

  // Configurar o servidor MQTT
  client.setServer(aws_endpoint, aws_port);
  client.setCallback(callback);

  // Tentar conectar ao AWS IoT
  reconnect();
}

/**/
void reconnect() {
  while (!client.connected()) {
    Serial.print("AWS IoT Connecting ...");
    // Conectar ao AWS IoT
    if (client.connect(String_NodeID.c_str())) {
      Serial.println("AWS IoT Connected Successfull!");

      GetShadowPending = true;
      GetShadowReady = true;

      delay(1000);

      // SUBSCRIBE TOPICS
      String shadow_subscription_topics[5] = {
        "$aws/things/" + String_NodeID + "/shadow/get/accepted",
        "$aws/things/" + String_NodeID + "/shadow/get/rejected",
        "$aws/things/" + String_NodeID + "/shadow/update/accepted",
        "$aws/things/" + String_NodeID + "/shadow/update/rejected",
        "$aws/things/" + String_NodeID + "/shadow/update/delta"
      };

      
      for (int i = 0; i < 5; i++) {
        if (client.subscribe(shadow_subscription_topics[i].c_str())) {
          Serial.println("Subscribed to: " + shadow_subscription_topics[i]);
          delay(500);  // Pequeno delay para garantir que a subscrição é processada
        } else {
          Serial.println("Failed to subscribe to: " + shadow_subscription_topics[i]);
        }
      }

      delay(1000);
    } else {
      Serial.print("Error Connection: ");
      Serial.println(client.state());
      delay(5000);  // Espera 5 segundos antes de tentar novamente
    }
  }
}
/**/
// // // // // // // // // // // // // // // // // // // // // // // //
// GET SHADOW UPDATE with random delay
// // // // // // // // // // // // // // // // // // // // // // // //

void GetShadow() {
  if (GetShadowPending) {
    Serial.println("GetShadowPending true");
    GetShadow_DelayDuration = random(500, 2000);
    GetShadow_chrono.restart();
    GetShadowPending = false;
  }

  if (GetShadowReady && GetShadow_chrono.hasPassed(GetShadow_DelayDuration)) {
    GetShadow_chrono.stop();
    GetShadowReady = false;
    Serial.println("shadow get -> {}");
    //SendToGateway("$aws/things/" + nodeID + "/shadow/get|", "{}");
    //client.publish("$aws/things/64701011/shadow/get", "{}");
    String topic = "$aws/things/" + String_NodeID + "/shadow/get";
    client.publish(topic.c_str(), "{}");
  }
}
