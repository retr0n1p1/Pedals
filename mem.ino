#include<EEPROM.h>
#include"mem.h"

#define check 228

unsigned int mem[11]{
  1024, 0, 65534, 0,
  1024, 0, 65534, 0,
  100, 100,
  0
};

const int Addres[11]{
  0,  10, 20, 30, // thrPotMax, thrPotMin, thrOutMax, thrOutMin
  40, 50, 60, 70, // brkPotMax, brkPotMin, brkOutMax, brkOutMin
  80, 90,         // rBt lBt
  100        // msc firstWrite
};

void writeAll(){
  for(size_t i = 0; i<10; i++){
    EEPROM.put(Addres[i], mem[i]);
  }
  EEPROM.put(Addres[10], check);
}

void readAll(){
  for(size_t i = 0; i<10; i++)
    EEPROM.get(Addres[i], mem[i]);
}

void memInit(){
  EEPROM.get(Addres[10], mem[10]);
  if(mem[10] != check) writeAll();
  else readAll();
}
