#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
  while (!Serial); 
  Serial.println("\nMemulai I2C Scanner...");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Memindai perangkat I2C...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Perangkat I2C ditemukan di alamat: 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      nDevices++;
    }
  }

  if (nDevices == 0) {
    Serial.println("Tidak ada perangkat I2C yang ditemukan.\n");
  } else {
    Serial.println("Selesai.\n");
  }

  delay(5000); // Ulangi pemindaian setiap 5 detik
}