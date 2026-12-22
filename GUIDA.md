# RZ Flight Dashboard — guida d'uso e installazione (v2.0)

Analizza i log di volo dei veleggiatori RC. Funziona **offline**, nessun account: i dati restano sul tuo dispositivo (o sul tuo Google Drive, se lo colleghi).

## 1. Installare l'app

Indirizzo: **https://rzannori.github.io/rz-flight-dashboard/**

**PC (Windows, Mac, Linux) — Chrome o Edge**
1. Apri l'indirizzo nel browser.
2. Nella barra dell'indirizzo premi l'icona **Installa** (monitor con freccia), oppure menu ⋮ › *Installa RZ Flight Dashboard*.
3. L'app si apre in una finestra propria e crea il collegamento sul desktop / menu Start.
- In alternativa scarica `index.html` e aprilo con doppio clic: funziona anche così, senza installare.

**iPhone / iPad — Safari** (solo Safari)
1. Apri l'indirizzo in Safari.
2. Tocca **Condividi** (quadrato con freccia) › **Aggiungi alla schermata Home** › *Aggiungi*.

**Android — Chrome**
1. Apri l'indirizzo in Chrome.
2. Menu ⋮ › **Installa app** (o *Aggiungi a schermata Home*).

**Aggiornamenti.** L'app si aggiorna da sola: chiudila del tutto e riaprila (a volte due volte). In alto, accanto al titolo, c'è il numero di versione. Se l'icona sul PC resta vecchia, disinstalla e reinstalla l'app.

## 2. Uso in breve

**Pagina iniziale**
- **Archivio** (manopola): *Tutti i voli salvati*, *Da Google Drive* (log nella cartella «RZ Dati / voli»), *Dal computer* (apri un file), *Prova la demo*, e i tuoi **modelli** con il numero di voli.
- **Set up** (in basso a sinistra), lingue IT/EN/FR (in alto a destra), **Vai all'app**.

**Formati letti** (riconosciuti da soli): log Jeti `.log` grezzo o CSV, file NMEA dell'SM Modellbau GPS, CSV del GPS RZ. Un log Jeti e un log GPS dello stesso volo si **uniscono** (te lo chiede l'app).

**Pagine** (colonna a sinistra su PC, barra in basso su telefono; **Home** riporta alla pagina iniziale)
- **Panoramica**: KPI, grafico quota con le salite a motore. Pulsante **Salva in archivio**.
- **Analisi volo**: finestre a fisarmonica (una aperta alla volta): Indice di volo, Racconto del volo, Riepilogo, Termiche, Fasi, Salite a motore. Pulsante *Stampa / PDF*.
- **Grafico**: scegli le variabili (pulsante *Variabili*), salva i grafici come report.
- **Tabella**, **Polare** (velocità/sink, finesse massima), **Traiettoria 3D** (colore = vario, vento stimato, riproduzione).

**Archivio** (dalla pagina iniziale)
- *Voli salvati*: tocca la riga o **Apri**; spunta 2–4 voli per il **confronto**; ✕ elimina.
- *Modelli*, *Cartella e salvataggio*, *Confronto*, *Andamento nel tempo*.
- **Salvare un volo**: Panoramica › *Salva in archivio*, scegli il modello e dove (PC e/o Drive).

**Google Drive.** Archivio › Da Google Drive › *Collega*. Si usa la cartella «RZ Dati / voli». Il permesso dura 1 ora ma l'app lo rinnova da sola all'apertura (serve essere già entrati in Google nel browser). **Cartella sul PC**: il browser chiede di riconfermare l'accesso a ogni apertura (scegli «Consenti a ogni visita» se compare).

**Set up** (dalla pagina iniziale): *Costruttore di report*, *Aspetto* (lingua, tema, animazioni, colori, pagina iniziale all'avvio), *Copia di sicurezza* (esporta/importa impostazioni), *Interruttori fasi* (assegna i canali degli interruttori alle fasi di volo).

## 3. Se qualcosa non va
- **Vedo la versione vecchia**: chiudi del tutto l'app e riaprila; controlla il numero di versione in alto.
- **Drive chiede di ricollegarsi**: premi *Collega Google Drive*; in fondo alla finestra del Drive c'è una riga di diagnostica da inviare per capire il motivo.
- **Cartella sul PC «Riconnetti»**: è il browser che chiede conferma; usa il Drive se vuoi evitarlo.

## 4. Parte hardware
Registratori di volo (Jeti, SM Modellbau GPS) e costruzione del **GPS RZ** con Arduino, GPS u-blox, barometro e microSD: vedi **[HARDWARE.md](HARDWARE.md)** (con schema dei collegamenti, schizzo Arduino in `hardware/rz-gps-logger/` e installazione nell'aliante).
