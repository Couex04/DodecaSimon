# Dodeca Simon

Dodeca Simon est une reproduction améliorée et modernisée du jeu électronique classique **Simon**, réalisé sous forme de **projet physique** à base d’ESP32, d’un écran **OLED**, de **LEDs**, de **boutons colorés** et d’un **buzzer**.

Ce dépôt contient **le code complet Arduino** permettant de faire fonctionner le boîtier. ⚠️ **Il n’est pas possible d’y jouer uniquement avec le code**, car le jeu nécessite le montage physique (boutons, LED, électronique, boîtier…).

---

## 🎮 Fonctionnalités du jeu

* Reproduction fidèle du jeu Simon avec séquences lumineuses et sonores
* Séquence initiale de 4 couleurs
* Ajout automatique d’une nouvelle couleur après chaque réussite
* Design OLED complet :

  * écran d’accueil
  * menu interactif
  * affichage "Memorise" avec barre de chargement animée
  * affichage "À TOI !"
  * affichage du choix du joueur
  * écran d’erreur avec la bonne couleur
  * menu du meilleur score
  * menu du son ON/OFF
* Sauvegarde du meilleur score en EEPROM (persiste après extinction)
* Sons désactivables (ON/OFF)
* Animation d’attente, messages et mise en page esthétique

---

## 🔧 Matériel nécessaire

Pour faire fonctionner ce projet, il faut **obligatoirement** le matériel suivant :

* 1 × ESP32 (WROOM ou équivalent)
* 1 × écran OLED **128x64 I2C** (SSD1306)
* 4 × boutons poussoirs (Bleu, Jaune, Vert, Rouge)
* 4 × LED correspondantes
* 4 × résistances pour LED (220–330 Ω)
* 1 × buzzer passif
* Câbles
* Une alimentation USB ou batterie
* Un boîtier imprimé ou fabriqué (3D conseillé)

⚠️ **Sans ce montage, le jeu n’est pas jouable.**

---

## ▶️ Installation

1. Installer l’IDE Arduino
2. Installer les bibliothèques nécessaires :

   * **Adafruit SSD1306**
   * **Adafruit GFX**
3. Sélectionner la carte : **ESP32 Dev Module**
4. Brancher l’ESP32 en USB
5. Charger le fichier `.ino` présent dans ce repository
6. Compiler et téléverser

---

## 📦 Objectif du projet

Ce projet a pour but :

* de recréer un jeu électronique rétro dans une version moderne
* de pratiquer la programmation Arduino/ESP32
* de travailler le design d’interface sur écran OLED
* de construire un boîtier physique complet

--- 

*Projet réalisé en 2024/2025, en 1ère année à l'école Hexagone.*