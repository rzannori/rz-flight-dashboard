/*
  RZ GPS Logger — registratore di volo per alianti RC compatibile con RZ Flight Dashboard.
  Scrive su microSD un file CSV a 1 Hz (LOG0001.CSV, LOG0002.CSV, ...) nel formato letto dall'app:
    date,time_utc,lat,lon,fix,sats,hdop,alt_baro_m,alt_gps_m,temp_c,speed_kmh,course_deg

  Schede supportate (scegli con #define sotto):
    - Arduino Pro Mini / Nano 3,3 V (ATmega328, GPS su SoftwareSerial)
    - ESP32 (GPS su Serial2)
  Librerie (Gestione librerie di Arduino IDE): TinyGPSPlus (Mikal Hart), Adafruit BMP280 Library
  (+ Adafruit Unified Sensor). SD e SPI sono incluse.

  ATTENZIONE: scritto seguendo il formato dell'app e verificato solo come generazione del CSV (vedi
  HARDWARE.md); non è stato provato su hardware reale. Provalo a terra prima del primo volo.
*/
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <TinyGPSPlus.h>
#include "rzcsv.h"

// ---- scelta scheda ---------------------------------------------------------------------------
#if defined(ESP32)
  #define PIN_SD_CS   5
  #define PIN_LED     2
  #define GPS_RX_PIN  16          // RX2 dell'ESP32  <-  TX del GPS
  #define GPS_TX_PIN  17
  HardwareSerial &gpsSerial = Serial2;
#else                              // AVR (Pro Mini / Nano)
  #include <SoftwareSerial.h>
  #define PIN_SD_CS   10
  #define PIN_LED     6
  SoftwareSerial gpsSerial(4, 3);  // RX=D4 (<- TX del GPS), TX=D3 (-> RX del GPS, facoltativo)
#endif
static const unsigned long GPS_BAUD = 9600;     // default dei moduli u-blox NEO-6/7/8
static const unsigned long LOG_PERIOD_MS = 1000; // 1 Hz (come il "GPS RZ")

TinyGPSPlus gps;
Adafruit_BMP280 bmp;                 // I2C 0x76 o 0x77
File logFile;
bool bmpOk = false, sdOk = false;
unsigned long tLast = 0, tFlush = 0, tBoot = 0;
double pressRef = 1013.25;            // hPa: la quota "baro" è relativa; l'app la azzera a terra

void ledBlink(int n) { for (int i = 0; i < n; i++) { digitalWrite(PIN_LED, HIGH); delay(120); digitalWrite(PIN_LED, LOW); delay(160); } }

bool openNextFile() {
  char name[16];
  for (int i = 1; i < 10000; i++) {
    snprintf(name, sizeof name, "LOG%04d.CSV", i);
    if (!SD.exists(name)) { logFile = SD.open(name, FILE_WRITE); break; }
  }
  if (!logFile) return false;
  logFile.println(RZ_CSV_HEADER); logFile.flush();
  return true;
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  tBoot = millis();
#if defined(ESP32)
  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
#else
  gpsSerial.begin(GPS_BAUD);
#endif
  Wire.begin();
  bmpOk = bmp.begin(0x76) || bmp.begin(0x77);
  if (bmpOk) bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2, Adafruit_BMP280::SAMPLING_X16,
                             Adafruit_BMP280::FILTER_X4, Adafruit_BMP280::STANDBY_MS_1);
  sdOk = SD.begin(PIN_SD_CS) && openNextFile();
  // Diagnostica con il LED: 1 lampeggio = tutto ok, 2 = manca il barometro, 3 = manca la SD (non registra)
  if (!sdOk) ledBlink(3); else if (!bmpOk) ledBlink(2); else ledBlink(1);
}

void loop() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());
  unsigned long now = millis();
  if (now - tLast < LOG_PERIOD_MS) return;
  tLast += LOG_PERIOD_MS; if (now - tLast > 5 * LOG_PERIOD_MS) tLast = now;    // recupero dopo ritardi

  int fix = (gps.location.isValid() && gps.location.age() < 3000) ? 1 : 0;
  int yy = 0, mo = 0, dd = 0, hh, mi, ss;
  if (gps.date.isValid() && gps.time.isValid()) { yy = gps.date.year(); mo = gps.date.month(); dd = gps.date.day();
                                                  hh = gps.time.hour(); mi = gps.time.minute(); ss = gps.time.second(); }
  else { unsigned long s = (now - tBoot) / 1000; hh = (s / 3600) % 24; mi = (s / 60) % 60; ss = s % 60; }   // ora "finta" finché manca il GPS
  double ab = NAN, tc = NAN;
  if (bmpOk) { ab = bmp.readAltitude(pressRef); tc = bmp.readTemperature(); }
  char line[160];
  rzFormatLine(line, sizeof line, yy, mo, dd, hh, mi, ss,
               fix ? gps.location.lat() : NAN, fix ? gps.location.lng() : NAN, fix,
               gps.satellites.isValid() ? (int)gps.satellites.value() : 0,
               gps.hdop.isValid() ? gps.hdop.hdop() : NAN, ab,
               gps.altitude.isValid() ? gps.altitude.meters() : NAN, tc,
               gps.speed.isValid() ? gps.speed.kmph() : NAN, gps.course.isValid() ? gps.course.deg() : NAN);
  if (sdOk) { logFile.println(line); if (now - tFlush > 5000) { logFile.flush(); tFlush = now; } }
  digitalWrite(PIN_LED, fix ? ((now / 1000) % 5 == 0) : ((now / 250) % 2));   // fix: lampo breve ogni 5 s; senza fix: lampeggio veloce
}
