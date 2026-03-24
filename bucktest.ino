#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219_input(0x40);
Adafruit_INA219 ina219_output(0x41);

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Wire.setClock(10000);
  
  if (!ina219_input.begin()) {
    Serial.println("INA219 #1 NOT FOUND.");
    while(1);
  }
  if (!ina219_output.begin()) {
    Serial.println("INA219 #2 NOT FOUND.");
    while(1);
  }
  Serial.println("Vin_V,Iin_mA,Pin_mW,Vout_V,Iout_mA,Pout_mW,Efficiency_%");
}

void loop() {
  float vin  = ina219_input.getBusVoltage_V();
  float iin  = ina219_input.getCurrent_mA();
  float pin  = vin * iin;

  float vout = ina219_output.getBusVoltage_V();
  float iout = abs(ina219_output.getCurrent_mA()); // abs() fixes negative
  float pout = vout * iout;

  float eff = 0;
  if (pin > 0) eff = (pout / pin) * 100.0;

  Serial.print(vin);   Serial.print(",");
  Serial.print(iin);   Serial.print(",");
  Serial.print(pin);   Serial.print(",");
  Serial.print(vout);  Serial.print(",");
  Serial.print(iout);  Serial.print(",");
  Serial.print(pout);  Serial.print(",");
  Serial.println(eff);

  delay(1000);
}