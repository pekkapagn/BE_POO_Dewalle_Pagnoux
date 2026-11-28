#ifndef GAMELLE
#define GAMELLE

#include <Arduino.h>

namespace Reglages {
    constexpr int vitesseSerie = 115200;

    //Broches
    constexpr int brocheLed = LED_BUILTIN;
    constexpr int brocheServo = D7; 
    constexpr int brocheBouton = D6; 

    //LED
    constexpr bool ledAllumeeAvecLow = true;

    //Trappe/Moteur
    constexpr int setAngleOuvert = 0;
    constexpr int setAngleFerme = 180;

    //Portions
    constexpr int portionsParJour = 4;
    constexpr int portionsPourBouton = 1;

    //durées en ms
    constexpr uint32_t dureeOuverture = 700;
    constexpr uint32_t dureeFermeture = 200;
    constexpr uint32_t attenteEntrePortions = 1000;
    constexpr unsigned long dureeAntiRebondBouton = 30;
}

#endif