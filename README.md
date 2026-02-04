# 🌱 Smart Vase - IoT Plant Watering System

**Sistema di irrigazione automatizzato basato su ESP32 con doppio display OLED, controllo remoto via Blynk e logica ibrida Sensore/Timer.**

> Progetto realizzato per il corso di Laurea in Ingegneria Informatica - Università degli Studi di Brescia.
> **Autori:** Sarti Matteo, Taiola Federico, Venturelli Davide.

![Project Status](https://img.shields.io/badge/Status-Completed-success)
![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![IoT](https://img.shields.io/badge/IoT-Blynk-green)

## 📖 Descrizione
Smart Vase è un sistema embedded progettato per la gestione autonoma di piante domestiche. Il dispositivo opera a batteria (6V) e utilizza un **ESP32** per monitorare l'umidità del terreno e attivare una pompa d'acqua.

Il punto di forza del progetto è la gestione avanzata dell'interfaccia utente (HMI) con **due display OLED** (gestiti risolvendo conflitti di indirizzi I²C) e la connettività Wi-Fi per la telemetria e il controllo remoto tramite app **Blynk**.

## ✨ Funzionalità Principali
*   **Dual Mode Irrigazione:**
    *   *Automatica:* Attivazione basata su soglia di umidità (sensore capacitivo).
    *   *Timer:* Irrigazione programmata a intervalli fissi.
*   **Doppio Display OLED:**
    *   Display 1 (Hardware I²C): Monitoraggio umidità in tempo reale.
    *   Display 2 (Software I²C): Info di stato e feedback visivo, risolvendo il conflitto di indirizzi `0x3C`.
*   **Algoritmo di Smoothing:** Filtraggio software dei dati analogici per evitare letture instabili.
*   **IoT & Telemetria:** Integrazione con Blynk per grafici storici e attivazione manuale remota.
*   **Efficienza Energetica:** Ottimizzato per alimentazione a batterie (4xAA).

## 🛠️ Hardware Utilizzato
| Componente | Specifiche | Note |
|:---|:---|:---|
| **MCU** | ESP32-WROOM-32 | DevKit V1 |
| **Sensore** | Capacitive Soil Moisture v1.2 | Resistente alla corrosione |
| **Display** | 2x OLED 0.96" (Driver SH1106) | Indirizzo 0x3C fisso |
| **Attuatore** | Relè 5V Optoisolato | Active-LOW |
| **Pompa** | Pompa sommergibile DC | 3V-5V |
| **Case** | Stampa 3D in PLA | Custom design |

## 🔌 Pinout e Collegamenti
Lo schema completo è disponibile nella cartella `/schematics`.

*   **Sensore Umidità:** Pin `G34` (ADC1)
*   **Display 1 (HW I²C):** `G27` (SDA), `G33` (SCL)
*   **Display 2 (SW I²C):** `G13` (SDA), `G14` (SCL)
*   **Relè Pompa:** Pin `G25`

## 💻 Librerie Richieste
Il firmware è sviluppato con Arduino IDE. Assicurati di installare le seguenti librerie:
*   `U8g2` (per la gestione grafica dei display OLED)
*   `Blynk` (per la connettività IoT)

## 📸 Galleria


---
Developed with ❤️ by Sarti Matteo, Taiola Federico e Venturelli Davide
