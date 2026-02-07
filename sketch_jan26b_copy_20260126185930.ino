/*************************************************************
 * PROGETTO: SMART VASE - AUTO-IRRIGATORE IoT (SED)
 * VERSIONE: 15.1 - LAYOUT FINALE OTTIMIZZATO
 * DESCRIZIONE: Intro centrate, Monitor con icone spaziate correttamente
 *************************************************************/

#define BLYNK_TEMPLATE_ID "TMPL4m5RJ4xr-"
#define BLYNK_TEMPLATE_NAME "IrrigatoreUni"
#define BLYNK_AUTH_TOKEN "WA5KQeks_a22N8uOVOM6UtOB7wrfdRNc"
#define BLYNK_PRINT Serial 

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <U8g2lib.h>
#include <Wire.h>

// --- CONFIGURAZIONE DISPLAY ---
// Display 1 (Sinistra): SCL=33, SDA=27
U8G2_SH1106_128X64_NONAME_F_SW_I2C display1(U8G2_R0, 33, 27, U8X8_PIN_NONE); 
// Display 2 (Destra): SCL=14, SDA=13
U8G2_SH1106_128X64_NONAME_F_SW_I2C display2(U8G2_R0, 14, 13, U8X8_PIN_NONE);

#define PIN_SOIL_SENSOR 34
#define PIN_RELE 25
#define PIN_BTN_PROGRAMMA 23
#define PIN_BTN_MANUALE 32
#define PIN_RGB_R 16
#define PIN_RGB_G 17
#define PIN_RGB_B 5

char ssid[] = "Suuus";
char pass[] = "qazwsxedc";

const unsigned long UNITA_TEMPO = 60000; 
const int SOIL_DRY = 3200;
const int SOIL_WET = 1200;
const float VOL_ML = 30.0;
const float PORTATA_ML_MIN = 600.0;
const int SOGLIA_SECCO = 30;

int umiditaPct = 0;
int intervalloGiorni = 0; 
int statoPompaApp = 0;
bool staIrrigandoDose = false;
unsigned long inizioDose = 0;
unsigned long ultimaIrrigazioneProgrammata = 0;
int lastGialloState = HIGH;

BlynkTimer timer;

void setRGB(bool r, bool g, bool b) {
  digitalWrite(PIN_RGB_R, r);
  digitalWrite(PIN_RGB_G, g);
  digitalWrite(PIN_RGB_B, b);
}

// Funzione per centrare il testo
void scriviCentrato(U8G2 &display, int y, const char *text) {
  int x = (128 - display.getStrWidth(text)) / 2;
  display.setCursor(x, y);
  display.print(text);
}

// --- LOGICA GRAFICA ---
void aggiornaSchermi() {
  
  // === DISPLAY 1: MONITOR TERRENO (Goccia a Sinistra, Testo a Destra) ===
  display1.clearBuffer();
  display1.setFont(u8g2_font_6x12_tf);
  scriviCentrato(display1, 10, "UMIDITA' TERRENO");

  // Icona Goccia (Ripristinata posizione a sinistra)
  display1.setFont(u8g2_font_open_iconic_thing_4x_t);
  display1.drawGlyph(5, 48, 72); 

  // Valore Percentuale (Spostato a destra per non toccare la goccia)
  display1.setFont(u8g2_font_ncenB18_tr); 
  display1.setCursor(48, 42); 
  display1.print(umiditaPct); display1.print("%");

  // Barra di progresso
  display1.drawFrame(0, 56, 128, 8); 
  int barra = map(umiditaPct, 0, 100, 0, 126);
  display1.drawBox(1, 57, barra, 6); 
  display1.sendBuffer();


  // === DISPLAY 2: CRUSCOTTO SISTEMA (Tutto Centrato) ===
  display2.clearBuffer();
  display2.setFont(u8g2_font_6x12_tf);
  if (intervalloGiorni == 0) scriviCentrato(display2, 12, "MODO: AUTOMATICO");
  else {
    char buf[25]; sprintf(buf, "TIMER: OGNI %dm", intervalloGiorni);
    scriviCentrato(display2, 12, buf);
  }

  if (digitalRead(PIN_RELE) == LOW) { 
    display2.setFont(u8g2_font_ncenB12_tr);
    scriviCentrato(display2, 36, "IRRIGAZIONE");
  } else {
    display2.setFont(u8g2_font_6x12_tf);
    scriviCentrato(display2, 36, "STATO: STANDBY");
  }
  
  display2.setFont(u8g2_font_5x7_tf);
  if(WiFi.status() == WL_CONNECTED) {
    char wifiBuf[35]; sprintf(wifiBuf, "Connesso: %s", ssid);
    scriviCentrato(display2, 50, wifiBuf);
  } else scriviCentrato(display2, 50, "WiFi: Offline");
  
  display2.drawHLine(0, 55, 128); 
  display2.setFont(u8g2_font_4x6_tf);
  scriviCentrato(display2, 64, "SARTI - TAIOLA - VENTURELLI");
  display2.sendBuffer(); 
}

