#include <HX711_ADC.h>

// Sesuaikan pin DOUT dan SCK dengan rangkaian Anda
const int HX711_dout = 6;
const int HX711_sck = 7;

HX711_ADC LoadCell(HX711_dout, HX711_sck);

float calibrationValue = 420.0;   // Ganti dengan hasil kalibrasi Anda
float beratSatuBenda = 50.0;      // Contoh berat 1 benda/mobil (gram)
float ambangNol = 10.0;           // Abaikan fluktuasi kecil di bawah ambang ini

unsigned long tPrint = 0;
const unsigned long intervalCetak = 500;

void setup() {
  Serial.begin(57600);
  delay(10);

  LoadCell.begin();
  unsigned long stabilizingtime = 2000; // Waktu stabilisasi awal (ms)
  boolean tareSaatMulai = true;         // Otomatis tare (nol-kan) saat nyala
  LoadCell.start(stabilizingtime, tareSaatMulai);

  if (LoadCell.getTareTimeoutFlag()) {
    Serial.println("Timeout tare, cek kabel HX711 dan pin.");
  } else {
    LoadCell.setCalFactor(calibrationValue);
    Serial.println("HX711_ADC siap. Kirim 't' untuk tare ulang.");
  }
}

void loop() {
  static boolean dataSiap = false;

  // Panggil update() sesering mungkin di loop() agar sampel baru terbaca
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

    dataSiap = false;
    tPrint = millis();
  }

  // Kirim huruf 't' lewat Serial Monitor untuk tare tanpa memblokir loop()
  if (Serial.available() > 0) {
    char perintah = Serial.read();
    if (perintah == 't') {
      LoadCell.tareNoDelay();
    }
  }

  if (LoadCell.getTareStatus()) {
    Serial.println("Tare selesai.");
  }
}

