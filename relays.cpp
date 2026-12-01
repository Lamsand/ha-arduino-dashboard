#include "relays.h"
#include "Arduino.h"
#include "ArduinoMqttClient.h"
#include "Arduino_GigaDisplayTouch.h"
#include "Colors.h"
#include "Dashboard.h"
#include "config.h"

extern int lastTouch;

#ifdef ENABLE_RELAYS
/*  relayX = name of relay X
    relayXtype = type of relay X
    -  "Automation"
    -  "Switch"
*/

void Dashboard::automationImg(int xInput, int yInput, bool state) {
  if (state == HIGH) {
    if (publicBackg == BLACK) {
      file = sd.open("Relays/automationDH.bin");
    } else {
      file = sd.open("Relays/automationLH.bin");
    }
  } else {
    if (publicBackg == BLACK) {
      file = sd.open("Relays/automationDL.bin");
    } else {
      file = sd.open("Relays/automationLL.bin");
    }
  }
  if (!file)
    return;
  file.seek(4); // Skip the 4-byte header of the file
  int y = 0;
  const int h = 170;
  const int w = 187;
  int q = buffSize / w;
  while (y < h / q) {
    file.read((uint16_t *)rowBuffer, w * 2 * q);
    display.drawRGBBitmap(xInput - w / 2, yInput - h / 2 + q * y, rowBuffer, w,
                          q); // Draw one row at a time
    y++;
  }
  file.read((uint16_t *)rowBuffer, w * 2 * (h % q));
  display.drawRGBBitmap(xInput - w / 2, yInput - h / 2 + q * y, rowBuffer, w,
                        h % q); // Draw one row at a time
  file.close();
}
void Dashboard::sliderImg(int xInput, int yInput, bool state) {
  if (state == HIGH) {
    if (publicBackg == BLACK) {
      file = sd.open("Relays/switchDH.bin");
    } else {
      file = sd.open("Relays/switchLH.bin");
    }
  } else {
    if (publicBackg == BLACK) {
      file = sd.open("Relays/switchDL.bin");
    } else {
      file = sd.open("Relays/switchLL.bin");
    }
  }
  if (!file)
    return;
  file.seek(4); // Skip the 4-byte header of the file
  int y = 0;
  const int h = 86;
  const int w = 170;
  int q = buffSize / w;
  while (y < h / q) {
    file.read((uint16_t *)rowBuffer, w * 2 * q);
    display.drawRGBBitmap(xInput - w / 2, yInput - h / 2 + q * y, rowBuffer, w,
                          q); // Draw one row at a time
    y++;
  }
  file.read((uint16_t *)rowBuffer, w * 2 * (h % q));
  display.drawRGBBitmap(xInput - w / 2, yInput - h / 2 + q * y, rowBuffer, w,
                        h % q); // Draw one row at a time
  file.close();
}

void Dashboard::homeRelays() {
  homeEmpty(relays.x, relays.y, relays.w, relays.h);
}
void Dashboard::homeRelaysImg() {
  sliderImg(relays.x + relays.w / 2, relays.y + relays.h / 2, HIGH);
}

void Dashboard::detailRelays() {
  for (int i = 0; i < 6; i++) {
    if (relays.relayEnabled[i]) {
      display.fillRoundRect(relays.relayCo[i][0], relays.relayCo[i][1],
                            relays.relayCo[i][2], relays.relayCo[i][3], 10,
                            publicBackg);
      display.setTextColor(publicTEXT);
      display.setTextSize(2);
      display.setCursor(19 + relays.relayCo[i][0], 19 + relays.relayCo[i][1]);
      display.print(relays.relayName[i]);
    }
  }
}
void Dashboard::relayRefresh(int relaynumber) {
  if (relays.relayEnabled[relaynumber - 1]) {
    if (relays.relayImg[relaynumber - 1] == "Slider") {
      sliderImg((relays.relayCo[relaynumber - 1][0] +
                 relays.relayCo[relaynumber - 1][2] / 2),
                (relays.relayCo[relaynumber - 1][1] +
                 relays.relayCo[relaynumber - 1][3] / 2 + 14),
                relays.relayState[relaynumber - 1]);
    } else if (relays.relayImg[relaynumber - 1] == "Automation") {
      automationImg((relays.relayCo[relaynumber - 1][0] +
                     relays.relayCo[relaynumber - 1][2] / 2),
                    (relays.relayCo[relaynumber - 1][1] +
                     relays.relayCo[relaynumber - 1][3] / 2 + 14),
                    relays.relayState[relaynumber - 1]);
    }
  }
}

