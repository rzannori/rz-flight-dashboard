# RZ Flight Dashboard — parte hardware (registratori di volo)

L'app legge tre tipi di registrazione. Questa guida spiega come ottenerle e come **costruire il «GPS RZ»**, il registratore GPS + barometro a microSD compatibile con l'app.

| Sorgente | Cosa registra | File |
|---|---|---|
| **Trasmettitore / sensori Jeti** (regolatore, vario, tensioni, ecc.) | telemetria del motore e dell'alimentazione | `.log` grezzo o CSV |
| **SM Modellbau GPS-Logger** (commerciale) | posizione, velocità, vario, accelerazioni, a ~10 Hz | `.nmea` |
| **GPS RZ** (autocostruito, sotto) | posizione, velocità, quota barometrica, temperatura, a 1 Hz | `.csv` |

Per la **Polare** e la **Traiettoria 3D** serve almeno un GPS (SM o RZ). Per giudizio, salite a motore e batteria serve il log Jeti. Con entrambi, l'app li **unisce** (te lo chiede quando carichi il secondo file).

---

## 1. Jeti (telemetria)
1. Collega al ricevitore i sensori Jeti presenti sull'aliante (per esempio il regolatore MEZON, un MiVario/vario, i sensori di tensione e corrente).
2. Nel trasmettitore attiva la **registrazione della telemetria** su scheda SD (il nome del menu cambia con il modello di TX; guarda il manuale Jeti).
3. A casa togli la SD e copia il file `.log` del volo. Si apre con **Archivio › Dal computer** (o dal Drive).

## 2. SM Modellbau GPS-Logger
Si monta nell'aliante e registra su microSD file `.nmea`. Copiali sul PC e caricali come gli altri.

## 3. GPS RZ — costruzione

> **Stato:** il formato del file e la generazione delle righe sono verificati con l'app (vedi la prova a banco in fondo). Lo **schizzo Arduino non è stato compilato né provato su hardware reale**: collaudalo a terra prima di metterlo in volo.

### 3.1 Materiale
| Parte | Indicazione |
|---|---|
| Scheda | **Arduino Pro Mini 3,3 V / 8 MHz** (leggera, consigliata) oppure **ESP32** (più memoria) |
| GPS | modulo **u-blox NEO-M8N** (o NEO-6/7) a 3,3 V con antenna, tipo BN-220 o GY-GPSV3 |
| Barometro | **BMP280** (I²C, versione a 3,3 V) |
| Memoria | modulo **microSD** a 3,3 V (SPI) + scheda microSD ≤ 32 GB, formattata **FAT32** |
| Alimentazione | LiPo **1S** 3,7 V da 250–500 mAh + interruttore + connettore JST |
| Varie | LED + resistenza 220 Ω, cavetti sottili, guaina termorestringente, spugna, nastro biadesivo |
| Programmazione | adattatore **USB-seriale FTDI a 3,3 V** (per il Pro Mini) |

Consumo tipico circa 70–90 mA: una LiPo da 300 mAh dura qualche ora.

### 3.2 Collegamenti

