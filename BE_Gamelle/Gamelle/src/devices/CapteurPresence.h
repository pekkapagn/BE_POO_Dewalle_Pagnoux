#ifndef CAPTEURPRESENCE
#define CAPTEURPRESENCE

class CapteurPresence:
public:
    CapteurPresence(int broche, unsigned long duree_stabilisation, int seuil);
    init();
    nouvelleArrivee(maintenant)
private: 
    int broche;
    unsigned long duree_stabilisation; //en ms
    int seuil;

    bool presenceBrute = false;
    bool presenceStable = false;
    unsigned long dernierChangement = 0;
#endif
