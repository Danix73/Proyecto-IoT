#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_BME280.h>


const char* ssid = "XXXXXX";
const char* password = "XXXXXXX";


const char* mqtt_server = "10.XXX.XXX.XXX";

WiFiClient wifiClient;
PubSubClient client(wifiClient);

Adafruit_BME280 bme;

unsigned long lastMsg = 0;
bool bme_ok = false;


const int MIC_PIN = 26; 

void setup_bme280() {
  Serial.println("Iniciando BME280...");
  
  
  Wire.setSDA(4);
  Wire.setSCL(5);
  Wire.begin();

  bme_ok = bme.begin(0x76);

  if (bme_ok) {
    Serial.println("BME280 detectado bien.");
  } else {
    Serial.println("!!!!!ERROR!!!!: NO DETECTA BME280!!!!");
  }
}

void setup_wifi() {
  Serial.println();
  Serial.print("Conectando a Wifi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado");
  Serial.print("IP Pico: ");
  Serial.println(WiFi.localIP());
}

void reconnect_mqtt() {
  while (!client.connected()) {
    Serial.print("Conectando a MQTT... ");

    String clientId = "picoW-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("conectado");
      client.publish("idc/pico", "{\"status\":\"Pico conectada\"}");
    } else {
      Serial.print("fallo, rc=");
      Serial.print(client.state());
      Serial.println(" | reintentando en 5 segundos");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(3000);


  pinMode(MIC_PIN, INPUT);

  setup_bme280();
  setup_wifi();

  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect_mqtt();
  }

  client.loop();

  unsigned long now = millis();

  if (now - lastMsg > 5000) {
    lastMsg = now;

  
    unsigned long startMillis = millis();
    int signalMax = 0;
    int signalMin = 9999; 

    
    while (millis() - startMillis < 50) {
      int sample = analogRead(MIC_PIN);
      if (sample > signalMax) { signalMax = sample; }
      if (sample < signalMin) { signalMin = sample; }
    }

    int ruido = signalMax - signalMin; 
    // ------------------------------------------------

  
    if (bme_ok) {
      float temperatura = bme.readTemperature();
      float humedad = bme.readHumidity();
      float presion = bme.readPressure() / 100.0F;

      bool lectura_valida =
        temperatura > -40 && temperatura < 85 &&
        humedad >= 0 && humedad <= 100 &&
        presion > 300 && presion < 1100;

      if (lectura_valida) {
        char payload[200];

       
        snprintf(payload, sizeof(payload),
                 "{\"temperature\":%.2f,\"humidity\":%.2f,\"pressure\":%.2f,\"noise\":%d}",
                 temperatura, humedad, presion, ruido);

        client.publish("idc/pico", payload);

        Serial.print("Publicado MQTT: ");
        Serial.println(payload);
      } else {
        Serial.println("FALLO!!.");
      }

    } else {
      Serial.println("BME280 no existe.");
    }
  }
}
