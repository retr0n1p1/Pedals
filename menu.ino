#include<EEPROM.h>
#include"mem.h"
#include"menu.h"

void printMenu() {
  Serial.println("Выберите режим работы:");
  Serial.println("1 - Вывод текущих значений в порт");
  Serial.println("2 - Калибровка газа");
  Serial.println("3 - Калибровка тормоза");
  Serial.println("4 - Калибровка правой кнопки"); 
  Serial.println("5 - Калибровка левой кнопки");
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
}

void parseUserInput(String input) {
  if (input.length() == 1 && isDigit(input[0])) {
    int mode = input.toInt();

    if (mode >= 1 && mode < 6) {
      Serial.print(F("Выбран режим "));
      Serial.println(mode);
      executeMode(mode);
    } else {
      Serial.println(F("Ошибка: режим должен быть от 1 до 5"));
      printMenu();
    }
  } else {
    Serial.println(F("Ошибка: введите одну цифру от 1 до 5"));
    printMenu();
  }
}

void checkSerial(){
  if (Serial.available() > 0){
    String inputt = Serial.readStringUntil('\n');
    inputt.trim();
    parseUserInput(inputt);
  }
}
