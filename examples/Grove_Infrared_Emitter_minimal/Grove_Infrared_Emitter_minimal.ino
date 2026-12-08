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
// damit entsteht die Klasse "IRsend" mit genau diesen Protokollen.
// hier wird ein Sender davon angelegt.

IRsend mySender;

#define IR_SEND_PWM_PIN D3

void setup() {
    Serial.begin(115200);
    delay(2000);
    // warte auf die Serielle Verbindung (wichtig beim Leonardo)
    while (!Serial)
        ;
    Serial.println(F("Every time you press a key is a serial monitor we will send."));
}

void loop() {
    if (Serial.read() != -1) {
        // sende jedes Mal, wenn ein Zeichen vom Computer ankommt.
        // du könntest auch senden, wenn ein Taster gedrückt wird.
        // passe Protokoll und Wert an dein Gerät an.
        // Sony DVD Ein/Aus: 0xa8bca mit 20 bit
        mySender.send(SONY, 0xa8bca, 20);
        // NEC Fernseher Ein/Aus:
        // mySender.send(NEC,0x61a0f00f,0);
        Serial.println(F("Sent signal."));
    }
}
