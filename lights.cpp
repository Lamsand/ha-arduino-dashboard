#include "lights.h"
#include "Arduino.h"
#include "Arduino_GigaDisplayTouch.h"
#include "Colors.h"
#include "Dashboard.h"
#include "config.h"
#include <ArduinoMqttClient.h>

extern int lastTouch;

#ifdef ENABLE_LIGHTS
/*  Lights::lampXimg = image of lamp X
    -  "Christmas lights"
    -  "Globe lamp"
    -  "Moonlamp"
    -  "Philips Hue"
*/

void Dashboard::moonlampImg(int xInput, int yInput, bool state) {
  if (state == HIGH) {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Moonlamp/moonlampHD.bin");
    } else {
      file = sd.open("Lights/Moonlamp/moonlampHL.bin");
    }
  } else {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Moonlamp/moonlampLD.bin");
    } else {
      file = sd.open("Lights/Moonlamp/moonlampLL.bin");
    }
  }
  if (!file)
    return;
  file.seek(4); // Skip the 4-byte header of the file
  int y = 0;
  const int h = 170;
  const int w = 162;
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
void Dashboard::globeLightImg(int xInput, int yInput, bool state) {
  if (state == HIGH) {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Globe lamp/globeHD.bin");
    } else {
      file = sd.open("Lights/Globe lamp/globeHL.bin");
    }
  } else {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Globe lamp/globeLD.bin");
    } else {
      file = sd.open("Lights/Globe lamp/globeLL.bin");
    }
  }
  if (!file)
    return;
  file.seek(4); // Skip the 4-byte header of the file
  int y = 0;
  const int h = 170;
  const int w = 100;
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
void Dashboard::PhilipsHueImg(int xInput, int yInput, bool state) {
  if (state == HIGH) {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Philips Hue/PhilipsHueHD.bin");
    } else {
      file = sd.open("Lights/Philips Hue/PhilipsHueHL.bin");
    }
  } else {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Philips Hue/PhilipsHueLD.bin");
    } else {
      file = sd.open("Lights/Philips Hue/PhilipsHueLL.bin");
    }
  }
  if (!file)
    return;
  file.seek(4); // Skip the 4-byte header of the file
  int y = 0;
  const int h = 170;
  const int w = 156;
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
void Dashboard::christmasLightsImg(int xInput, int yInput, bool state) {
  if (state == HIGH) {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Christmas lights/christmasLightsHD.bin");
    } else {
      file = sd.open("Lights/Christmas lights/christmasLightsHL.bin");
    }
  } else {
    if (publicBackg == BLACK) {
      file = sd.open("Lights/Christmas lights/christmasLightsLD.bin");
    } else {
      file = sd.open("Lights/Christmas lights/christmasLightsLL.bin");
    }
  }
  if (!file)
    return;
  file.seek(4); // Skip the 4-byte header of the file
  int y = 0;
  const int h = 90;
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

void Dashboard::homeLights() {
  homeEmpty(lights.x, lights.y, lights.w, lights.h);
}
void Dashboard::homeLightsImg() {
  globeLightImg(lights.x + lights.w / 2, lights.y + lights.h / 2, HIGH);
}

