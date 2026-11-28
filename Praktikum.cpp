
/*
 * Nimetus: Kuuliralli taimer
 * Kirjeldus: Kuuliralli aja mõõtmine IR-anduritega,
 *            rekordi salvestamine ja tulemuste kuvamine
 * Autor: Sander Ruut
 * Kuupäev: 28.11.2026
 * Versioon: v1.0
 */

// =====================================
// KOMPONENTIDE ÜHENDUSED
// =====================================

const int S1 = 2;   // Surunupp S1
const int BR01 = 3; // Stardi IR-andur
const int BR02 = 4; // Finiši IR-andur

// =====================================
// MUUTUJAD
// =====================================

unsigned long startTime = 0;
unsigned long time = 0;
unsigned long record = 0;

bool recordExists = false;

// IR-anduri signaalitasemed
const int IR_SIGNAL = LOW;
const int IR_NO_SIGNAL = HIGH;

// =====================================
// EKRAANIDE FUNKTSIOON
// =====================================

void kuvaEkraanidel(String tekst) {
  // PH01, PH02 ja PH03 kuvamine
  // Asendada vastavate ekraanide käskudega

  Serial.print("PH01, PH02, PH03: ");
  Serial.println(tekst);
}

// =====================================
// SETUP
// =====================================

void setup() {
  Serial.begin(9600);

  pinMode(S1, INPUT_PULLUP);
  pinMode(BR01, INPUT);
  pinMode(BR02, INPUT);

  kuvaEkraanidel("Valmis uueks mänguks!");
}

// =====================================
// TIMERI FUNKTSIOON
// =====================================

void timer() {

  // Kontrolli, kas surunupp S1 on alla vajutatud
  while (digitalRead(S1) == HIGH) {
  }

  // Oota, kuni stardi IR-andur ei saa signaali
  while (digitalRead(BR01) == IR_SIGNAL) {
  }

  // Käivita aja mõõtmine
  startTime = millis();

  // Oota, kuni finiši IR-andur saab signaali
  while (digitalRead(BR02) == IR_NO_SIGNAL) {
  }

  // Peata aja mõõtmine ja salvesta tulemus
  time = millis() - startTime;

  // Kontrolli, kas mõõdetud aeg on uus rekord
  if (!recordExists || time < record) {

    kuvaEkraanidel("Rekord!!");

    // Oota 5 sekundit
    delay(5000);

    // Salvesta uus rekord
    record = time;
    recordExists = true;
  }

  // Kuva mõõdetud aeg sekundites
  kuvaEkraanidel(String(time / 1000.0, 3) + " s");

  // Oota 15 sekundit
  delay(15000);

  // Kuva valmisoleku teade
  kuvaEkraanidel("Valmis uueks mänguks!");
}

// =====================================
// LOOP
// =====================================

void loop() {

  timer();

  // Oota nupu vabastamist enne uut mängu
  while (digitalRead(S1) == LOW) {
  }
}
