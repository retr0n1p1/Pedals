#include"HID-Project.h"
#include<EEPROM.h>

#define calib 0

#define thr A2
#define brk A1

#define rBt A0
#define lBt A3

#define mThrMax 30
#define mThrMin 0
#define mBrkMax 30
#define mBrkMin 0

#define check 228

unsigned int mem[12]{
  1024, 0, 65534, 0,
  1024, 0, 65534, 0,
  100, 100,
  0, 0
};

bool flag1 = 0, flag2 = 0;
unsigned int thrr = 0, brkk = 0;

const int Addres[12]{
  0,  10, 20, 30, // thrPotMax, thrPotMin, thrOutMax, thrOutMin
  40, 50, 60, 70, // brkPotMax, brkPotMin, brkOutMax, brkOutMin
  80, 90,         // rBt lBt
  100, 110        // msc firstWrite
};

void printMenu() {
  Serial.println("Выберите режим работы:");
  Serial.println("1 - Вывод текущих значений в порт");
  Serial.println("2 - Калибровка газа");
  Serial.println("3 - Калибровка тормоза");
  Serial.println("4 - Калибровка правой кнопки");
  Serial.println("5 - Калибровка левой кнопки");
  Serial.println("6 - Режим MSC");
}

void executeMode(int mode){
  if (mode == 1){
    Serial.println(F("Вывожу текущие значения, для остановки напишите c"));
    String input = "";
    while(1){
      if(Serial.available() > 0){
        input = Serial.readStringUntil('\n');
        input.trim();
      }
      if(input == "c") break;
      Serial.print(analogRead(thr));
      Serial.print("  ");
      Serial.print(analogRead(brk));
      Serial.print("  ");
      Serial.print(analogRead(rBt));
      Serial.print("  ");
      Serial.println(analogRead(lBt));
      delay(100);
    }
    printMenu();
  }
  if (mode == 2){
    Serial.println("Калибровка газа, текущие параметры: ");
    Serial.print("thrPotMax & thrPotMin: ");
    Serial.print(mem[0]);
    Serial.print(" ");
    Serial.println(mem[1]);

    Serial.print("thrOutMax & thrOutMin: ");
    Serial.print(mem[2]);
    Serial.print(" ");
    Serial.println(mem[3]);
    Serial.println("Для изменение введите все новые значения по порядку, для отмены введите c ");
    int cou = 0;
    String input = "";
    while(1){
      if (Serial.available() > 0){
        input = Serial.readStringUntil('\n');
        input.trim();
      }
      if (input == "c") break;
      if (input.length() > 0 && isDigit(input[0])){
        int temp = input.toInt();
        mem[cou] = temp;
        EEPROM.put(Addres[cou], temp);
        cou++;
        input = "";
        Serial.println("Записано ");
      }
      if (cou == 4) break;
    }
    printMenu();
  }
  if (mode == 3){
    Serial.println("Калибровка тормоза, текущие параметры: ");
    Serial.print("brkPotMax & brkPotMin: ");
    Serial.print(mem[4]);
    Serial.print(" ");
    Serial.println(mem[5]);

    Serial.print("brkOutMax & brkOutMin: ");
    Serial.print(mem[6]);
    Serial.print(" ");
    Serial.println(mem[7]);
    Serial.println("Для изменение введите все новые значения по порядку, для отмены введите c ");
    int cou = 0;
    String input = "";
    while(1){
      if (Serial.available() > 0){
        input = Serial.readStringUntil('\n');
        input.trim();
      }
      if (input == "c") break;
      if (input.length() > 0 && isDigit(input[0])){
        int temp = input.toInt();
        mem[cou+4] = temp;
        EEPROM.put(Addres[cou+4], temp);
        cou++;
        input = "";
        Serial.println("Записано ");
      }
      if (cou == 4) break;
    }
    printMenu();
  }
  if (mode == 4){
    Serial.println("Калибровка правой кнопки, текущий порог: ");
    Serial.println(mem[8]);
    Serial.println("Для изменение введите новое значение, для отмены введите c ");
    String input = "";
    while(1){
      if (Serial.available() > 0){
        input = Serial.readStringUntil('\n');
        input.trim();
      }
      if (input == "c") break;
      if (input.length() > 0 && isDigit(input[0])){
        int temp = input.toInt();
        mem[8] = temp;
        EEPROM.put(Addres[8], temp);
        Serial.println("Записано ");
        break;
      }
    }
    printMenu();
  }
  if (mode == 5){
    Serial.println("Калибровка левой кнопки, текущий порог: ");
    Serial.println(mem[9]);
    Serial.println("Для изменение введите новое значение, для отмены введите c ");
    String input = "";
    while(1){
      if (Serial.available() > 0){
        input = Serial.readStringUntil('\n');
        input.trim();
      }
      if (input == "c") break;
      if (input.length() > 0 && isDigit(input[0])){
        int temp = input.toInt();
        mem[9] = temp;
        EEPROM.put(Addres[9], temp);
        Serial.println("Записано ");
        break;
      }
    }
    printMenu();
  }
  if (mode == 6){
    Serial.println("Режим MSC, на данный момент: ");
    Serial.println(mem[10]);
    Serial.println("Для изменение введите новое значение, для отмены введите c ");
    String input = "";
    while(1){
      if (Serial.available() > 0){
        input = Serial.readStringUntil('\n');
        input.trim();
      }
      if (input == "c") break;
      if (input.length() > 0 && isDigit(input[0])){
        int temp = input.toInt();
        mem[10] = temp;
        EEPROM.put(Addres[10], temp);
        Serial.println("Записано ");
        break;
      }
    }
    printMenu();
  }
}

void parseUserInput(String input) {
  if (input.length() == 1 && isDigit(input[0])) {
    int mode = input.toInt();
    
    if (mode >= 1 && mode <= 6) {
      Serial.print(F("Выбран режим "));
      Serial.println(mode);
      executeMode(mode);
    } else {
      Serial.println(F("Ошибка: режим должен быть от 1 до 6"));
      printMenu();
    }
  } else {
    Serial.println(F("Ошибка: введите одну цифру от 1 до 6"));
    printMenu();
  }
}

void writeAll(){
  for(size_t i = 0; i<11; i++){
    EEPROM.put(Addres[i], mem[i]);
  }  
  EEPROM.put(Addres[11], check);
}

void readAll(){
  for(size_t i = 0; i<11; i++)
    EEPROM.get(Addres[i], mem[i]);
}

void setup(){
  Serial.begin(9600);
  Gamepad.begin();
  EEPROM.get(Addres[11], mem[11]);
  if(mem[11] != check) writeAll(); 
  else readAll();
  printMenu();
}

void loop(){
  if (Serial.available() > 0){
    String inputt = Serial.readStringUntil('\n');
    inputt.trim();
    parseUserInput(inputt);
  }
  thrr = analogRead(thr);
  brkk = analogRead(brk);
  thrr = constrain(thrr, mem[1], mem[0]);
  brkk = constrain(brkk, mem[5], mem[4]);
  if (mem[10] == 1){
    Gamepad.xAxis(map(thrr, mem[1], mem[0], mThrMin, mThrMax));
    Gamepad.yAxis(map(brkk, mem[5], mem[4], mBrkMin, mBrkMax));
  }
  else{ 
    Gamepad.xAxis(map(thrr, mem[0], mem[1], mem[3], mem[2]));
    Gamepad.yAxis(map(brkk, mem[4], mem[5], mem[7], mem[6]));
  }
  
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
    
  Gamepad.write();
  flag1 = 0;
  flag2 = 0;
}






