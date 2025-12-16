#include <Arduino.h>
#include <ArduTFLite.h>
#include "model.h"

// put function declarations here:
constexpr int kTensorArenaSize = 2000;
alignas(16) uint8_t tensor_arena[kTensorArenaSize];

void setup() {
  // put your setup code here, to run once:
  Serial1.begin(9600);
  pinMode(22,OUTPUT);

  if(!modelInit(model_tflite, tensor_arena, kTensorArenaSize)) {
    Serial.println("Model initialization failed!");
    while(1);
  } 
}

void loop() {
  // put your main code here, to run repeatedly:
  int sensorValue = analogRead(26);
  int sensorValue2 = analogRead(27);

  modelSetInput(sensorValue/2, 0);
  modelSetInput(sensorValue2/2, 1);

  if(!modelRunInference()) {
    Serial.println("Model invocation failed!");
    while(1);
  }

  float y = modelGetOutput(0);


  Serial1.println(y);
  if(y>0.6){
    digitalWrite(22,HIGH);
  } else {
    digitalWrite(22,LOW);
  } 

  delay(100);

}
