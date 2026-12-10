#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

const char* ssid = "SI<<<<<<NSI";
const char* password = "NSI_IS_BETTER_THAN_SI";

WebServer server(80);

void handleFile(const char* path, const char* mimeType) {
  File file = LittleFS.open(path, "r");
  if (!file) {
    server.send(404, "text/plain", "Fichier introuvable");
    return;
  }
  server.streamFile(file, mimeType);
  file.close();
}

void setup() {
  // Initialisation du debug série
  Serial.begin(115200);

  // Initialisation de LittleFS
  if (!LittleFS.begin(true)) {
    Serial.println("Erreur de montage LittleFS");
    return;
  }

  // Initialisation du Wi-Fi en mode point d'accès
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  // Infos de debug Wi-Fi
  Serial.println("Wifi créé");
  Serial.println(WiFi.softAPIP());

  // Routes vers les fichiers stockés dans /data
  server.on("/", []() {
    handleFile("/index.html", "text/html");
  });
  server.on("/style.css", []() {
    handleFile("/style.css", "text/css");
  });
  server.on("/script.js", []() {
    handleFile("/script.js", "application/javascript");
  });
  server.on("/logo.PNG", []() {
    handleFile("/logo.PNG", "image/png");
  });
  server.on("/player1.html", []() {
    handleFile("/player1.html", "text/html");
  });
  server.on("/game/player2.html", []() {
    handleFile("/game/player2.html", "text/html");
  });
  server.on("/manifest.json", []() {
    handleFile("/manifest.json", "application/manifest+json");
  });

  server.begin();
}

void loop() {
  // Traite les requêtes HTTP des clients connectés
  server.handleClient();
}