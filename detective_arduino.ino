#include <Arduino.h>

#include <Bounce2.h>
Bounce2::Button bouton;

#include <M5_Encoder.h>
M5_Encoder monEncodeur;

#include <MicroOscSlip.h>
MicroOscSlip<128> monOsc(&Serial);

#include <Chrono.h>
Chrono chronoJoystick;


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
    Serial.begin(115200);

    // Initialisation du bouton
    bouton.attach(2, INPUT_PULLUP); // Broche D2 provisoire
    bouton.setPressedState(LOW);

    // Initialisation de la DEL
    pinMode(3, OUTPUT); // Broche D3 provisoire

    // Initialisation de l'encodeur
    // Branchement Grove I2C à confirmer
    Wire.begin();
    monEncodeur.begin();
}


void loop()
{
    // Réception des messages OSC
    monOsc.onOscMessageReceived(traiterMessageOsc);

    // Mise à jour du bouton
    bouton.update();

    // Valider un symbole
    if (bouton.pressed())
    {
        monOsc.sendInt("/valider", 1);
    }

    // Mise à jour des valeurs de l'encodeur
    monEncodeur.update();

    // Lecture du changement de rotation
    int changementEncodeur = monEncodeur.getEncoderChange();

    // Contrôler le zoom
    if (changementEncodeur != 0)
    {
        monOsc.sendInt("/enc/rot", changementEncodeur);
    }

    // Lecture du joystick toutes les 22 millisecondes
    if (chronoJoystick.hasPassed(22))
    {
        chronoJoystick.restart();

        int valeurX = analogRead(1); // Broche A1 provisoire
        int valeurY = analogRead(2); // Broche A2 provisoire

        // Déplacer la loupe
        monOsc.sendInt("/joystick/x", valeurX);
        monOsc.sendInt("/joystick/y", valeurY);
    }
}