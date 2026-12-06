#include <WiFi.h>
#include <WebServer.h>

const char wifi_ismi[] = "TurkTelekom_ZTP6TU";    //ag bilgilerimizi tanimlariz;
const char wifi_sifre[] = "N774hyTNuHNa"; 

WebServer server(80);    //80 numarali portta web sunucusu tanimlariz;

void handleRequestJson(){    //alt fonksiyon ile aynı görevdedir sadece response olarak text yerine json döner;
  if (server.hasArg("plain")){
    String body = server.arg("plain");
    server.send(200,"application/json",R"{"durum":"basarili", "binary": "1"}");  // R ile RawText oldugunu belirtiriz ve json formatinda yazariz;
    Serial.println(body);
  }
  else{
    server.send(404,"application/json",R"{"durum":"basarisiz", "binary": "0"}");
    Serial.println("basarisiz istek");
  }
}

void handleRequest(){
  if (server.hasArg("plain")){    //eger servera gelen istekteki veri bir anahtar deger iliskisi iceriyor ise(plain) True döner;
    String body = server.arg("plain");  //gelen anahtar deger verisi ham olarak cekilir bir json verisi geldiyse aynen ham hali ile body stringine atanir plain ise icerdigi veri tipini belirtir;
    server.send(200,"text/plain","post isteginiz alindi");  //istek alindigina dair 200 kodlu text-plain formatında response dönülür;
    Serial.println(body);  //body terminale yazdirilir;
  }
  else{
    server.send(404,"text/plain","post isteginiz alinirken bir hata olustu");    //herhangi bir hata durumunda 404 kodlu bir mesaj reponse olarak donulur;
    Serial.println("basarisiz istek");
  }
}

void setup(){
  Serial.begin(115200);

  WiFi.begin(wifi_ismi,wifi_sifre);    // Wifi tanimlanir;

  while (WiFi.status() != WL_CONNECTED){  //flag connected olana kadar dongu devam eder;
    Serial.print(".");
    delay(500);
  }

  server.on("/json",HTTP_POST,handleRequest);    //routing islemi urlnin /json yolunu dinler dinledigi adrese bir HTTP formatlı post istegi gelirse handleRequest fonksiyonun tetikler;

  server.begin();    //80 numarali porta tanimladigimiz web sunucusunu baslatiriz; 
}

void loop(){
  server.handleClient();    //sunucuya gelen istekler sürekli olarak dinlenir;
}


//örnek olarak post istegi nasıl atılabilir - python requests örneği;
//import requests

//url = 'http://192.168.1.106/json'

//json_data = {'isim' : 'ahmet',
//             'yas' : 16}

//while True:
//    response = requests.post(url,
//                         json=json_data)
