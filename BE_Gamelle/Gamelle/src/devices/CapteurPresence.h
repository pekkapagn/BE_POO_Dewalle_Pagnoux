#ifndef CAPTEURPRESENCE
#define CAPTEURPRESENCE

#include <Ultrasonic.h>

class CapteurPresence {
public:
    CapteurPresence(int broche, unsigned long duree_stabilisation, int seuil, unsigned long periodeMesure);
    void init();
    bool nouvelleArrivee(unsigned long maintenant);
    int distance();
private: 
    Ultrasonic ultrasonic;
    unsigned long duree_stabilisation; //en ms
    int seuil;

    bool dernierePresence = false;
    bool presenceStable = false;
    unsigned long instantChangement = 0;
    unsigned long derniereMesure = 0;
    unsigned long periodeMesure;
};
#endif
