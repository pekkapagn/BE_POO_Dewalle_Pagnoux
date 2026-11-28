/*********************************************************************
 * @file  Application.cpp
 * @author Pablo Pagnoux et Claire Dewalle
 * @brief Fichier source de l'application pour un prototype de gamelle connectée basée sur un ESP8266
 *********************************************************************/
#include "Application.h"

void Application::demarrer() {
  trappe.demarrer();
  bouton.init();
  capteurPresence.init();
  Serial.begin(Reglages::vitesseSerie);

  prete=quota.reglagesValides();
  if (!prete) {
    Serial.println("Verifie le quota et la reserve dans Reglages.h.");
    return;
  }
  Serial.println("Gamelle : mode demo");
  Serial.println("a = arrivee, n = lendemain, ? = compteur");
  afficherCompteur();
}

void Application::tour() {
  if (!prete) {
    return;
  }
  uint32_t maintenant = millis();
  Demande demandeFinie;
  if (distribution.avancer(maintenant, demandeFinie)) {
    quota.compter(demandeFinie, maintenant);
    Serial.println("Distribution terminee.");
    afficherCompteur();

  } if (bouton.nouvelAppui(maintenant)) {
    demanderPortion(Demande::Bouton, maintenant);
    return;
  } if (capteurPresence.nouvelleArrivee(maintenant)) {
    demanderPortion(Demande::Arrivee, maintenant);
    return;
  } if (Serial.available() == 0) {
    return;
  } switch (Serial.read()) {
    case 'a': //on garde les différents cases pour un éventuel debug
        demanderPortion(Demande::Arrivee, maintenant);
        break;
    case 'm':
        demanderPortion(Demande::Bouton, maintenant);
        break;
    case 'n':
        if (distribution.enCours()) {
            Serial.println("Attends que la trappe se ferme.");
        } else {
            quota.nouveauJour();
            Serial.println("On passe au lendemain.");
            afficherCompteur();
        }
        break;

    case '?':
        afficherCompteur();
        break;
  }
}


void Application::demanderPortion(Demande demande, uint32_t maintenant) {
  if (distribution.enCours()) {
      Serial.println("Il y a deja une distribution en cours.");
      return;
  }

  switch (quota.verifier(demande, maintenant)) {
    case Reponse::Oui:
      distribution.lancer(demande, maintenant);
      Serial.println("La trappe s'ouvre.");
      break;

    case Reponse::QuotaAtteint:
      Serial.println("Plus de portions pour aujourd'hui.");
      break;

    case Reponse::ReserveBouton:
      Serial.println("Le reste est reserve au bouton.");
      break;

    case Reponse::TropTot:
      Serial.println("Attends un peu avant la prochaine portion.");
      break;
  }
}

void Application::afficherCompteur() const {
  Serial.print("Portions : ");
  Serial.print(quota.portionsDonnees());
  Serial.print('/');
  Serial.println(Reglages::portionsParJour);
}