void Relays::reconfigureCoordinates() {
  if (relayEnabled[5]) {
    relayCo[0][0] = 1;
    relayCo[0][1] = 1;
    relayCo[0][2] = SCREEN_W / 3 - 1;
    relayCo[0][3] = SCREEN_H / 2 - 1;
    relayCo[1][0] = SCREEN_W / 3 + 1;
    relayCo[1][1] = 1;
    relayCo[1][2] = SCREEN_W / 3 - 1;
    relayCo[1][3] = SCREEN_H / 2 - 1;
    relayCo[2][0] = 2 * SCREEN_W / 3;
    relayCo[2][1] = 1;
    relayCo[2][2] = SCREEN_W / 3;
    relayCo[2][3] = SCREEN_H / 2 - 1;
    relayCo[3][0] = 1;
    relayCo[3][1] = SCREEN_H / 2 + 1;
    relayCo[3][2] = SCREEN_W / 3 - 1;
    relayCo[3][3] = SCREEN_H / 2 - 2;
    relayCo[4][0] = SCREEN_W / 3 + 1;
    relayCo[4][1] = SCREEN_H / 2 + 1;
    relayCo[4][2] = SCREEN_W / 3 - 1;
    relayCo[4][3] = SCREEN_H / 2 - 2;
    relayCo[5][0] = 2 * SCREEN_W / 3;
    relayCo[5][1] = SCREEN_H / 2 + 1;
    relayCo[5][2] = SCREEN_W / 3;
    relayCo[5][3] = SCREEN_H / 2 - 2;
  } else if (relayEnabled[4]) {
    relayCo[0][0] = 1;
    relayCo[0][1] = 1;
    relayCo[0][2] = SCREEN_W / 3 - 1;
    relayCo[0][3] = SCREEN_H / 2 - 1;
    relayCo[1][0] = SCREEN_W / 3 + 1;
    relayCo[1][1] = 1;
    relayCo[1][2] = SCREEN_W / 3 - 1;
    relayCo[1][3] = SCREEN_H / 2 - 1;
    relayCo[2][0] = 2 * SCREEN_W / 3;
    relayCo[2][1] = 1;
    relayCo[2][2] = SCREEN_W / 3;
    relayCo[2][3] = SCREEN_H / 2 - 1;
    relayCo[3][0] = 1;
    relayCo[3][1] = SCREEN_H / 2 + 1;
    relayCo[3][2] = SCREEN_W / 2 - 1;
    relayCo[3][3] = SCREEN_H / 2 - 2;
    relayCo[4][0] = SCREEN_W / 2 + 1;
    relayCo[4][1] = SCREEN_H / 2 + 1;
    relayCo[4][2] = SCREEN_W / 2 - 2;
    relayCo[4][3] = SCREEN_H / 2 - 2;
  } else if (relayEnabled[3]) {
    relayCo[0][0] = 1;
    relayCo[0][1] = 1;
    relayCo[0][2] = SCREEN_W / 2 - 1;
    relayCo[0][3] = SCREEN_H / 2 - 1;
    relayCo[1][0] = SCREEN_W / 2 + 1;
    relayCo[1][1] = 1;
    relayCo[1][2] = SCREEN_W / 2 - 2;
    relayCo[1][3] = SCREEN_H / 2 - 1;
    relayCo[2][0] = 1;
    relayCo[2][1] = SCREEN_H / 2 + 1;
    relayCo[2][2] = SCREEN_W / 2 - 1;
    relayCo[2][3] = SCREEN_H / 2 - 2;
    relayCo[3][0] = SCREEN_W / 2 + 1;
    relayCo[3][1] = SCREEN_H / 2 + 1;
    relayCo[3][2] = SCREEN_W / 2 - 2;
    relayCo[3][3] = SCREEN_H / 2 - 2;
  } else if (relayEnabled[2]) {
    relayCo[0][0] = 1;
    relayCo[0][1] = 1;
    relayCo[0][2] = SCREEN_W / 2 - 1;
    relayCo[0][3] = SCREEN_H / 2 - 1;
    relayCo[1][0] = SCREEN_W / 2 + 1;
    relayCo[1][1] = 1;
    relayCo[1][2] = SCREEN_W / 2 - 2;
    relayCo[1][3] = SCREEN_H / 2 - 1;
    relayCo[2][0] = 1;
    relayCo[2][1] = SCREEN_H / 2 + 1;
    relayCo[2][2] = SCREEN_W - 2;
    relayCo[2][3] = SCREEN_H / 2 - 2;
  } else if (relayEnabled[1]) {
    relayCo[0][0] = 1;
    relayCo[0][1] = 1;
    relayCo[0][2] = SCREEN_W - 2;
    relayCo[0][3] = SCREEN_H / 2 - 1;
    relayCo[1][0] = 1;
    relayCo[1][1] = SCREEN_H / 2 + 1;
    relayCo[1][2] = SCREEN_W - 2;
    relayCo[1][3] = SCREEN_H / 2 - 2;
  } else if (relayEnabled[0]) {
    relayCo[0][0] = 1;
    relayCo[0][1] = 1;
    relayCo[0][2] = SCREEN_W - 2;
    relayCo[0][3] = SCREEN_H - 2;
  }
}
void Relays::mqtt(const String &topic, const String &message,
                  bool &newHomeInfo) {
  String normalizedMessage = message;
  String normalizedTopic = topic;
  if (normalizedTopic.startsWith("relays/")) {
    if (normalizedMessage != "Switch") {
      for (int i = 0; i < 6; i++) {
        if (normalizedTopic.startsWith("relays/relay" + String(i + 1))) {
          newHomeInfo = true;
          normalizedTopic.replace("relays/relay" + String(i + 1), "");
          if (normalizedTopic == "") {
            if (normalizedMessage == "off") {
              relayState[i] = 0;
            } else {
              relayState[i] = 1;
            }
            relayChange[i] = HIGH;
          }
          if (normalizedTopic == "/name") {
            relayName[i] = normalizedMessage;
          }
          if (normalizedTopic == "/enabled") {
            if (normalizedMessage == "on") {
              relayEnabled[i] = 1;
            } else {
              relayEnabled[i] = 0;
            }
            reconfigureCoordinates();
          }
          if (normalizedTopic == "/image") {
            relayImg[i] = normalizedMessage;
            if (normalizedMessage == "Custom") {
              relayCstmImg[i] = HIGH;
            } else {
              relayCstmImg[i] = LOW;
            }
          }
          if (normalizedTopic == "/image/custom") {
            if (relayCstmImg[i]) {
              relayImg[i] = normalizedMessage;
            }
          }
        }
      }
    }
  }
}
void Relays::newInfo(Dashboard &dashboard, const String &page,
                     const int *primes, int homePage) {
  if (relayChange[0] || relayChange[1] || relayChange[2] || relayChange[3] ||
      relayChange[5] || relayChange[4]) {
    if (page.startsWith("detailRelays")) {
      for (int i = 0; i < 6; i++) {
        if (relayChange[i]) {
          dashboard.relayRefresh(i + 1);
        }
      }
    }
    for (int i = 0; i < 6; i++) {
      relayChange[i] = LOW;
    }
  }
}
bool Relays::touchHandler(Dashboard &dashboard, MqttClient &mqttClient,
                          Arduino_GigaDisplayTouch &touchDetector, int touch_x,
                          int touch_y, String &page) {
  bool handled = LOW;
  uint8_t contacts;
  GDTpoint_t points[5];
  if (page == "detailRelays") {
    handled = HIGH;
    for (int i = 0; i < 6; i++) {
      if (relayEnabled[i]) {
        if (touch_x > relayCo[i][0] &&
            touch_x < relayCo[i][0] + relayCo[i][2] &&
            touch_y > relayCo[i][1] &&
            touch_y < relayCo[i][1] + relayCo[i][3]) {

          mqttClient.beginMessage("relays/relay" + String(i + 1));
          mqttClient.print("Switch");
          mqttClient.endMessage();
        }
      }
    }
  }
  return handled;
}
void Relays::setCoordinates(int *relaysCo) {
  x = relaysCo[0];
  y = relaysCo[1];
  w = relaysCo[2];
  h = relaysCo[3];
  prime = relaysCo[4];
}
bool Relays::clicked(int touch_x, int touch_y, int primePageNr) {
  return (touch_x > x && touch_x < x + w && touch_y > y && touch_y < y + h &&
          onHomePage(primePageNr));
}
bool Relays::onHomePage(int primePageNr) {
  return (prime != 0 && prime % primePageNr == 0);
}
#endif