#include <HX711_ADC.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Sesuaikan pin DOUT dan SCK dengan rangkaian Anda
const int HX711_dout = 7;
const int HX711_sck = 6;

// Alamat I2C LCD 16x2 umumnya 0x27 (atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711_ADC LoadCell(HX711_dout, HX711_sck);

float calibrationValue = 420.0;   // Ganti dengan hasil kalibrasi Anda
float beratSatuBenda = 50.0;      // Berat 1 benda/mobil (gram)
float ambangNol = 10.0;           // Abaikan fluktuasi kecil di bawah ambang ini
float bebanKalibrasi = 100.0;     // Ganti sesuai berat benda acuan saat kalibrasi (gram)

bool modeKalibrasi = false;
unsigned long tPrint = 0;
const unsigned long intervalCetak = 500;

void tampilLCD(const char* baris1, const char* baris2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(baris1);
  lcd.setCursor(0, 1);
  lcd.print(baris2);
}

void setup() {
  Serial.begin(57600);
  delay(10);

  lcd.init();
  lcd.backlight();
  tampilLCD("HX711_ADC Siap", "Stabilisasi...");

  LoadCell.begin();
  unsigned long stabilizingtime = 2000;
  boolean tareSaatMulai = true;
  LoadCell.start(stabilizingtime, tareSaatMulai);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek kabel HX711 dan pin.");
    tampilLCD("Error HX711", "Cek kabel/pin");
  } else {
    LoadCell.setCalFactor(calibrationValue);
    Serial.println("Siap. Kirim 't' = tare, 'r' = kalibrasi dengan beban acuan.");
    tampilLCD("Timbangan Siap", "t=Tare r=Kalibr");
  }
}

void loop() {
  static boolean dataSiap = false;

  if (LoadCell.update()) {
    dataSiap = true;
  }

  if (dataSiap && (millis() - tPrint >= intervalCetak)) {
    float beratTotal = LoadCell.getData();

    if (beratTotal < ambangNol) {
      beratTotal = 0.0;
    }

    int jumlahBenda = round(beratTotal / beratSatuBenda);

    Serial.print("Berat Total: ");
    Serial.print(beratTotal, 1);
    Serial.print(" g | Jumlah Benda: ");
    Serial.println(jumlahBenda);

    if (!modeKalibrasi) {
      char strBerat[8];
      dtostrf(beratTotal, 6, 1, strBerat);

      char line1[17];
      char line2[17];
      snprintf(line1, sizeof(line1), "Berat:%s g", strBerat);
      snprintf(line2, sizeof(line2), "Jumlah: %d", jumlahBenda);
      tampilLCD(line1, line2);
    }

    dataSiap = false;
    tPrint = millis();
  }

  // 't' = tare ulang, 'r' = kalibrasi memakai bebanKalibrasi di atas timbangan
  if (Serial.available() > 0) {
    char perintah = Serial.read();
    if (perintah == 't') {
      LoadCell.tareNoDelay();
      tampilLCD("Tare ulang...", "Jangan sentuh");
    } else if (perintah == 'r') {
      modeKalibrasi = true;
      tampilLCD("Kalibrasi...", "Tunggu sebentar");
      LoadCell.refreshDataSet();
      calibrationValue = LoadCell.getNewCalibration(bebanKalibrasi);
      LoadCell.setCalFactor(calibrationValue);
      modeKalibrasi = false;

      Serial.print("Calibration factor baru: ");
      Serial.println(calibrationValue, 2);

      char strCal[9];
      dtostrf(calibrationValue, 7, 1, strCal);

      char calLine[17];
      snprintf(calLine, sizeof(calLine), "Cal:%s", strCal);
      tampilLCD("Kalibrasi Selesai", calLine);
      tPrint = millis() + 1500;
    }
  }

  if (LoadCell.getTareStatus()) {
    Serial.println("Tare selesai.");
    tampilLCD("Tare selesai", "Siap menimbang");
  }
}