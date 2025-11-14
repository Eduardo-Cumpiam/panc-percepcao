#include <DHT.h>
#include <DHT_U.h>

// Configurações do DHT11
#define DHT_PIN 2
#define DHT_TYPE DHT11
#define umSensor A0
#define LED_PIN 3  // Pino para controle do LED/Relé

// Criando o objeto DHT
DHT dht(DHT_PIN, DHT_TYPE);

// Variáveis para contagem de tentativas
int tentativasLeitura = 0;
const int MAX_TENTATIVAS = 5;
const long BAUD_RATE = 9600;

void setup() {
  Serial.begin(BAUD_RATE);
  // Garante que o Serial Monitor esteja pronto antes de enviar o primeiro comando
  while (!Serial); 
  delay(1000); 
  
  // Inicializando o sensor
  dht.begin();
  
  // Configurando pinos
  pinMode(umSensor, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // Inicia com o pino desligado
  
  // Aguardando inicialização do sensor
  delay(2000);
  
  Serial.println("✅ Arduino inicializado - Pronto para receber comandos L/D");
}