# 🌱 Smart Vase - IoT Plant Watering System

**Sistema di irrigazione embedded IoT con alimentazione ibrida, monitoraggio avanzato via doppio display OLED e controllo remoto tramite piattaforma Blynk.**

> Progetto realizzato per il corso di Sistemi Elettronici Digitali - Università degli Studi di Brescia (UniBS).
> **Autori:** Sarti Matteo, Taiola Federico, Venturelli Davide.

![Project Status](https://img.shields.io/badge/Status-Completed-success)
![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![IoT](https://img.shields.io/badge/IoT-Blynk-green)

## 📖 Descrizione
**Smart Vase** è un ecosistema embedded progettato per l'automazione domestica. Il sistema integra la gestione idraulica e la telemetria ambientale in un case unico stampato in 3D, caratterizzato da un design a doppio vano (serbatoio acqua inferiore e alloggiamento pianta superiore).

Il cuore tecnologico è basato su **ESP32**, scelto per le capacità di calcolo dual-core necessarie a gestire simultaneamente la logica di controllo, i flussi grafici dei display e la connettività Wi-Fi senza latenze.

## ✨ Funzionalità Principali
*   **Logica Ibrida di Irrigazione:** 
    *   *Automatica (Feedback Loop):* Attivazione basata su soglia di umidità rilevata in tempo reale.
    *   *Programmata (Timer):* Irrigazione a intervalli regolari impostabili dall'utente.
*   **HMI Avanzata (Doppio OLED):** Visualizzazione separata per telemetria (Umidità %) e stato del sistema (Wi-Fi, Modalità, Autori).
*   **Dual-Bus Software I2C:** Utilizzo della tecnica di *Bit-banging* per gestire due display OLED con indirizzo hardware identico (`0x3C`) su bus indipendenti.
*   **Robustezza del Segnale:** Algoritmo di *Smoothing* (media mobile su 30 campioni) per eliminare il rumore nelle letture ADC.
*   **Alimentazione Ibrida Isolata:** Separazione della rail logica (USB) dalla rail di potenza (Batterie) per evitare reset dovuti a cali di tensione (*Brownout*).

## 🛠️ Hardware Utilizzato
| Componente | Specifiche | Note |
|:---|:---|:---|
| **MCU** | ESP32-WROOM-32 | Architettura Dual-Core |
| **Display** | 2x OLED 0.96" (SH1106) | Gestione via Software I2C |
| **Sensore** | Capacitivo v1.2 | Collegato ad ADC1 (G34) |
| **Alimentazione** | Ibrida (USB 5V + 4xAA 6V) | Masse in comune (GND) |
| **Attuatore** | Relè 5V Optoisolato | Logica Active-LOW |
| **Meccanica** | Stampa 3D (PLA) | Case a 3 livelli con vano tecnico |

## 🔌 Pinout e Collegamenti
L'architettura dei pin è stata ottimizzata per evitare conflitti con il modulo Wi-Fi interno.

*   **Sensore Umidità:** Pin `G34` (ADC1 - obbligatorio per uso Wi-Fi)
*   **Display 1 (Software I2C):** `G27` (SDA), `G33` (SCL)
*   **Display 2 (Software I2C):** `G13` (SDA), `G14` (SCL)
*   **Relè Pompa:** Pin `G25` (Active-LOW)
*   **LED RGB:** `G16` (R), `G17` (G), `G5` (B)
*   **Pulsanti:** `G23` (Programma), `G32` (Manuale) - *Internal Pull-up*

## ⚙️ Calibrazione e Demo
Per fini dimostrativi in sede d'esame, il sistema include una costante temporale accelerata:
*   **Configurazione Demo:** 1 Giorno = 60 secondi.
*   **Taratura Sensore:** Range mappato tra 3200 (Secco) e 1200 (Umido) a 12-bit.
*   **Dosaggio Volumetrico:** Erogazione fissa di 30ml basata su portata pompa di 600ml/min (3 sec. di attivazione).

## 💻 Software e Librerie
Il progetto richiede l'uso di Arduino IDE e le seguenti librerie:
*   `U8g2` (Gestione grafica OLED)
*   `Blynk` (Protocollo IoT e Cloud)
*   `WiFi.h` & `Wire.h` (Comunicazione di sistema)

---
Developed with ❤️ by Sarti Matteo, Taiola Federico e Venturelli Davide
