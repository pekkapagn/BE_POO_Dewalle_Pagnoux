#include "Bouton.h"
#include <Arduino.h>

Bouton::Bouton(int broche, unsigned long dureeAntiRebond){
    this->broche=broche;
    this->dureeAntiRebond=dureeAntiRebond;
}

bool Bouton::nouvelAppui(unsigned long maintenant) {
    const int lecture = digitalRead(broche);

    if (lecture != derniereLecture) {
        derniereLecture = lecture;
        instantChangement = maintenant;
    }

    if (lecture == etatStable || (maintenant - instantChangement < dureeAntiRebond)) {
        return false;
    }

    etatStable = lecture;
    return etatStable == LOW;
}
