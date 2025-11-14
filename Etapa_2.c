
void processarComando(String comando) {
  comando.trim(); // Remove espaços em branco
  
  if (comando == "L" || comando == "l") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("💡 LED LIGADO via comando MQTT");
  } 
  else if (comando == "D" || comando == "d") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("🔌 LED DESLIGADO via comando MQTT");
  }
  else if (comando.length() > 0) {
    Serial.println("❌ Comando desconhecido: " + comando);
  }
}

void verificarComandosSerial() {
  // Verifica se há comandos disponíveis na serial
  if (Serial.available()) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();
    
    if (comando.length() > 0) {
      Serial.println("📨 Comando recebido: " + comando);
      processarComando(comando);
    }
  }
}