// --- CALLBACKS BLYNK ---
BLYNK_WRITE(V2) { intervalloGiorni = param.asInt(); ultimaIrrigazioneProgrammata = millis(); aggiornaSchermi(); }
BLYNK_WRITE(V1) { statoPompaApp = param.asInt(); aggiornaSchermi(); }
BLYNK_CONNECTED() { Blynk.syncAll(); }

int leggiUmiditaFiltrata() {
  long accumulatore = 0;
  for(int i = 0; i < 30; i++) { accumulatore += analogRead(PIN_SOIL_SENSOR); delay(2); }
  int pct = map(accumulatore / 30, SOIL_DRY, SOIL_WET, 0, 100);
  return constrain(pct, 0, 100);
}

void aggiornaStato() {
  umiditaPct = leggiUmiditaFiltrata();
  Blynk.virtualWrite(V0, umiditaPct);
  if (digitalRead(PIN_RELE) == HIGH) {
    if (umiditaPct < SOGLIA_SECCO) setRGB(1, 0, 0); else setRGB(0, 1, 0);
  }
  aggiornaSchermi();
}

void controlloIrrigazione() {
  unsigned long durataDoseMs = (unsigned long)((VOL_ML / PORTATA_ML_MIN) * 60.0 * 1000);
  if (intervalloGiorni > 0 && !staIrrigandoDose) {
    if (millis() - ultimaIrrigazioneProgrammata >= (intervalloGiorni * UNITA_TEMPO)) {
      digitalWrite(PIN_RELE, LOW); setRGB(0, 0, 1); staIrrigandoDose = true; inizioDose = millis(); ultimaIrrigazioneProgrammata = millis(); aggiornaSchermi();
    }
  }
  if (intervalloGiorni == 0 && umiditaPct < SOGLIA_SECCO && !staIrrigandoDose) {
    if (digitalRead(PIN_BTN_MANUALE) == HIGH && statoPompaApp == 0) {
      digitalWrite(PIN_RELE, LOW); setRGB(0, 0, 1); staIrrigandoDose = true; inizioDose = millis(); aggiornaSchermi();
    }
  }
  if (staIrrigandoDose && (millis() - inizioDose >= durataDoseMs)) {
    digitalWrite(PIN_RELE, HIGH); staIrrigandoDose = false; aggiornaSchermi();
  }
}

void setup() {
  Serial.begin(115200);
  display1.begin(); display2.begin();
  display1.setFlipMode(0); display2.setFlipMode(0); 

  // --- INTRO DISPLAY 1 (Sinistra) ---
  display1.clearBuffer();
  display1.setFont(u8g2_font_7x14_tf); 
  scriviCentrato(display1, 25, "AUTO-IRRIGATORE");
  display1.setFont(u8g2_font_6x12_tf);
  scriviCentrato(display1, 42, "Progetto SED");
  display1.setFont(u8g2_font_4x6_tf);
  scriviCentrato(display1, 60, "A.A. 2025/2026");
  display1.sendBuffer();

  // --- INTRO DISPLAY 2 (Destra) ---
  display2.clearBuffer();
  display2.setFont(u8g2_font_unifont_t_symbols);
  display2.drawGlyph(56, 18, 9733); 
  display2.setFont(u8g2_font_ncenB12_tr);
  scriviCentrato(display2, 35, "UNIBS");
  display2.setFont(u8g2_font_6x12_tf);
  scriviCentrato(display2, 50, "Ing. Informatica");
  display2.setFont(u8g2_font_5x7_tf);
  scriviCentrato(display2, 62, "Prof.ssa A. Flammini");
  display2.sendBuffer();
  
  delay(3000);

  pinMode(PIN_RELE, OUTPUT); digitalWrite(PIN_RELE, HIGH);
  pinMode(PIN_RGB_R, OUTPUT); pinMode(PIN_RGB_G, OUTPUT); pinMode(PIN_RGB_B, OUTPUT);
  pinMode(PIN_BTN_PROGRAMMA, INPUT_PULLUP); pinMode(PIN_BTN_MANUALE, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  ultimaIrrigazioneProgrammata = millis();
  timer.setInterval(2000L, aggiornaStato);
  timer.setInterval(500L, controlloIrrigazione);
}

void loop() {
  Blynk.run();
  timer.run();

  bool pompaAttivaManuale = (digitalRead(PIN_BTN_MANUALE) == LOW || statoPompaApp == 1);
  if (pompaAttivaManuale) {
    if(digitalRead(PIN_RELE) == HIGH) { digitalWrite(PIN_RELE, LOW); setRGB(0, 0, 1); staIrrigandoDose = false; aggiornaSchermi(); }
  } else if (!staIrrigandoDose) {
     if(digitalRead(PIN_RELE) == LOW) { digitalWrite(PIN_RELE, HIGH); aggiornaSchermi(); }
  }

  int reading = digitalRead(PIN_BTN_PROGRAMMA);
  if (reading == LOW && lastGialloState == HIGH) {
    intervalloGiorni++; if (intervalloGiorni > 7) intervalloGiorni = 0;
    Blynk.virtualWrite(V2, intervalloGiorni); ultimaIrrigazioneProgrammata = millis(); aggiornaSchermi();
    delay(250); 
  }
  lastGialloState = reading;
}