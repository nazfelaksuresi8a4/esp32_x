#include <WiFi.h>
#include <WebServer.h>

const char wifi_isim[] = "TurkTelekom_ZTP6TU";
const char wifi_sifre[] = "N774hyTNuHNa";

WebServer server(80);

void testFunction(){
  Serial.println("Test basarili");
  server.send(200,"text/plain","test basarili");
}

void onFunction(){
  Serial.println("led yaniyor");
  server.send(200,"text/plain","led yaniyor");
}

void offFunction(){
  Serial.println("led kapali");
  server.send(200,"text/plain","led kapali");
}

void setup(){
  Serial.begin(115200);
  
  WiFi.begin(wifi_isim,wifi_sifre);

  Serial.print("Baglaniliyor");
  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("Baglandi!");

  Serial.println("sunucu: http://");
  Serial.print(WiFi.localIP());

  server.on("/test",testFunction);
  server.on("/on",onFunction);
  server.on("/off",offFunction);

  server.begin();

}

void loop(){
  server.handleClient();
}
