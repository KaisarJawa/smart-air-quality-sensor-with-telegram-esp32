//----------------------------------------------------------------------//
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
//----------------------------------------------------------------------//
// Replace the placeholders below with your actual WiFi credentials and bot token
#define WIFI_SSID "Your_WiFi_SSID"
#define WIFI_PASSWORD "Your_WiFi_Password"
#define BOT_TOKEN "Your_Telegram_Bot_Token"
//----------------------------------------------------------------------//
#define DHTPIN 2
#define DHTTYPE DHT11
#define MQ135PIN 34
#define MQ7PIN 35
//----------------------------------------------------------------------//
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);
//----------------------------------------------------------------------//
WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);
//----------------------------------------------------------------------//
float temperature = 0.0;
float humidity = 0.0;
int airQuality = 0;
int toxicGas = 0;
//----------------------------------------------------------------------//
const int TEMPERATURE_THRESHOLD = 34;
const int HUMIDITY_THRESHOLD = 55;
const int AIR_QUALITY_THRESHOLD = 500;
const int TOXIC_GAS_THRESHOLD = 500;
//----------------------------------------------------------------------//
const int COOLER_PIN = 12;
const int HUMIDIFIER_PIN = 13;
const int FILTER_FAN_PIN = 14;
const int ALARM_PIN = 15;
//----------------------------------------------------------------------//
const unsigned long BOT_MTBS = 1000;
unsigned long bot_lasttime;
//----------------------------------------------------------------------//
void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Air Monitoring");
  //----------------------------------------------------------------------//
  pinMode(COOLER_PIN, OUTPUT);
  pinMode(HUMIDIFIER_PIN, OUTPUT);
  pinMode(FILTER_FAN_PIN, OUTPUT);
  pinMode(ALARM_PIN, OUTPUT);
  //----------------------------------------------------------------------//
  Serial.print("Connecting to Wifi SSID ");
  Serial.print(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.print("\nWiFi connected. IP address: ");
  Serial.println(WiFi.localIP());
  randomSeed(analogRead(0));
  delay(1000);
}
//----------------------------------------------------------------------//
void loop() {
  delay(100);
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  airQuality = analogRead(MQ135PIN);
  toxicGas = analogRead(MQ7PIN);
  //----------------------------------------------------------------------//
  if (temperature >= TEMPERATURE_THRESHOLD) {
    digitalWrite(COOLER_PIN, LOW);
  } else {
    digitalWrite(COOLER_PIN, HIGH);
  }
  //----------------------------------------------------------------------//
  if (humidity >= HUMIDITY_THRESHOLD) {
    digitalWrite(HUMIDIFIER_PIN, LOW);
  } else {
    digitalWrite(HUMIDIFIER_PIN, HIGH);
  }
  //----------------------------------------------------------------------//
  if (airQuality >= AIR_QUALITY_THRESHOLD) {
    digitalWrite(FILTER_FAN_PIN, LOW);
  } else {
    digitalWrite(FILTER_FAN_PIN, HIGH);
  }
  //----------------------------------------------------------------------//
  if (toxicGas >= TOXIC_GAS_THRESHOLD) {
    digitalWrite(ALARM_PIN, LOW);
  } else {
    digitalWrite(ALARM_PIN, HIGH);
  }
  //----------------------------------------------------------------------//
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Humidity: ");
  lcd.print(humidity);
  lcd.print("%");
  lcd.setCursor(0, 2);
  lcd.print("Air Quality: ");
  lcd.print(airQuality);
  lcd.setCursor(0, 3);
  lcd.print("Toxic Gas: ");
  lcd.print(toxicGas);
  //----------------------------------------------------------------------//
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print("C, Humidity: ");
  Serial.print(humidity);
  Serial.print("%, Air Quality: ");
  Serial.print(airQuality);
  Serial.print(", Toxic Gas: ");
  Serial.println(toxicGas);
  //----------------------------------------------------------------------//
  if (millis() - bot_lasttime > BOT_MTBS) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    while (numNewMessages) {
      Serial.println("got response");
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    bot_lasttime = millis();
  }
}
//----------------------------------------------------------------------//
void handleNewMessages(int numNewMessages) {
  Serial.print("handleNewMessages ");
  Serial.println(numNewMessages);
  String msg;

  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = String(bot.messages[i].chat_id);
    String text = bot.messages[i].text;
    String from_name = bot.messages[i].from_name;

    if (from_name == "") {
      from_name = "Guest";
    }

    if (text == "/Temperature") {
      msg = "Temperature: " + String(temperature) + "C\n";
      if (temperature <= 33 && temperature >= 25) {
        msg += "Normal air temperature...";
      } else if (temperature <= 25) {
        msg += "Low air temperature...";
      } else {
        msg += "High air temperature...";
      }
      bot.sendMessage(chat_id, msg, "");
    }
    if (text == "/Humidity") {
      msg = "Humidity: " + String(humidity) + "%\n";
      if (humidity <= 55 && humidity >= 45) {
        msg += "Normal air humidity...";
      } else if (humidity <= 45) {
        msg += "Low air humidity...";
      } else {
        msg += "High air humidity...";
      }
      bot.sendMessage(chat_id, msg, "");
    }
    if (text == "/AirQuality") {
      msg = "Air Quality: " + String(airQuality) + "\n";
      if (airQuality <= 500 && airQuality >= 300) {
        msg += "Normal air quality...";
      } else if (airQuality <= 300) {
        msg += "Very good air quality...";
      } else {
        msg += "Poor air quality...";
      }
      bot.sendMessage(chat_id, msg, "");
    }
    if (text == "/ToxicGas") {
      msg = "Toxic Gas Level: " + String(toxicGas) + "\n";
      if (toxicGas <= 500 && toxicGas >= 300) {
        msg += "Normal toxic gas level...";
      } else if (toxicGas <= 300) {
        msg += "Very good toxic gas level...";
      } else {
        msg += "High toxic gas level...";
      }
      bot.sendMessage(chat_id, msg, "");
    }
    if (text == "/ALL") {
      msg = "Temperature: " + String(temperature) + "C\n";
      msg += "Air Quality: " + String(airQuality) + "\n";
      msg += "Humidity: " + String(humidity) + "%\n";
      msg += "Toxic Gas: " + String(toxicGas) + "\n";
      bot.sendMessage(chat_id, msg, "");
    }

    if (text == "/start") {
      String welcome = "Air Monitoring System\n";
      welcome += "=----------------------------=\n";
      welcome += "/Temperature : Get current temperature\n";
      welcome += "/Humidity : Get current humidity\n";
      welcome += "/AirQuality : Get current air quality\n";
      welcome += "/ToxicGas : Get current toxic gas level\n";
      welcome += "/ALL : Display all sensor data\n";
      bot.sendMessage(chat_id, welcome, "Markdown");
    }
  }
}
