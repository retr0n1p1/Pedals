#include"HID-Project.h"

#include"menu.h"
#include"mem.h"
#include"buttons.h"
#include"hall.h"

// connections
#define thr A2
#define brk A1

#define rBt A0
#define lBt A3

void setup(){
  Serial.begin(9600);
  Gamepad.begin();
  memInit();

  printMenu();
}

void loop(){
  checkSerial();

  process_hall();
  process_buttons();
    
  Gamepad.write();
}

