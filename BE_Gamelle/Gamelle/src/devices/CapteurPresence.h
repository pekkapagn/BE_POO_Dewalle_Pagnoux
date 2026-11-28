#ifndef CAPTEURPRESENCE
#define CAPTEURPRESENCE

#include "Ultrasonic.h"

class CapteurPresence:
public:
    CapteurPresence(int broche, unsigned long duree_stabilisation, int seuil);
    init();
    nouvelleArrivee(unsigned long maintenant);
    int distance();
private: 
    int broche;
    unsigned long duree_stabilisation; //en ms
    int seuil;

    bool presenceBrute = false;
    bool presenceStable = false;
    unsigned long dernierChangement = 0;
#endif
