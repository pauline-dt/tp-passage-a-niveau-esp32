
#include <ESP32Servo.h>

Servo barriere;

// broches des composants
int led1 = 2;
int led2 = 4;
int bouton1 = 18;
int bouton2 = 19;
int servoPin = 21;

// etats du systeme
enum Etat {
  ATTENTE,
  APPROCHE,
  FERME
};

Etat etatSysteme = ATTENTE;

bool etatLed = false;

// gestion du temps
unsigned long tempsArrivee = 0;
unsigned long tempsLed = 0;

// etats des boutons
bool ancienneLecture1 = HIGH;
bool ancienneLecture2 = HIGH;
bool etatStable1 = HIGH;
bool etatStable2 = HIGH;

unsigned long tempsBouton1 = 0;
unsigned long tempsBouton2 = 0;

void setup() {
  Serial.begin(115200);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(bouton1, INPUT_PULLUP);
  pinMode(bouton2, INPUT_PULLUP);

  // position de depart
  barriere.attach(servoPin);
  barriere.write(0);

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
}

void loop() {
  unsigned long maintenant = millis();

  // detection des appuis
  bool appui1 = nouvelAppui(bouton1, ancienneLecture1,
                            etatStable1, tempsBouton1, maintenant);

  bool appui2 = nouvelAppui(bouton2, ancienneLecture2,
                            etatStable2, tempsBouton2, maintenant);

  // arrivee du train
  if (appui1 && etatSysteme == ATTENTE) {
    arriverTrain(maintenant);
  }

  // fermeture apres 3 secondes
  if (etatSysteme == APPROCHE &&
      maintenant - tempsArrivee >= 3000) {
    fermerBarriere();
  }

  // depart du train
  if (appui2 && etatSysteme == FERME) {
    partirTrain();
  }

  gererLed(maintenant);
}

// detection avec anti-rebond
bool nouvelAppui(int broche, bool &ancienneLecture,
                 bool &etatStable, unsigned long &temps,
                 unsigned long maintenant) {

  bool lecture = digitalRead(broche);
  bool appui = false;

  if (lecture != ancienneLecture) {
    temps = maintenant;
  }

  if (maintenant - temps >= 50) {
    if (lecture != etatStable) {
      etatStable = lecture;

      if (etatStable == LOW) {
        appui = true;
      }
    }
  }

  ancienneLecture = lecture;
  return appui;
}

// train en approche
void arriverTrain(unsigned long maintenant) {
  etatSysteme = APPROCHE;
  tempsArrivee = maintenant;
  tempsLed = maintenant;
  etatLed = true;

  digitalWrite(led1, HIGH);
  digitalWrite(led2, LOW);

  Serial.println("Train en approche");
}

// clignotement des leds
void gererLed(unsigned long maintenant) {
  if (etatSysteme == ATTENTE) {
    return;
  }

  if (maintenant - tempsLed >= 500) {
    tempsLed = maintenant;
    etatLed = !etatLed;

    digitalWrite(led1, etatLed);
    digitalWrite(led2, !etatLed);
  }
}

// fermeture de la barriere
void fermerBarriere() {
  etatSysteme = FERME;
  barriere.write(90);
  Serial.println("Barriere fermee : 90 degres");
}

// ouverture de la barriere
void partirTrain() {
  etatSysteme = ATTENTE;
  barriere.write(0);

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  etatLed = false;

  Serial.println("Barriere ouverte : 0 degre");
}

