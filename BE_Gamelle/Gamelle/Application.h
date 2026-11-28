/*********************************************************************
 * @file  Apllication.h
 * @author Pablo Pagnoux et Claire Dewalle
 * @brief Application pour un prototype de gamelle connectée basée sur un ESP8266
 *********************************************************************/
#ifndef APPLICATION_H_
#define APPLICATION_H_

#include "Reglages.h"
#include "src/devices/TrappeServo.h"
#include "src/feeder/Quota.h"
#include "src/feeder/Distribution.h"
#include "src/devices/Bouton.h"
#include "src/devices/CapteurPresence.h"
    
class Application{
public :
  void demarrer();
  void tour();
private:  
  void demanderPortion(Demande demande, uint32_t maintenant);
  void afficherCompteur() const;
  TrappeServo trappe {Reglages::brocheServo, Reglages::setAngleFerme, Reglages::setAngleOuvert};
  Quota quota{Reglages::portionsParJour,Reglages::portionsPourBouton,Reglages::attenteEntrePortions};
  Distribution distribution{trappe, Reglages::dureeOuverture,Reglages::dureeFermeture};
  Bouton bouton{Reglages::brocheBouton,Reglages::dureeAntiRebondBouton};
  CapteurPresence capteurPresence{Reglages::brocheCapteurPresence,Reglages::duree_stabilisation,Reglages::seuil, Reglages::periodeMesure};
  bool prete = false;
};
#endif