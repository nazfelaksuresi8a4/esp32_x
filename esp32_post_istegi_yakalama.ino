#include <WiFi.h>
#include <WebServer.h>

const char wifi_ismi[] = "TurkTelekom_ZTP6TU";
const char wifi_sifre[] = "N774hyTNuHNa"; 

WebServer server(80);

void handleRequest(){
  if (server.hasArg("plain")){
    String body = server.arg("plain");
    server.send(200,"text/plain","post isteginiz alindi");
    Serial.println(body);
  }
  else{
    server.send(404,"text/plain","post isteginiz alinirken bir hata olustu");
    Serial.println("basarisiz istek");
  }
}

void setup(){
  Serial.begin(115200);

  WiFi.begin(wifi_ismi,wifi_sifre);

  while (WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(500);
  }

  server.on("/json",HTTP_POST,handleRequest);

  server.begin();
}

void loop(){
  server.handleClient();
}



//örnek olarak post istegi nasıl atılabilir - python requests örneği;
//import requests

//url = 'http://192.168.1.106/json'

//json_data = {'isim' : 'ahmet',
//             'yas' : 16}

//while True:
//    response = requests.post(url,
//                         json=json_data)