void Dashboard::detailLights() {
  if (lights.lampEnabled[0]) {
    // Lamp 1
    display.fillRoundRect(lights.lampCo[0][0], lights.lampCo[0][1],
                          lights.lampCo[0][2], lights.lampCo[0][3], 10,
                          publicBackg);
    display.setTextColor(publicTEXT);
    display.setTextSize(2);
    display.setCursor(19 + lights.lampCo[0][0], 19 + lights.lampCo[0][1]);
    display.print(lights.lampName[0]);
  }
  if (lights.lampEnabled[1]) {
    // Lamp 2
    display.fillRoundRect(lights.lampCo[1][0], lights.lampCo[1][1],
                          lights.lampCo[1][2], lights.lampCo[1][3], 10,
                          publicBackg);
    display.setTextColor(publicTEXT);
    display.setTextSize(2);
    display.setCursor(19 + lights.lampCo[1][0], 19 + lights.lampCo[1][1]);
    display.print(lights.lampName[1]);
  }
  if (lights.lampEnabled[2]) {
    // Lamp 3
    display.fillRoundRect(lights.lampCo[2][0], lights.lampCo[2][1],
                          lights.lampCo[2][2], lights.lampCo[2][3], 10,
                          publicBackg);
    display.setTextColor(publicTEXT);
    display.setTextSize(2);
    display.setCursor(19 + lights.lampCo[2][0], 19 + lights.lampCo[2][1]);
    display.print(lights.lampName[2]);
  }
  if (lights.lampEnabled[3]) {
    // Lamp 4
    display.fillRoundRect(lights.lampCo[3][0], lights.lampCo[3][1],
                          lights.lampCo[3][2], lights.lampCo[3][3], 10,
                          publicBackg);
    display.setTextColor(publicTEXT);
    display.setTextSize(2);
    display.setCursor(19 + lights.lampCo[3][0], 19 + lights.lampCo[3][1]);
    display.print(lights.lampName[3]);
  }
  if (lights.lampEnabled[4]) {
    // Lamp 5
    display.fillRoundRect(lights.lampCo[4][0], lights.lampCo[4][1],
                          lights.lampCo[4][2], lights.lampCo[4][3], 10,
                          publicBackg);
    display.setTextColor(publicTEXT);
    display.setTextSize(2);
    display.setCursor(19 + lights.lampCo[4][0], 19 + lights.lampCo[4][1]);
    display.print(lights.lampName[4]);
  }
  if (lights.lampEnabled[5]) {
    // Lamp 6
    display.fillRoundRect(lights.lampCo[5][0], lights.lampCo[5][1],
                          lights.lampCo[5][2], lights.lampCo[5][3], 10,
                          publicBackg);
    display.setTextColor(publicTEXT);
    display.setTextSize(2);
    display.setCursor(19 + lights.lampCo[5][0], 19 + lights.lampCo[5][1]);
    display.print(lights.lampName[5]);
  }
}
void Dashboard::lightBr(int br) {
  display.drawRoundRect(299, 39, 202, 282, 51, publicTEXT);
  display.fillRoundRect(300, 40, 200, 280, 50, publicBackg);
  if (br > 33) {
    display.fillRoundRect(305, 40 + 275 - 270 * br / 100, 190, 270 * br / 100,
                          45, YELLOW);
  } else if (br != 0) {
    display.fillRoundRect(305, 40 + 275 - 270 * 33 / 100, 190, 270 * 33 / 100,
                          45, YELLOW);
    display.fillRoundRect(305, 45, 190, 270 * (100 - br) / 100, 45,
                          publicBackg);
  }
  display.setTextSize(3);
  if (br < 30) {
    display.setTextColor(publicTEXT);
    display.setCursor(375, 40 + 270 * (100 - br) / 200 - 11);
    if (br < 10) {
      display.setCursor(384, 40 + 270 * (100 - br) / 200 - 11);
    }
  } else {
    display.setTextColor(darkYELLOW);
    display.setCursor(375, 45 + 270 - 270 * br / 200 - 11);
    if (br == 100) {
      display.setCursor(366, 45 + 270 - 270 * br / 200 - 11);
    }
  }
  display.print(br);
  display.print("%");
}
void Dashboard::lightSw() {
  display.drawRoundRect(299, 339, 202, 102, 51, publicTEXT);
  display.fillRoundRect(300, 340, 200, 100, 50, publicBackg);
  // fillArc(400, 390 , 45, 90, 30, 5, publicTEXT);
  display.fillCircle(400, 390, 30, publicTEXT);
  display.fillCircle(400, 390, 25, publicBackg);
  fillArc(400, 390, -45, 30, 40, 20, publicBackg);
  display.fillRoundRect(397, 355, 6, 30, 2, publicTEXT);
}

