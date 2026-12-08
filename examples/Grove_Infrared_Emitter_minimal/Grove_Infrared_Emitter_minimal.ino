// minimal Beispiel um ein Infrarot Signal zu senden.
// für eine Anleitung schaue in die readme.md Datei.

// basiert auf: send.ino, Beispiel der Library IRLib2

// zuerst die Grundlage zum Senden einbinden
#include <IRLibSendBase.h>
// dann nur die Protokolle, die du wirklich verwendest.
// das Protokoll mit der kleinsten Nummer muss zuerst kommen.
#include <IRLib_P01_NEC.h>
#include <IRLib_P02_Sony.h>
// nach allen Protokollen kommt diese Zeile
#include <IRLibCombo.h>

// der Befehl, der gesendet wird: Sony DVD Player Ein/Aus
const unsigned long sendeCode = 0xa8bca;
// Länge des Befehls in Bit
const int sendeLaenge = 20;

// der Sender - die Library nutzt beim UNO immer Pin 3
IRsend irSender;

void setup() {
    delay(500);
    Serial.begin(115200);
    unsigned long startZeit = millis();
    while ((!Serial) && ((millis() - startZeit) < 6000)) {
        // warte bis der computer sich mit dem Arduino Seriell verbunden hat.
        // oder mache nach über 6s warten ohne Verbindung weiter.
        1;
    }
    delay(500);
    Serial.println("Grove_Infrared_Emitter_minimal.ino");

    Serial.println("sende ein beliebiges Zeichen, um das Infrarot Signal zu senden.");
}

void loop() {
    // Serial.read liefert -1, wenn nichts vom Computer angekommen ist
    if (Serial.read() != -1) {
        // sende den Befehl im Sony Format.
        // du könntest auch senden, wenn ein Taster gedrückt wird.
        irSender.send(SONY, sendeCode, sendeLaenge);
        // Beispiel für einen NEC Fernseher Ein/Aus:
        // irSender.send(NEC, 0x61a0f00f, 0);
        Serial.println("Signal gesendet.");
    }
}
