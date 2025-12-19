#include <Servo.h>

// C++ code
//

//global variables
int f0Pos = 0;
int f1Pos = 0;
bool funcSelect = 0;
bool f1Dir = 0;

//build objects
Servo servoF0;
Servo servoF1;

void setup()
{
  Serial.begin(9600);
  //attach objects
  servoF0.attach(9, 500, 2500);
  servoF1.attach(10, 500, 2500);
  
  //assign pinModes
  pinMode(7, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(A0, INPUT);
  servoF0.write(f0Pos);
  Serial.print("f0Pos = ");
  Serial.println(f0Pos);
}

void loop()
{
  //Function select button
  bool readFuncButton = digitalRead(7);
  if(readFuncButton == 0){
    if(funcSelect == 0){
      funcSelect = 1;
    } else {
        funcSelect = 0;
    }
    Serial.print("funcSelect = ");
    Serial.println(funcSelect);
    delay(200);
  }
  
  //func 0
  if(funcSelect == 0){
  	bool func0Button = digitalRead(3);
    if(func0Button == 0){
      if(f1Dir == 0){
      	f0Pos = f0Pos - 15;
      } else{
      	f0Pos = f0Pos + 15;
      }
      if(f0Pos == 0){
      	f1Dir = 0;
      } else if(f1Pos == 180){
      	f1Dir = 0;
      }
      servoF0.write(f0Pos);
      Serial.print("f0Pos = ");
      Serial.println(f0Pos);
      delay(200);
    }
    
  }
  
  //func 1 pot value range from 0 - 1023
  if(funcSelect == 1){
  	int potValue = analogRead(A0);
  	
    Serial.print("potValue = ");
    Serial.println(potValue);
  	delay(500);
  }
 
}