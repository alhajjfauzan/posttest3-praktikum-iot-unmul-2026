#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

const char* ssid = "Jay's gf";
const char* password = "ciwiimoets"; 
const char* mqtt_server = "broker.emqx.io";

const char* topic_level  = "limahebat/iot/level";
const char* topic_status = "limahebat/iot/status";
const char* topic_buzzer = "limahebat/iot/buzzer";
const char* topic_ctrl   = "limahebat/iot/buttonbuzzer";
const char* topic_mode   = "limahebat/iot/mode";
const char* topic_servo  = "limahebat/iot/servo";

bool modeOtomatis = true;

#define WATER_SENSOR 34 
#define BUZZER 5        
#define SERVO_PIN 18    


Servo myServo;
WiFiClient espClient;
PubSubClient client(espClient);

bool buzzerManualOff = true; 
bool buzzerState = false;
unsigned long lastBuzzerTime = 0;
const int intervalBuzzer = 500; // 0.5 detik

void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) { 
    message += (char)payload[i]; 
  }
  
  message.trim(); 

  Serial.println("===== PESAN MASUK =====");
  Serial.print("Topik  : "); Serial.println(topic);
  Serial.print("Pesan  : "); Serial.println(message);


  if (String(topic) == topic_ctrl) {
    if (message == "OFF") {
      buzzerManualOff = true;
      Serial.println("Hasil: Buzzer dimatikan (Manual)");
    } 
    else if (message == "ON") {
      buzzerManualOff = false;
      Serial.println("Hasil: Buzzer diaktifkan (Manual)");
    }
  }

  if (String(topic) == topic_mode) {
    if (message == "MANUAL") {
      modeOtomatis = false;
      buzzerManualOff = true; 
      Serial.println("MODE DIUBAH → MANUAL");
    } 
    else if (message == "OTOMATIS") {
      modeOtomatis = true;
      Serial.println("MODE DIUBAH → OTOMATIS");
    }
  }


  if (String(topic) == topic_servo) {
    if (!modeOtomatis) {
      if (message == "BUKA") {
        myServo.write(180);
        Serial.println("SERVO → TERBUKA PENUH (180°)");
      } 
      else if (message == "TUTUP") {
        myServo.write(0);
        Serial.println("SERVO → TERTUTUP PENUH (0°)");
      } 
      else if (message == "SETENGAH") {
        myServo.write(90);
        Serial.println("SERVO → SETENGAH TERBUKA (90°)");
      }
    } else {
      Serial.println("PERINTAH SERVO DIABAIKAN (MODE OTOMATIS AKTIF)");
    }
  }

  Serial.println("========================");
}

void setup_wifi() {
  delay(10);
  Serial.println("Menghubungkan ke WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}


void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT...");
    if (client.connect("ESP32_Water_Oktaria_99")) {
      Serial.println("Terhubung!");
      client.subscribe(topic_ctrl);
      client.subscribe(topic_mode);
      client.subscribe(topic_servo);
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" coba lagi 5 detik...");
      delay(5000);
    }
  }
}


void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);

  ESP32PWM::allocateTimer(0);
  myServo.setPeriodHertz(50);
  myServo.attach(SERVO_PIN, 500, 2400);

  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}


void loop() {
  if (!client.connected()) reconnect();
  client.loop();
  
  int sensorValue = analogRead(WATER_SENSOR);
  String statusAir = "";

  // MODE OTOMATIS
  if (modeOtomatis) {
    if (sensorValue <= 800) {
      statusAir = "AMAN";
      myServo.write(0);      
      noTone(BUZZER);
    } 
    else if (sensorValue <= 1500) {
      statusAir = "WASPADA";
      myServo.write(90);     
      noTone(BUZZER);
    } 
    else {
      statusAir = "BAHAYA";
      myServo.write(180);

      // BUZZER BERKEDIP
      if (millis() - lastBuzzerTime > intervalBuzzer) {
        lastBuzzerTime = millis();
        buzzerState = !buzzerState;

        if (buzzerState) {
          tone(BUZZER, 1000);
        } else {
          noTone(BUZZER);
        }
      }
    }
  } 
  // MODE MANUAL
  else {
    statusAir = "MANUAL";

    if (!buzzerManualOff) { 
      if (millis() - lastBuzzerTime > intervalBuzzer) {
        lastBuzzerTime = millis();
        buzzerState = !buzzerState;

        if (buzzerState) {
          tone(BUZZER, 1000);
        } else {
          noTone(BUZZER);
        }
      }
    } else {
      noTone(BUZZER);
    }
  }

  // PUBLISH DATA
  static unsigned long lastTime = 0;
  if (millis() - lastTime > 1000) {
    lastTime = millis();
    
    client.publish(topic_level, String(sensorValue).c_str());
    client.publish(topic_status, statusAir.c_str());

    if (modeOtomatis) {
      client.publish(topic_buzzer, (sensorValue > 1500) ? "ON" : "OFF");
    } else {
      client.publish(topic_buzzer, (!buzzerManualOff) ? "ON" : "OFF");
    }
    
    Serial.print("Sensor: "); Serial.print(sensorValue);
    Serial.print(" | Status: "); Serial.println(statusAir);
  }
}