void Dashboard::lightRefresh(int lampnumber) {
  if (lights.lampEnabled[lampnumber - 1]) {
    if (lights.lampImg[lampnumber - 1] == "Christmas lights") {
      christmasLightsImg((lights.lampCo[lampnumber - 1][0] +
                          lights.lampCo[lampnumber - 1][2] / 2),
                         (lights.lampCo[lampnumber - 1][1] +
                          lights.lampCo[lampnumber - 1][3] / 2 + 14),
                         lights.lampState[lampnumber - 1]);
    } else if (lights.lampImg[lampnumber - 1] == "Globe lamp") {
      globeLightImg((lights.lampCo[lampnumber - 1][0] +
                     lights.lampCo[lampnumber - 1][2] / 2),
                    (lights.lampCo[lampnumber - 1][1] +
                     lights.lampCo[lampnumber - 1][3] / 2 + 14),
                    lights.lampState[lampnumber - 1]);
    } else if (lights.lampImg[lampnumber - 1] == "Moonlamp") {
      moonlampImg((lights.lampCo[lampnumber - 1][0] +
                   lights.lampCo[lampnumber - 1][2] / 2),
                  (lights.lampCo[lampnumber - 1][1] +
                   lights.lampCo[lampnumber - 1][3] / 2 + 14),
                  lights.lampState[lampnumber - 1]);
    } else if (lights.lampImg[lampnumber - 1] == "Philips Hue") {
      PhilipsHueImg((lights.lampCo[lampnumber - 1][0] +
                     lights.lampCo[lampnumber - 1][2] / 2),
                    (lights.lampCo[lampnumber - 1][1] +
                     lights.lampCo[lampnumber - 1][3] / 2 + 14),
                    lights.lampState[lampnumber - 1]);
    }
  }
}

