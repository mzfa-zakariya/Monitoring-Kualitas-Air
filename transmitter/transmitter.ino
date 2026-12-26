#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensorTDS = A0;
int sensorPH = A1;

float tdsValue, phValue;
float tdsCalibrationFactor = 0.5;

float voltPH7 = 2.50; // Tegangan PO di buffer pH 7, ganti dengan hasil pengukuranmu
float voltPH4 = 3.03; // Tegangan PO di buffer pH 4, ganti dengan hasil pengukuranmu


void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Monitoring Air");
  delay(2000);
}

void loop() {

  int tdsRaw = analogRead(sensorTDS);
  int phRaw = analogRead(sensorPH);

  float tdsVoltage = tdsRaw * (5.0 / 1023.0);
  float phVoltage = phRaw * (5.0 / 1023.0);

  tdsValue = tdsVoltage * tdsCalibrationFactor * 1000;
  phValue = 7.0 + (phVoltage - voltPH7) * (4.0 - 7.0) / (voltPH4 - voltPH7);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("TDS: ");
  lcd.print(tdsValue);
  lcd.print(" ppm");

  lcd.setCursor(0, 1);
  lcd.print("pH: ");
  lcd.print(phValue);

  kirimData(tdsValue, phValue);

  delay(2000);
}

void kirimData(float tds, float ph) {
  Serial.print("TDS:"); 
  Serial.print(tds);
  Serial.print(",pH:");
  Serial.print(ph);
}
