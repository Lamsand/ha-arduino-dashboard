#ifndef relays_h
#define relays_h

#include "Arduino.h"

class Dashboard;
class MqttClient;
class Arduino_GigaDisplayTouch;

class Relays {
private:
public:
  int x;
  int y;
  int w;
  int h;
  int prime;

  int relayCo[6][4];

  bool relayEnabled[6];
  bool relayState[6];
  String relayName[6];
  String relayImg[6];
  bool relayCstmImg[6];

  bool relayChange[6];

  void reconfigureCoordinates();
  void mqtt(const String &topic, const String &message, bool &newHomeInfo);
  void newInfo(Dashboard &dashboard, const String &page, const int *primes,
               int homePage);
  bool touchHandler(Dashboard &dashboard, MqttClient &mqttClient,
                    Arduino_GigaDisplayTouch &touchDetector, int touch_x,
                    int touch_y, String &page);
  void setCoordinates(int *relaysCo);
  bool clicked(int touch_x, int touch_y, int primePageNr);
  bool onHomePage(int primePageNr);
};

#endif