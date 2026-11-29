#ifndef lights_h
#define lights_h

#include "Arduino.h"

class Dashboard;
class MqttClient;
class Arduino_GigaDisplayTouch;

class Lights {
private:
public:
  int x;
  int y;
  int w;
  int h;
  int prime;

  int lampCo[6][4];

  bool lampEnabled[6];
  bool lampState[6];
  int lampBrightness[6];
  bool lampOnOff[6];
  String lampName[6];
  String lampImg[6];
  bool lampCstmImg[6];

  bool lampChange[6];

  void reconfigureCoordinates();
  void mqtt(const String &topic, const String &message, bool &newHomeInfo);
  void newInfo(Dashboard &dashboard, const String &page, const int *primes,
               int homePage);
  bool touchHandler(Dashboard &dashboard, MqttClient &mqttClient,
                    Arduino_GigaDisplayTouch &touchDetector, int touch_x,
                    int touch_y, String &page);
  void setCoordinates(int *lightsCo);
  bool clicked(int touch_x, int touch_ y, int primePageNr);
  bool onHomePage(int primePageNr);
};

#endif