void Lights::reconfigureCoordinates() {
  if (lampEnabled[5]) {
    lampCo[0][0] = 1;
    lampCo[0][1] = 1;
    lampCo[0][2] = SCREEN_W / 3 - 1;
    lampCo[0][3] = SCREEN_H / 2 - 1;
    lampCo[1][0] = SCREEN_W / 3 + 1;
    lampCo[1][1] = 1;
    lampCo[1][2] = SCREEN_W / 3 - 1;
    lampCo[1][3] = SCREEN_H / 2 - 1;
    lampCo[2][0] = 2 * SCREEN_W / 3;
    lampCo[2][1] = 1;
    lampCo[2][2] = SCREEN_W / 3;
    lampCo[2][3] = SCREEN_H / 2 - 1;
    lampCo[3][0] = 1;
    lampCo[3][1] = SCREEN_H / 2 + 1;
    lampCo[3][2] = SCREEN_W / 3 - 1;
    lampCo[3][3] = SCREEN_H / 2 - 2;
    lampCo[4][0] = SCREEN_W / 3 + 1;
    lampCo[4][1] = SCREEN_H / 2 + 1;
    lampCo[4][2] = SCREEN_W / 3 - 1;
    lampCo[4][3] = SCREEN_H / 2 - 2;
    lampCo[5][0] = 2 * SCREEN_W / 3;
    lampCo[5][1] = SCREEN_H / 2 + 1;
    lampCo[5][2] = SCREEN_W / 3;
    lampCo[5][3] = SCREEN_H / 2 - 2;
  } else if (lampEnabled[4]) {
    lampCo[0][0] = 1;
    lampCo[0][1] = 1;
    lampCo[0][2] = SCREEN_W / 3 - 1;
    lampCo[0][3] = SCREEN_H / 2 - 1;
    lampCo[1][0] = SCREEN_W / 3 + 1;
    lampCo[1][1] = 1;
    lampCo[1][2] = SCREEN_W / 3 - 1;
    lampCo[1][3] = SCREEN_H / 2 - 1;
    lampCo[2][0] = 2 * SCREEN_W / 3;
    lampCo[2][1] = 1;
    lampCo[2][2] = SCREEN_W / 3;
    lampCo[2][3] = SCREEN_H / 2 - 1;
    lampCo[3][0] = 1;
    lampCo[3][1] = SCREEN_H / 2 + 1;
    lampCo[3][2] = SCREEN_W / 2 - 1;
    lampCo[3][3] = SCREEN_H / 2 - 2;
    lampCo[4][0] = SCREEN_W / 2 + 1;
    lampCo[4][1] = SCREEN_H / 2 + 1;
    lampCo[4][2] = SCREEN_W / 2 - 2;
    lampCo[4][3] = SCREEN_H / 2 - 2;
  } else if (lampEnabled[3]) {
    lampCo[0][0] = 1;
    lampCo[0][1] = 1;
    lampCo[0][2] = SCREEN_W / 2 - 1;
    lampCo[0][3] = SCREEN_H / 2 - 1;
    lampCo[1][0] = SCREEN_W / 2 + 1;
    lampCo[1][1] = 1;
    lampCo[1][2] = SCREEN_W / 2 - 2;
    lampCo[1][3] = SCREEN_H / 2 - 1;
    lampCo[2][0] = 1;
    lampCo[2][1] = SCREEN_H / 2 + 1;
    lampCo[2][2] = SCREEN_W / 2 - 1;
    lampCo[2][3] = SCREEN_H / 2 - 2;
    lampCo[3][0] = SCREEN_W / 2 + 1;
    lampCo[3][1] = SCREEN_H / 2 + 1;
    lampCo[3][2] = SCREEN_W / 2 - 2;
    lampCo[3][3] = SCREEN_H / 2 - 2;
  } else if (lampEnabled[2]) {
    lampCo[0][0] = 1;
    lampCo[0][1] = 1;
    lampCo[0][2] = SCREEN_W / 2 - 1;
    lampCo[0][3] = SCREEN_H / 2 - 1;
    lampCo[1][0] = SCREEN_W / 2 + 1;
    lampCo[1][1] = 1;
    lampCo[1][2] = SCREEN_W / 2 - 2;
    lampCo[1][3] = SCREEN_H / 2 - 1;
    lampCo[2][0] = 1;
    lampCo[2][1] = SCREEN_H / 2 + 1;
    lampCo[2][2] = SCREEN_W - 2;
    lampCo[2][3] = SCREEN_H / 2 - 2;
  } else if (lampEnabled[1]) {
    lampCo[0][0] = 1;
    lampCo[0][1] = 1;
    lampCo[0][2] = SCREEN_W - 2;
    lampCo[0][3] = SCREEN_H / 2 - 1;
    lampCo[1][0] = 1;
    lampCo[1][1] = SCREEN_H / 2 + 1;
    lampCo[1][2] = SCREEN_W - 2;
    lampCo[1][3] = SCREEN_H / 2 - 2;
  } else if (lampEnabled[0]) {
    lampCo[0][0] = 1;
    lampCo[0][1] = 1;
    lampCo[0][2] = SCREEN_W - 2;
    lampCo[0][3] = SCREEN_H - 2;
  }
}
void Lights::mqtt(const String &topic, const String &message,
                  bool &newHomeInfo) {
  Lights &lights = *this;
  String normalizedMessage = message;
  if (topic.startsWith("lights/")) {
    if (normalizedMessage != "Switch") {
      if (topic.startsWith("lights/lamp1")) {
        if (topic == "lights/lamp1") {
          if (normalizedMessage == "off") {
            lights.lampState[0] = 0;
            lights.lampBrightness[0] = 0;
          } else {
            lights.lampState[0] = 1;
            lights.lampBrightness[0] = normalizedMessage.toInt() * 100 / 255;
          }
          lights.lampChange[0] = HIGH;
        }
        if (topic == "lights/lamp1/name") {
          lights.lampName[0] = normalizedMessage;
        }
        if (topic == "lights/lamp1/on-off") {
          if (normalizedMessage == "off") {
            lights.lampOnOff[0] = 0;
          } else {
            lights.lampOnOff[0] = 1;
          }
        }
        if (topic == "lights/lamp1/enabled") {
          if (normalizedMessage == "on") {
            lights.lampEnabled[0] = 1;
          } else {
            lights.lampEnabled[0] = 0;
          }
          lights.reconfigureCoordinates();
        }
        if (topic == "lights/lamp1/image") {
          lights.lampImg[0] = normalizedMessage;
          if (normalizedMessage == "Custom") {
            lights.lampCstmImg[0] = HIGH;
          } else {
            lights.lampCstmImg[0] = LOW;
          }
        }
        if (topic == "lights/lamp1/image/custom") {
          if (lights.lampCstmImg[0]) {
            lights.lampImg[0] = normalizedMessage;
          }
        }
      }
      if (topic.startsWith("lights/lamp2")) {
        if (topic == "lights/lamp2") {
          if (normalizedMessage == "off") {
            lights.lampState[1] = 0;
            lights.lampBrightness[1] = 0;
          } else {
            lights.lampState[1] = 1;
            lights.lampBrightness[1] = normalizedMessage.toInt() * 100 / 255;
          }
          lights.lampChange[1] = HIGH;
        }
        if (topic == "lights/lamp2/name") {
          lights.lampName[1] = normalizedMessage;
        }
        if (topic == "lights/lamp2/on-off") {
          if (normalizedMessage == "off") {
            lights.lampOnOff[1] = 0;
          } else {
            lights.lampOnOff[1] = 1;
          }
        }
        if (topic == "lights/lamp2/enabled") {
          if (normalizedMessage == "on") {
            lights.lampEnabled[1] = 1;
          } else {
            lights.lampEnabled[1] = 0;
          }
          lights.reconfigureCoordinates();
        }
        if (topic == "lights/lamp2/image") {
          lights.lampImg[1] = normalizedMessage;
          if (normalizedMessage == "Custom") {
            lights.lampCstmImg[1] = HIGH;
          } else {
            lights.lampCstmImg[1] = LOW;
          }
        }
        if (topic == "lights/lamp2/image/custom") {
          if (lights.lampCstmImg[1]) {
            lights.lampImg[1] = normalizedMessage;
          }
        }
      }
      if (topic.startsWith("lights/lamp3")) {
        if (topic == "lights/lamp3") {
          if (normalizedMessage == "off") {
            lights.lampState[2] = 0;
            lights.lampBrightness[2] = 0;
          } else {
            lights.lampState[2] = 1;
            lights.lampBrightness[2] = normalizedMessage.toInt() * 100 / 255;
          }
          lights.lampChange[2] = HIGH;
        }
        if (topic == "lights/lamp3/name") {
          lights.lampName[2] = normalizedMessage;
        }
        if (topic == "lights/lamp3/on-off") {
          if (normalizedMessage == "off") {
            lights.lampOnOff[2] = 0;
          } else {
            lights.lampOnOff[2] = 1;
          }
        }
        if (topic == "lights/lamp3/enabled") {
          if (normalizedMessage == "on") {
            lights.lampEnabled[2] = 1;
          } else {
            lights.lampEnabled[2] = 0;
          }
          lights.reconfigureCoordinates();
        }
        if (topic == "lights/lamp3/image") {
          lights.lampImg[2] = normalizedMessage;
          if (normalizedMessage == "Custom") {
            lights.lampCstmImg[2] = HIGH;
          } else {
            lights.lampCstmImg[2] = LOW;
          }
        }
        if (topic == "lights/lamp3/image/custom") {
          if (lights.lampCstmImg[2]) {
            lights.lampImg[2] = normalizedMessage;
          }
        }
      }
      if (topic.startsWith("lights/lamp4")) {
        if (topic == "lights/lamp4") {
          if (normalizedMessage == "off") {
            lights.lampState[3] = 0;
            lights.lampBrightness[3] = 0;
          } else {
            lights.lampState[3] = 1;
            lights.lampBrightness[3] = normalizedMessage.toInt() * 100 / 255;
          }
          lights.lampChange[3] = HIGH;
        }
        if (topic == "lights/lamp4/name") {
          lights.lampName[3] = normalizedMessage;
        }
        if (topic == "lights/lamp4/on-off") {
          if (normalizedMessage == "off") {
            lights.lampOnOff[3] = 0;
          } else {
            lights.lampOnOff[3] = 1;
          }
        }
        if (topic == "lights/lamp4/enabled") {
          if (normalizedMessage == "on") {
            lights.lampEnabled[3] = 1;
          } else {
            lights.lampEnabled[3] = 0;
          }
          lights.reconfigureCoordinates();
        }
        if (topic == "lights/lamp4/image") {
          lights.lampImg[3] = normalizedMessage;
          if (normalizedMessage == "Custom") {
            lights.lampCstmImg[3] = HIGH;
          } else {
            lights.lampCstmImg[3] = LOW;
          }
        }
        if (topic == "lights/lamp4/image/custom") {
          if (lights.lampCstmImg[3]) {
            lights.lampImg[3] = normalizedMessage;
          }
        }
      }
      if (topic.startsWith("lights/lamp5")) {
        if (topic == "lights/lamp5") {
          if (normalizedMessage == "off") {
            lights.lampState[4] = 0;
            lights.lampBrightness[4] = 0;
          } else {
            lights.lampState[4] = 1;
            lights.lampBrightness[4] = normalizedMessage.toInt() * 100 / 255;
          }
          lights.lampChange[4] = HIGH;
        }
        if (topic == "lights/lamp5/name") {
          lights.lampName[4] = normalizedMessage;
        }
        if (topic == "lights/lamp5/on-off") {
          if (normalizedMessage == "off") {
            lights.lampOnOff[4] = 0;
          } else {
            lights.lampOnOff[4] = 1;
          }
        }
        if (topic == "lights/lamp5/enabled") {
          if (normalizedMessage == "on") {
            lights.lampEnabled[4] = 1;
          } else {
            lights.lampEnabled[4] = 0;
          }
          lights.reconfigureCoordinates();
        }
        if (topic == "lights/lamp5/image") {
          lights.lampImg[4] = normalizedMessage;
          if (normalizedMessage == "Custom") {
            lights.lampCstmImg[4] = HIGH;
          } else {
            lights.lampCstmImg[4] = LOW;
          }
        }
        if (topic == "lights/lamp5/image/custom") {
          if (lights.lampCstmImg[4]) {
            lights.lampImg[4] = normalizedMessage;
          }
        }
      }
      if (topic.startsWith("lights/lamp6")) {
        if (topic == "lights/lamp6") {
          if (normalizedMessage == "off") {
            lights.lampState[5] = 0;
            lights.lampBrightness[5] = 0;
          } else {
            lights.lampState[5] = 1;
            lights.lampBrightness[5] = normalizedMessage.toInt() * 100 / 255;
          }
          lights.lampChange[5] = HIGH;
        }
        if (topic == "lights/lamp6/name") {
          lights.lampName[5] = normalizedMessage;
        }
        if (topic == "lights/lamp6/on-off") {
          if (normalizedMessage == "off") {
            lights.lampOnOff[5] = 0;
          } else {
            lights.lampOnOff[5] = 1;
          }
        }
        if (topic == "lights/lamp6/enabled") {
          if (normalizedMessage == "on") {
            lights.lampEnabled[5] = 1;
          } else {
            lights.lampEnabled[5] = 0;
          }
          lights.reconfigureCoordinates();
        }
        if (topic == "lights/lamp6/image") {
          lights.lampImg[5] = normalizedMessage;
          if (normalizedMessage == "Custom") {
            lights.lampCstmImg[5] = HIGH;
          } else {
            lights.lampCstmImg[5] = LOW;
          }
        }
        if (topic == "lights/lamp6/image/custom") {
          if (lights.lampCstmImg[5]) {
            lights.lampImg[5] = normalizedMessage;
          }
        }
      }
    }
  }
}
void Lights::newInfo(Dashboard &dashboard, const String &page,
                     const int *primes, int homePage) {
  if (lampChange[0] || lampChange[1] || lampChange[2] || lampChange[3] ||
      lampChange[5] || lampChange[4]) {
    if (page.startsWith("detailLights")) {
      if (lampChange[0]) {
        dashboard.lightRefresh(1);
      }
      if (lampChange[1]) {
        dashboard.lightRefresh(2);
      }
      if (lampChange[2]) {
        dashboard.lightRefresh(3);
      }
      if (lampChange[3]) {
        dashboard.lightRefresh(4);
      }
      if (lampChange[4]) {
        dashboard.lightRefresh(5);
      }
      if (lampChange[5]) {
        dashboard.lightRefresh(6);
      }
      if (page.startsWith("detailLights/") == HIGH) {
        dashboard.lightSw();
        if (page.endsWith("lamp1") == HIGH) {
          dashboard.lightBr(lampBrightness[0]);
        } else if (page.endsWith("lamp2") == HIGH) {
          dashboard.lightBr(lampBrightness[1]);
        } else if (page.endsWith("lamp3") == HIGH) {
          dashboard.lightBr(lampBrightness[2]);
        } else if (page.endsWith("lamp4") == HIGH) {
          dashboard.lightBr(lampBrightness[3]);
        } else if (page.endsWith("lamp5") == HIGH) {
          dashboard.lightBr(lampBrightness[4]);
        } else if (page.endsWith("lamp6") == HIGH) {
          dashboard.lightBr(lampBrightness[5]);
        }
      }
    }
    lampChange[0] = LOW;
    lampChange[1] = LOW;
    lampChange[2] = LOW;
    lampChange[3] = LOW;
    lampChange[4] = LOW;
    lampChange[5] = LOW;
  }
}
bool Lights::touchHandler(Dashboard &dashboard, MqttClient &mqttClient,
                          Arduino_GigaDisplayTouch &touchDetector, int touch_x,
                          int touch_y, String &page) {
  bool handled = LOW;
  uint8_t contacts;
  GDTpoint_t points[5];
  if (page == "detailLights") {
    handled = HIGH;
    if (lampEnabled[0]) {
      if (touch_x > lampCo[0][0] && touch_x < lampCo[0][0] + lampCo[0][2] &&
          touch_y > lampCo[0][1] &&
          touch_y < lampCo[0][1] + lampCo[0][3]) { // Lamp 1
        if (lampOnOff[0]) {
          mqttClient.beginMessage("lights/lamp1");
          mqttClient.print("Switch");
          mqttClient.endMessage();
        } else {
          contacts = touchDetector.getTouchPoints(points);
          while (contacts == 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          while (contacts > 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          if (lastTouch + 600 < millis()) {
            page = "detailLights/lamp1";
            dashboard.lightSw();
            dashboard.lightBr(lampBrightness[0]);
          } else {
            mqttClient.beginMessage("lights/lamp1");
            mqttClient.print("Switch");
            mqttClient.endMessage();
          }
        }
      }
    }
    if (lampEnabled[1]) {
      if (touch_x > lampCo[1][0] && touch_x < lampCo[1][0] + lampCo[1][2] &&
          touch_y > lampCo[1][1] &&
          touch_y < lampCo[1][1] + lampCo[1][3]) { // Lamp 2
        if (lampOnOff[1]) {
          mqttClient.beginMessage("lights/lamp2");
          mqttClient.print("Switch");
          mqttClient.endMessage();
        } else {
          contacts = touchDetector.getTouchPoints(points);
          while (contacts == 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          while (contacts > 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          if (lastTouch + 600 < millis()) {
            page = "detailLights/lamp2";
            dashboard.lightSw();
            dashboard.lightBr(lampBrightness[1]);
          } else {
            mqttClient.beginMessage("lights/lamp2");
            mqttClient.print("Switch");
            mqttClient.endMessage();
          }
        }
      }
    }
    if (lampEnabled[2]) {
      if (touch_x > lampCo[2][0] && touch_x < lampCo[2][0] + lampCo[2][2] &&
          touch_y > lampCo[2][1] &&
          touch_y < lampCo[2][1] + lampCo[2][3]) { // Lamp 3
        if (lampOnOff[2]) {
          mqttClient.beginMessage("lights/lamp3");
          mqttClient.print("Switch");
          mqttClient.endMessage();
        } else {
          contacts = touchDetector.getTouchPoints(points);
          while (contacts == 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          while (contacts > 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          if (lastTouch + 600 < millis()) {
            page = "detailLights/lamp3";
            dashboard.lightSw();
            dashboard.lightBr(lampBrightness[2]);
          } else {
            mqttClient.beginMessage("lights/lamp3");
            mqttClient.print("Switch");
            mqttClient.endMessage();
          }
        }
      }
    }
    if (lampEnabled[3]) {
      if (touch_x > lampCo[3][0] && touch_x < lampCo[3][0] + lampCo[3][2] &&
          touch_y > lampCo[3][1] &&
          touch_y < lampCo[3][1] + lampCo[3][3]) { // Lamp 4
        if (lampOnOff[3]) {
          mqttClient.beginMessage("lights/lamp4");
          mqttClient.print("Switch");
          mqttClient.endMessage();
        } else {
          contacts = touchDetector.getTouchPoints(points);
          while (contacts == 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          while (contacts > 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          if (lastTouch + 600 < millis()) {
            page = "detailLights/lamp4";
            dashboard.lightSw();
            dashboard.lightBr(lampBrightness[3]);
          } else {
            mqttClient.beginMessage("lights/lamp4");
            mqttClient.print("Switch");
            mqttClient.endMessage();
          }
        }
      }
    }
    if (lampEnabled[4]) {
      if (touch_x > lampCo[4][0] && touch_x < lampCo[4][0] + lampCo[4][2] &&
          touch_y > lampCo[4][1] &&
          touch_y < lampCo[4][1] + lampCo[4][3]) { // Lamp 5
        if (lampOnOff[4]) {
          mqttClient.beginMessage("lights/lamp5");
          mqttClient.print("Switch");
          mqttClient.endMessage();
        } else {
          contacts = touchDetector.getTouchPoints(points);
          while (contacts == 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          while (contacts > 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          if (lastTouch + 600 < millis()) {
            page = "detailLights/lamp5";
            dashboard.lightSw();
            dashboard.lightBr(lampBrightness[4]);
          } else {
            mqttClient.beginMessage("lights/lamp5");
            mqttClient.print("Switch");
            mqttClient.endMessage();
          }
        }
      }
    }
    if (lampEnabled[5]) {
      if (touch_x > lampCo[5][0] && touch_x < lampCo[5][0] + lampCo[5][2] &&
          touch_y > lampCo[5][1] &&
          touch_y < lampCo[5][1] + lampCo[5][3]) { // Lamp 6
        if (lampOnOff[5]) {
          mqttClient.beginMessage("lights/lamp6");
          mqttClient.print("Switch");
          mqttClient.endMessage();
        } else {
          contacts = touchDetector.getTouchPoints(points);
          while (contacts == 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          while (contacts > 0) {
            contacts = touchDetector.getTouchPoints(points);
            delay(20);
          }
          if (lastTouch + 600 < millis()) {
            page = "detailLights/lamp6";
            dashboard.lightSw();
            dashboard.lightBr(lampBrightness[5]);
          } else {
            mqttClient.beginMessage("lights/lamp6");
            mqttClient.print("Switch");
            mqttClient.endMessage();
          }
        }
      }
    }
  } else if (page.startsWith("detailLights/") == HIGH) {
    handled = HIGH;
    String k = page;
    k.replace("detailLights/", "");
    Serial.println(k);
    if ((touch_x < 300 || touch_x > 500) ||
        (touch_y < 40 || touch_y > 440)) { // Return
      Serial.println("return");
      page = "detailLights";
      dashboard.fillScreen(dashboard.publicAllBackg);
      dashboard.detailLights();
      dashboard.lightRefresh(1);
      dashboard.lightRefresh(2);
      dashboard.lightRefresh(3);
      dashboard.lightRefresh(4);
      dashboard.lightRefresh(5);
      dashboard.lightRefresh(6);
    }
    if (touch_x > 300 && touch_x < 500 && touch_y > 340 &&
        touch_y < 440) { // O/I button clicked
      mqttClient.beginMessage("lights/" + k);
      mqttClient.print("Switch");
      mqttClient.endMessage();
    }
  }
  return handled;
}
void Lights::setCoordinates(int *lightsCo) {
  x = lightsCo[0];
  y = lightsCo[1];
  w = lightsCo[2];
  h = lightsCo[3];
  prime = lightsCo[4];
}
bool Lights::clicked(int touch_x, int touch_y, int primePageNr) {
  return (touch_x > x && touch_x < x + w && touch_y > y && touch_y < y + h &&
          onHomePage(primePageNr));
}
bool Lights::onHomePage(int primePageNr) {
  return (prime != 0 && prime % primePageNr == 0);
}
#endif