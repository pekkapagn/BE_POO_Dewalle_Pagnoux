#include "Bouton.h"
#include <Arduino.h>

Bouton::Bouton(int broche, unsigned long dureeAntiRebond)
    : broche(broche), dureeAntiRebond(dureeAntiRebond) {
        this->broche=broche;
        this->dureeAntiRebond=dureeAntiRebond;
    }


