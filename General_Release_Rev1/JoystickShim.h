// Minimal shim to support Joystick.setControllerData(controllerData)
// by forwarding values to the included Pincab_Controller library.

#pragma once

#include <stdint.h>
#include "Pincab_Controller.h"

// Structure expected by legacy sketches
typedef struct dataForController_t {
  uint8_t nudgex;      // X axis (0..255)
  uint8_t nudgey;      // Y axis (0..255)
  int8_t  plungez;     // Z axis (-127..127 or 0..127)
  int8_t  plungezrot;  // RZ axis (-127..127 or 0..127)
  bool    JButton1On;
  bool    JButton2On;
  bool    JButton3On;
  bool    JButton4On;
  bool    JButton5On;
  bool    JButton6On;
  bool    JButton7On;
  bool    JButton8On;
  bool    JButton9On;   // new: supports B8
  bool    JButton10On;  // new: supports B9
  bool    JButton11On;  // new: supports B10
} dataForController_t;

class JoystickShim {
public:
  inline void setControllerData(const dataForController_t &c) {
    // Map struct fields to HID state via Pincab_Controller
    Pincab_Controller.setXAxis((int8_t)c.nudgex);
    Pincab_Controller.setYAxis((int8_t)c.nudgey);
    Pincab_Controller.setZAxis((int8_t)c.plungez);
    Pincab_Controller.setZAxisRotation((int8_t)c.plungezrot);

    Pincab_Controller.setButton(0, c.JButton1On ? 1 : 0);
    Pincab_Controller.setButton(1, c.JButton2On ? 1 : 0);
    Pincab_Controller.setButton(2, c.JButton3On ? 1 : 0);
    Pincab_Controller.setButton(3, c.JButton4On ? 1 : 0);
    Pincab_Controller.setButton(4, c.JButton5On ? 1 : 0);
    Pincab_Controller.setButton(5, c.JButton6On ? 1 : 0);
    Pincab_Controller.setButton(6, c.JButton7On ? 1 : 0);
    Pincab_Controller.setButton(7, c.JButton8On ? 1 : 0);
    Pincab_Controller.setButton(8, c.JButton9On ? 1 : 0);
    Pincab_Controller.setButton(9, c.JButton10On ? 1 : 0);
    Pincab_Controller.setButton(10, c.JButton11On ? 1 : 0);

    Pincab_Controller.sendState();
  }
};

extern JoystickShim Joystick;
