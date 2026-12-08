#include <Arduino.h>

#include <Bounce2.h>
Bounce2::Button bouton;

#include <M5_Encoder.h>
M5_Encoder monEncodeur;

#include <MicroOscSlip.h>
MicroOscSlip<128> monOsc(&Serial);

#include <Chrono.h>
Chrono chronoJoystick;

void selectPaHUB(uint8_t channel)
{
    Wire.beginTransmission(0x70);
    Wire.write(1 << channel); // channel 0..5
    Wire.endTransmission();
}

// Réception des messages OSC
void traiterMessageOsc(MicroOscMessage &message)
{
    if (message.checkOscAddressAndTypeTags("/lumiere", "i"))
    {
        int valeur = message.nextAsInt();

        // Contrôler la DEL du bouton
        digitalWrite(3, valeur); // Broche D3 provisoire
    }
}

void setup()
{
    // Initialisation du bouton
    bouton.attach(2, INPUT_PULLUP); // Broche D2 provisoire
    bouton.setPressedState(LOW); 

    // Initialisation de la DEL
    pinMode(3, OUTPUT); // Broche D3 provisoire

    // Initialisation de l'encodeur
    // Branchement Grove I2C à confirmer
    Wire.begin();
    monEncodeur.begin();
    Serial.begin(115200);
}

void loop()
{

    delay(100);
    // Réception des messages OSC
    monOsc.onOscMessageReceived(traiterMessageOsc);

    // Mise à jour du bouton
    bouton.update();

    // Valider un symbole
    if (bouton.pressed())
    {
        monOsc.sendInt("/valider", 1);
    }

    monEncodeur.update();
    // Lecture du changement de rotation
    int changementEncodeur = monEncodeur.getEncoderChange();
    // Contrôler le zoom
    if (changementEncodeur != 0)
    {
        monOsc.sendInt("/enc/rot", changementEncodeur);
    }

    if (chronoJoystick.hasPassed(22))
    {
        chronoJoystick.restart();

        selectPaHUB(5); // your PaHUB port
        if (Wire.requestFrom(0x52, 3) == 3)
        {
            int x = Wire.read();
            int y = Wire.read();
            int b = Wire.read();

            Serial.print("X : ");
            Serial.print(x);
            Serial.print(" Y : ");
            Serial.println(y);

            monOsc.sendInt("/joy/x", x);
            monOsc.sendInt("/joy/y", y);
            monOsc.sendInt("/joy/b", b);
        }
    }
}