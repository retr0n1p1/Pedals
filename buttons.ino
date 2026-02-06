#include"mem.h"
#include"buttons.h"

void process_buttons(){
  bool flag1 = 0, flag2 = 0;

  if(analogRead(rBt) < mem[8])
    flag1 = 1;    

  if(analogRead(lBt) < mem[9])
    flag2 = 1;
  
  if (flag1 && flag2){
    Gamepad.press(3);
    Gamepad.release(1);
    Gamepad.release(2);
  }
  else if(flag1){
    Gamepad.press(1);
    Gamepad.release(2);
    Gamepad.release(3);
  }
  else if(flag2){
    Gamepad.press(2);
    Gamepad.release(1);
    Gamepad.release(3);
  } else{
    Gamepad.release(1);
    Gamepad.release(2);
    Gamepad.release(3);
  }
}
