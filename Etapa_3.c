
void loop() {
  // 1. Verifica comandos serial primeiro (alta prioridade)
  verificarComandosSerial();
  
  // 2. Lendo os sensores
  float pHmd = dht.readHumidity();
  float temp = dht.readTemperature();
  
  if (isnan(pHmd) || isnan(temp)) {
    Serial.println("ERR:");
    delay(5000); // Espera menor em caso de erro
    return;
  }
  
  // 3. Envia dados dos sensores
  String cdados = "UMD:" + String(pHmd) + "|TMP:" + String(temp);
  Serial.println(cdados); // Envia o comando para o Python

  float umRead = analogRead(umSensor);
  String sendData = "SOIL:" + String(umRead);
  Serial.println(sendData);

  // 4. Aguarda resposta do proxy
  long inicioTempo = millis();
  String resposta_proxy = "";
  bool resposta_recebida = false;
  
  while (millis() - inicioTempo < 15000) { // Espera no máximo 15 segundos
    // Verifica comandos serial durante a espera
    verificarComandosSerial();
    
    if (Serial.available()) {
      // Lê a resposta completa do Python (terminada com '\n')
      resposta_proxy = Serial.readStringUntil('\n');
      resposta_proxy.trim();
      
      // Verifica se é um comando (L/D) ou resposta do proxy
      if (resposta_proxy == "L" || resposta_proxy == "l" || 
          resposta_proxy == "D" || resposta_proxy == "d") {
        processarComando(resposta_proxy);
      } else if (resposta_proxy == "ACK") {
        resposta_recebida = true;
        break;
      } else if (resposta_proxy.length() > 0) {
        // Outra resposta do proxy
        resposta_recebida = true;
        break;
      }
    }
    delay(100); // Pequena pausa para não sobrecarregar
  }

  // 5. Exibe a resposta (se não for comando L/D)
  if (resposta_recebida && resposta_proxy != "L" && resposta_proxy != "l" && 
      resposta_proxy != "D" && resposta_proxy != "d") {
    Serial.println("\n--- Resposta do Proxy (Internet) ---");
    Serial.println(resposta_proxy);
    Serial.println("------------------------------------");
  } else if (!resposta_recebida) {
    Serial.println("\n--- ERRO: Tempo esgotado (Timeout) ---");
  }

  // 6. Espera 30 segundos antes de tentar novamente
  // Durante a espera, continua verificando comandos
  long inicioEspera = millis();
  while (millis() - inicioEspera < 30000) {
    verificarComandosSerial();
    delay(100); // Verifica comandos a cada 100ms
  }
}