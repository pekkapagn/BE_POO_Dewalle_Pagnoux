#include "CapteurPresence.h"
#include <Arduino.h>

CapteurPresence::CapteurPresence(int broche, unsigned long duree_stabilisation, int seuil, unsigned long periodeMesure) : ultrasonic(broche)
{
    this->duree_stabilisation=duree_stabilisation;
    this->seuil=seuil;
    this->periodeMesure=periodeMesure;
}

void CapteurPresence::init(){
    dernierePresence = false;
    presenceStable = false;
    instantChangement = millis();
    derniereMesure = instantChangement - periodeMesure;
}

bool CapteurPresence::nouvelleArrivee(unsigned long maintenant) {
    if (maintenant - derniereMesure < periodeMesure) {
        return false;
    }
    derniereMesure = maintenant;

    const long distanceCm = ultrasonic.MeasureInCentimeters();
    const bool presence = distanceCm > 0 && distanceCm <= seuil;

    if (presence != dernierePresence) {
        dernierePresence = presence;
        instantChangement = maintenant;
    }

    if (presence == presenceStable ||
        maintenant - instantChangement < duree_stabilisation) {
        return false;
    }

    presenceStable = presence;
    return presenceStable;  // true seulement sur la transition absent → présent
}