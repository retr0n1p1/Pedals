#include"hall.h"
#include"mem.h"


void process_hall(){
    unsigned int thrr = analogRead(thr);
    unsigned int brkk = analogRead(brk);

    thrr = constrain(thrr, mem[1], mem[0]);
    brkk = constrain(brkk, mem[5], mem[4]);

    Gamepad.xAxis(map(thrr, mem[0], mem[1], mem[3], mem[2]));
    Gamepad.yAxis(map(brkk, mem[4], mem[5], mem[7], mem[6]));
}