**Arduino Pro Mini 3,3 V**
| Da | A |
|---|---|
| GPS **TX** | **D4** |
| GPS **RX** | D3 (facoltativo) |
| GPS VCC / GND | VCC (3,3 V) / GND |
| BMP280 SDA / SCL | **A4 / A5** |
| BMP280 VCC / GND | VCC (3,3 V) / GND (SDO a GND per l'indirizzo 0x76) |
| microSD CS | **D10** |
| microSD MOSI / MISO / SCK | **D11 / D12 / D13** |
| microSD VCC / GND | VCC (3,3 V) / GND |
| LED (con 220 Ω) | **D6** verso GND |
| LiPo + (dopo l'interruttore) / − | **RAW** / GND |

**ESP32 DevKit**: GPS TX → GPIO16, GPS RX → GPIO17; BMP280 SDA/SCL → GPIO21/22; microSD CS/MOSI/MISO/SCK → GPIO5/23/19/18; LED → GPIO2. Alimentalo con un regolatore a 3,3 V (per esempio HT7333 o MCP1700) dalla LiPo, oppure con un boost a 5 V sul pin VIN.

Tutto il circuito funziona a **3,3 V**: non collegare moduli a 5 V ai pin del Pro Mini 3,3 V.

### 3.3 Programmazione
1. Installa l'**Arduino IDE**. Per l'ESP32 aggiungi anche la sua scheda dal Gestore schede.
2. In *Gestione librerie* installa **TinyGPSPlus** (Mikal Hart) e **Adafruit BMP280 Library** (con *Adafruit Unified Sensor*).
3. Apri `hardware/rz-gps-logger/rz-gps-logger.ino` (il file `rzcsv.h` deve stare nella stessa cartella).
4. Scegli la scheda (*Arduino Pro Mini, 3,3 V 8 MHz, ATmega328P* oppure *ESP32 Dev Module*), la porta, e premi **Carica**.
5. Se l'AVR dà avvisi di memoria quasi piena, passa all'ESP32.

### 3.4 Primo avvio
- All'accensione il LED fa **1 lampeggio** = tutto bene, **2** = barometro non trovato, **3** = scheda SD non trovata (non registra).
- Con il **LED che lampeggia veloce** il GPS non ha ancora il fix; **un lampo ogni 5 secondi** = fix ottenuto. Aspetta il fix (1–5 minuti all'aperto) prima di lanciare.
- Ogni accensione crea un nuovo file `LOG0001.CSV`, `LOG0002.CSV`, … nella radice della SD.

### 3.5 Installazione nell'aliante
- **Antenna GPS** rivolta al cielo, lontana da fibra di carbonio e dalla zona del regolatore; tienila ad almeno 5–10 cm dalle antenne del ricevitore (disturbi) e dai cavi del motore.
- **Barometro** in un piccolo vano con un forellino per la pressione statica e una spugna all'interno: niente flusso diretto né sole, altrimenti la quota «balla».
- Fissa bene scheda e batteria (vibrazioni); l'**interruttore** deve essere raggiungibile da terra.
- Se spegni subito dopo l'atterraggio, aspetta qualche secondo: l'ultimo blocco di dati viene salvato ogni 5 secondi.

### 3.6 Dopo il volo
1. Togli la microSD e copia il file `.csv` sul PC o sul telefono.
2. Nell'app: **Archivio › Dal computer** e scegli il file. Il formato si riconosce da solo e il modello compare come «RZ GPS».
3. Per avere insieme motore e traiettoria carica prima il log Jeti e poi il CSV (o viceversa) e conferma l'**unione**.
4. **Salva in archivio** dalla Panoramica, scrivendo il modello.

### 3.7 Formato del file (per chi vuole costruirsi altro)
Intestazione e una riga al secondo:
```
date,time_utc,lat,lon,fix,sats,hdop,alt_baro_m,alt_gps_m,temp_c,speed_kmh,course_deg
2026-10-28,19:42:31,45.599158,9.204060,1,11,0.65,9.0,120.0,24.0,34.1,93.3
```
Prima del fix `lat`, `lon`, `alt_gps_m`, velocità e rotta restano **vuoti** e `date` può essere vuota o falsa (l'app usa la prima data valida dal 2020 in poi). La quota barometrica è relativa: l'app la azzera da sola sui primi campioni a terra.

### 3.8 Prova a banco
`rzcsv.h` produce le righe del file. Con quella funzione ho generato un volo simulato (`hardware/rz-gps-logger/esempio-uscita-simulata.csv`, 120 righe di volo + 8 senza fix) e l'ho caricato nell'app: è stato letto senza errori, con data e ora corrette e modello «RZ GPS».

### 3.9 Possibili miglioramenti
- **5–10 Hz:** configura il modulo u-blox (messaggio UBX-CFG-RATE) e porta la seriale a 38400 baud; il logger va poi adattato al nuovo passo.
- Sostituire il BMP280 con un **MS5611** (più preciso in quota).
- Cassetta stampata in 3D con il vano del barometro.

### 3.10 Sicurezza
Le LiPo vanno caricate con un caricabatterie adatto e mai lasciate incustodite. Non perforarle, non cortocircuitarle. Isola bene saldature e fili prima di chiudere la scatola.
