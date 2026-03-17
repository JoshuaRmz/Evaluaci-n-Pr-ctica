#include <WiFi.h>
#include <ThingSpeak.h>
#include "DHT.h"

#define DHTPIN 15
#define DHTTYPE DHT11   // cambiar a DHT22 si usas ese sensor

const char* ssid = "POCO M5 s";
const char* password = "12345678";

unsigned long channelID = 3292239;
const char* writeAPIKey = "ZEHIBRGY944H27A6";

WiFiClient client;
DHT dht(DHTPIN, DHTTYPE);

unsigned long startTime;

void setup() {

  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED){
    delay(1000);
    Serial.println("Conectando a WiFi...");
  }

  Serial.println("WiFi conectado");

  ThingSpeak.begin(client);
  dht.begin();

  startTime = millis();
}

void loop() {

  // detener después de 5 minutos
  if(millis() - startTime > 300000){
    Serial.println("Fin del envío de datos (5 minutos)");
    while(true);
  }

  float temperatura = dht.readTemperature();
  float humedad = dht.readHumidity();

  if(isnan(temperatura) || isnan(humedad)){
    Serial.println("Error leyendo el sensor");
    return;
  }

  ThingSpeak.setField(1, temperatura);
  ThingSpeak.setField(2, humedad);

  int x = ThingSpeak.writeFields(channelID, writeAPIKey);

  if(x == 200){
    Serial.println("Datos enviados correctamente");
  } else{
    Serial.println("Error al enviar datos");
  }

  Serial.print("Temp: ");
  Serial.println(temperatura);

  Serial.print("Humedad: ");
  Serial.println(humedad);

  delay(20000); // ThingSpeak permite cada 15 segundos mínimo
}