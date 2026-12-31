# Station météo ESP32
 
Mini station météo réalisée avec un ESP32 : elle mesure la température et l'humidité, les affiche sur un écran OLED, indique la température avec des LED de couleur et publie les mesures sur une page web accessible depuis le réseau Wi-Fi local.
 
Projet personnel réalisé en autodidacte pour apprendre la programmation embarquée.
 
![Photo 1](Photo_station1.jpeg)
![Photo 2](Photo_station2.jpeg)
![Page Web](pageWeb.jpeg)
 
## Fonctionnalités
 
- Mesure de la température et de l'humidité avec un capteur DHT11
- Affichage des valeurs sur un écran OLED 128×64
- Trois LED qui indiquent la plage de température :
 
| Température | LED allumée |
|---|---|
| moins de 18 °C | jaune |
| de 18 °C à 35 °C | verte |
| plus de 35 °C | rouge |
 
- Affichage de l'adresse de la page web sur l'écran au démarrage
- Page web consultable depuis n'importe quel appareil connecté au même Wi-Fi
 
## Matériel
 
- Carte ESP32 (DevKit)
- Capteur de température et d'humidité DHT11 (module à 3 broches)
- Écran OLED I2C 0,96" (puce SSD1306)
- 3 LED (verte, rouge, jaune) et 3 résistances de 220 Ω
- Breadboard et fils de connexion
 
## Câblage
 
| Composant | Broche du composant | Broche de l'ESP32 |
|---|---|---|
| Écran OLED | SDA | GPIO 21 |
| Écran OLED | SCL | GPIO 22 |
| Écran OLED | VCC | 3V3 |
| Écran OLED | GND | GND |
| DHT11 | DATA | GPIO 4 |
| DHT11 | VCC | 3V3 |
| DHT11 | GND | GND |
| LED verte | anode (patte longue), via une résistance 220 Ω | GPIO 25 |
| LED rouge | anode (patte longue), via une résistance 220 Ω | GPIO 26 |
| LED jaune | anode (patte longue), via une résistance 220 Ω | GPIO 33 |
| Chaque LED | cathode (patte courte) | GND |

 
## Fonctionnement du code
 
- `setup()` : démarre l'écran, le capteur, le Wi-Fi et le serveur web.
- `loop()` : lit le capteur, met à jour l'écran, allume la LED correspondante et traite les requêtes web.
- Une fonction dédiée construit la page HTML avec les dernières mesures.
 
## Limites connues
 
- La page n'est accessible que depuis le réseau local.
- Le DHT11 est peu précis (environ ± 2 °C) et lent : il faut au moins 2 secondes entre deux lectures.
 
## Pistes d'amélioration
 
- Actualisation automatique et mise en forme de la page (HTML et CSS)
- Remplacer `delay()` par `millis()` pour ne pas bloquer le serveur
- Ajouter un capteur BME280 pour mesurer la pression
- Envoyer les mesures vers un service en ligne pour les consulter à distance
