#include "hidjoystickrptparser.h"

#include <Servo.h>
Servo myservo;
JoystickReportParser::JoystickReportParser(JoystickEvents *evt) :
joyEvents(evt),
oldHat(0xDE),
oldButtons(0) {
        for (uint8_t i = 0; i < RPT_GEMEPAD_LEN; i++)
                oldPad[i] = 0xD;
}

void motor(uint8_t power, uint8_t direction) {
        power = (power*2)-128;
        if (power < 0) power*=-1;
        if (direction == 2) {
          digitalWrite(4, LOW);
          digitalWrite(5, HIGH);
          analogWrite(3, power);
        }
        if (direction == 0) {
          digitalWrite(4, HIGH);
          digitalWrite(5, LOW);
          analogWrite(3, power);
        }
        if (direction == 1) {
          digitalWrite(4, LOW);
          digitalWrite(5, LOW);
          analogWrite(3,0);}
}
void servo(uint8_t angle) {
        myservo.attach(6);
        angle = map(angle, 255, 0, 70, 110);
        myservo.write(angle); 
        delay(250);
}

void JoystickReportParser::Parse(USBHID *hid, bool is_rpt_id, uint8_t len, uint8_t *buf) {
        bool match = true;

        // Checking if there are changes in report since the method was last called
        for (uint8_t i = 0; i < RPT_GEMEPAD_LEN; i++)
                if (buf[i] != oldPad[i]) {
                        match = false;
                        break;
                }

        // Calling Game Pad event handler
        if (!match && joyEvents) {
                joyEvents->OnGamePadChanged((const GamePadEventData*)buf);

                for (uint8_t i = 0; i < RPT_GEMEPAD_LEN; i++) oldPad[i] = buf[i];
        }

        uint8_t hat = buf[5];
        // Calling Hat Switch event handler
        if (hat != oldHat && joyEvents) {
                joyEvents->OnHatSwitch(hat);
                oldHat = hat;
        }

        uint16_t buttons = (0x0000 | buf[6]);
        buttons <<= 4;
        buttons |= (buf[5] >> 4);
        uint16_t changes = (buttons ^ oldButtons);

        // Calling Button Event Handler for every button changed
        if (changes) {
                
                oldButtons = buttons;
        }
}

void JoystickEvents::OnGamePadChanged(const GamePadEventData *evt) {
  uint8_t side;
        if (evt->Rz >=134) 
          {side=0;}
        if (evt->Rz <=120) 
          {side=2;}
        if (evt->Rz <134 && evt->Rz>120)
          {side=1;}//    forward-0/backward-255
        motor(evt->Rz, side);
        if (evt->X == 16)
          servo(0);
        if (evt->X == 32)
        servo(255);
        if (evt->X == 16+32)
        servo(127);
}
void JoystickEvents::OnHatSwitch(uint8_t hat) {
        servo(hat);
}
