#include "interact.h"
#include <WiFi.h>  
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include "HomePage.h"
#include "Camera_set.h"


const char* ssid = "";
const char* password = "";

AsyncWebServer server(80);// Экземпляр вебсервера ссылается на 80 порт.

WebSocketsServer webSocket = WebSocketsServer(81);// Экземпляр WebSocket-сервера ссылается на 81 порт.

/** В документе реализлвана функция webSocketEvent для обработки данных 
полученых через соеденение сокетов. **/
#include "calculation_pos.h"

bool doM = false;

int comand = -1;

long next_x = 10, next_y = 20, next_z = 5;
bool change_direct = true;
int stre = 1;
int wight = -1;
int height = -1;
bool cap = false;
bool go_home = true;


#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "SocketCon.h"

void print_free_memory()
{
    Serial.println("\n>>>---------- Memory Info ----------<<<");
    Serial.println(ESP.getFreeHeap());
    Serial.println(ESP.getFreePsram());
    Serial.println(ESP.getFreeSketchSpace());
    Serial.println(ESP.getHeapSize());
    Serial.println(ESP.getMaxAllocHeap());
    Serial.println(ESP.getMaxAllocPsram());
    Serial.println(ESP.getPsramSize());
    Serial.println(">>>---------- Memory Info End ----------<<<");
}

void setup() {

  Serial.begin(115200);
    // Подключение к WiFi.
  

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  // Вывод IP адреса в последовательный порт.
  Serial.print("IP Address: http://");
  Serial.println(WiFi.localIP());
  print_free_memory();
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    // отправить (200 - http код ответа, метод отправки по html, HTML страничка)
    request -> send(200, "text\html", getHTML());
  });
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  server.begin();
  //cam_init(FRAMESIZE_SVGA, PIXFORMAT_JPEG, 12);

}
int med_mass[18] = {130, 100, 30, 170, 100, 30, 150, 180, 25, 150, 300, 25, 120, 350, 25, 180, 350, 25};
void loop() {

  webSocket.loop();


  if (cap) {
    Serial.println("Take a photo");
     // Инициализировать переменную для хранение размера буфера содержащего чёрно-белое изображение.
    size_t len_img_gray;
    // Инициализировать буфер под хранение чёрно-белого изображения.
    uint8_t *buf_img_gray;

    // Инициализировать переменную для хранение размера буфера содержащего изображение.
    size_t len_img;
    // Инициализировать буфер под хранение изображения.
    uint8_t *buf_img;

    // Произвести захват изображения с матрицы камеры.
    camera_fb_t *frame = esp_camera_fb_get();
    esp_camera_fb_return(frame);
    frame = esp_camera_fb_get();

        if (frame) {
      
      // Ширина изображения:
      int img_width = frame->width;
      // Высота изображения:
      int img_height = frame->height;

      // Преобразуем исходное изображение в 2D матрицу содержащую чёрно-белое изображение.
      jpeg2gray(false, frame->buf, frame->len, buf_img_gray, len_img_gray, img_width, img_height);

      bool ok_gray = fmt2jpg(buf_img_gray, len_img_gray, img_width, img_height, PIXFORMAT_GRAYSCALE, 80, &buf_img, &len_img);

      if (buf_img) free(buf_img);


  }
  }

  if (doM){
    Serial.println("doM");
    for (int i = 0; i < 18; i+=3) {
      
      useHand(0, med_mass[i], med_mass[i + 1], med_mass[i + 2]);
      for(int j = 0; j < 1000; ++j){
        step_run();
      }
    }
  }

  if (go_home) {
    useHand(255, 0, 0, 0);
    for(int i = 0; i < 1000; ++i){
      step_run();
      }
    go_home = false;
  }

}


