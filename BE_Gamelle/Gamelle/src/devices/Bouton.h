#ifndef BOUTON
#define BOUTON

class Bouton {
public:
    virtual ~Bouton() = default;
    Bouton(int broche, unsigned long dureeAntiRebond);

    void init();
    bool nouvelAppui(unsigned long maintenant);

private:
    int broche;
    unsigned long dureeAntiRebond;
    int derniereLecture;
    int etatStable;
    unsigned long instantChangement;
};


#endif