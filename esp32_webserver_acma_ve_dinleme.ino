#include <WiFi.h>
#include <WebServer.h>

const char wifi_isim[] = "AG_ADI";    //Wifi bilgilerimizi tanımlıyoruz;
const char wifi_sifre[] = "AG_SIFRE";

WebServer server(80);    //80 numaralı portta web suncusu tanımlıyoruz;

void testFunction(){        //routing gerçekleştiği zaman tetiklenecek fonksiyonu yazıyoruz;
  Serial.println("Test basarili");
  server.send(200,"text/plain","test basarili");      //server tarafından response olarak 20 kodlu text-plain formatında test basarili metnini response olarak dönüyoruz 'response.text() ile erişilebilinir;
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
  Serial.begin(115200);    //115200 baudrate hızında haberleşme başlatıyoruz; 
  
  WiFi.begin(wifi_isim,wifi_sifre);    // belirtmiş olduğumuz ag bilgileri ile wifi tanımlıyoruz;

  Serial.print("Baglaniliyor");
  while (WiFi.status() != WL_CONNECTED){    //ağa baglanılana kadar 500ms ara ile ... yazılır ağa bağlanınca status ten dönen flag Wl_CONNECTED olur ve döngüyü kırar; 
    delay(500);
    Serial.print(".");
  }
  Serial.println("Baglandi!");

  Serial.println("sunucu: http://");
  Serial.print(WiFi.localIP());    //local ip adresimizi döner ıpAdress objesidir;

  server.on("/test",testFunction);    // routing atamalarını yaparız teknik bir değiş ile şu şekilde açıklanabilir; bir urlde bir pathe geldiğimizde tetiklenecek fonksiyonu atarız;
  server.on("/on",onFunction);
  server.on("/off",offFunction);

  server.begin();    //80 numaralı portta tanımlamış olduğumuz serverı başlatırız;

}

void loop(){
  server.handleClient();    //80 numaralı portta tanımlamış olduğumuz server gelen istekleri loop içinde sürekli dinlemesini sağlar;
}
