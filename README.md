# tp-passage-a-niveau-esp32
Simulation d'un passage à niveau automatisé avec ESP32 et Wokwi

## Fonctionnement
- Au départ, la barrière est ouverte et les LED sont éteintes.
- Bouton 1 : les LED clignotent alternativement.
- Après 3 secondes, la barrière se ferme.
- Bouton 2 : la barrière s'ouvre et les LED s'éteignent.
- Les appuis incohérents sont ignorés.

Le programme utilise `millis()` sans `delay()`.

## États du système
- **ATTENTE** : barrière ouverte, LED éteintes.
- **APPROCHE** : LED clignotantes, attente de 3 secondes.
- **FERME** : barrière fermée, LED clignotantes.

## Schéma de câblage

<img width="717" height="505" alt="image" src="https://github.com/user-attachments/assets/8c92a8d1-8a66-4262-8264-489df5babf66" />

