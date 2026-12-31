#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <WiFi.h>
#include <WebServer.h>

const char* nomWifi = "Nom du Wifi";
const char* mdpWifi = "Mot de passe du Wifi";

Adafruit_SSD1306 ecran(128, 64, &Wire, -1);

DHT dht(4, DHT11);

const int ledV = 25;
const int ledR = 26;
const int ledJ = 33;

float temp = 0;
float hum = 0;
WebServer server(80);
void wifiNav(){

  String contenu = "<p>" "Temperature : " + String(temp) + "</p>" + "<p>" " Humidite : " + String(hum) + "</p>";
  server.send(200, "text/html", contenu);
}


void setup() {
  // put your setup code here, to run once:
  ecran.begin(SSD1306_SWITCHCAPVCC, 0x3c);
  dht.begin();
  Serial.begin(115200);

  pinMode(ledV, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(ledJ, OUTPUT);

  WiFi.begin(nomWifi, mdpWifi);
  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(100);
  }
  Serial.println("Connecté au wifi");
  Serial.print("Adresse ip : ");
  Serial.println(WiFi.localIP());
  
  server.on("/",wifiNav);
  server.begin();
}

void loop() {
  
  temp = dht.readTemperature();
  hum = dht.readHumidity();
  
  //server
  server.handleClient();

  //ecran
  ecran.clearDisplay();
  ecran.setCursor(2, 2);
  ecran.setTextSize(1);
  ecran.setTextColor(SSD1306_WHITE);

  ecran.print("Temperature : ");
  ecran.println(temp);
  ecran.print("Humidite : ");
  ecran.println(hum);
  ecran.println("Pour se connecter :");
  ecran.print("http://");
  ecran.print(WiFi.localIP());


  ecran.display();

  //console
  Serial.print("Temperature : ");
  Serial.println(temp);
  Serial.print("Humidite : ");
  Serial.println(hum);

  if(temp>=18 && temp<=35){
    digitalWrite(ledV, HIGH);
    digitalWrite(ledR, LOW);
    digitalWrite(ledJ, LOW);
  }

  if(temp<18){
    digitalWrite(ledJ, HIGH);
    digitalWrite(ledR, LOW);
    digitalWrite(ledV, LOW);
  }

  if(temp>35){
    digitalWrite(ledR, HIGH);
    digitalWrite(ledJ, LOW);
    digitalWrite(ledV, LOW);
  }

 delay(2000);
}
