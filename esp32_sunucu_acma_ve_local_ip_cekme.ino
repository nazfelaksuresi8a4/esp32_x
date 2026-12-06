#include <WiFi.h>

const char wifi_isim[] = "TurkTelekom_ZTP6TU";    //ag bilgilemizi tanımlarız;
const char wifi_sifre[] = "N774hyTNuHNa";

void setup(){
  Serial.begin(115200);    

  WiFi.begin(wifi_isim,wifi_sifre); //tanimlamis oldugumuz ag bilgileri ile bir wifi tanımlarız;

  while (WiFi.status() != WL_CONNECTED){  //flag connected olana kadar 500ms ara ile .. yazılmaya devam eder
    delay(500);
    Serial.print(".");
  }

  String local_ip = WiFi.localIP().toString();  //baglanti saglanirsa local ip adresi stringe dönüstürülüp local_ip degiskenine atanarak terminal ekranina yazilir;

  Serial.println(local_ip);
}

void loop(){
  
}
