// Inclusion des bibliothèques nécessaires
#include <Wire.h>                   // Communication I2C
#include <EEPROM.h>                 // Sauvegarde non volatile
#include <Adafruit_GFX.h>          // Librairie graphique
#include <Adafruit_SSD1306.h>      // Contrôle de l'écran OLED
#include <vector>                  // Utilisation de vecteurs dynamiques (liste de séquences)

// Définition des constantes de l'écran OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Définition du buzzer et de l'adresse EEPROM
#define BUZZER_PIN 25
#define EEPROM_ADDR 0

// Initialisation de l'écran OLED
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Définition des boutons, LEDs et sons associés
const int buttonPins[4] = {19, 18, 5, 17};            // Boutons : Bleu, Jaune, Vert, Rouge
const int ledPins[4]    = {16, 4, 2, 15};             // LEDs correspondantes
const int tones[4]      = {262, 330, 392, 494};       // Fréquences sonores (Do, Mi, Sol, Si)
const char* couleurs[4] = {"Bleu", "Jaune", "Vert", "Rouge"};  // Noms pour affichage OLED
//Ecran : Orange (22), violet (21)
std::vector<int> sequence;          // Séquence du jeu à mémoriser

// Variables de gestion de l’état du jeu
int currentStep   = 0;              // Étape actuelle de la séquence
int sequenceLength = 0;            // Longueur de la séquence
bool gameActive   = false;         // Indique si le jeu est en cours
bool lastButtonStates[4] = {HIGH, HIGH, HIGH, HIGH};  // Pour détecter les appuis de boutons

bool soundEnabled = true;          // Activation ou non du son
int  bestScore    = 0;             // Meilleur score sauvegardé
bool menuMode     = true;          // Si on est dans le menu principal

// Prépare l'écran pour un nouvel affichage
void prepareDisplay(uint8_t textSize = 1) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.setTextSize(textSize);
}

// Affiche l'écran d'accueil
void showWelcomeScreen() {
  prepareDisplay();
  display.setTextSize(2);
  display.setCursor(14, 4);
  display.println("Bienvenue");
  display.setTextSize(1);
  display.setCursor(20, 28);
  display.println("sur Dodeca Simon !");
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.display();
  delay(1500);
}

// Affiche le menu principal
void showMenu() {
  prepareDisplay();
  display.setTextSize(2);
  display.setCursor(44, 2);
  display.println("MENU");
  display.drawLine(0, 20, SCREEN_WIDTH, 20, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(10, 26); display.println("Bleu  : Jouer");
  display.setCursor(10, 36); display.println("Jaune : Score");
  display.setCursor(10, 46); display.println("Vert  : Son On/Off");
  display.setCursor(10, 56); display.println("Rouge : Quitter");
  display.drawRoundRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 5, SSD1306_WHITE);
  display.display();
  menuMode = true;
}

// Affiche l'écran "À toi de jouer !"
void showYourTurn() {
  prepareDisplay(2);
  display.setCursor(34, 24);
  display.println("A TOI !");
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.display();
}

// Affiche le choix du joueur
void showChoice(int idx) {
  prepareDisplay(1);
  display.setCursor(0, 4);
  display.println("Tu as choisi :");
  display.setTextSize(2);
  int x = (SCREEN_WIDTH - strlen(couleurs[idx]) * 12) / 2;
  display.setCursor(x, 26);
  display.println(couleurs[idx]);
  display.display();
  delay(300);
}

// Affiche un écran d'erreur en cas de mauvaise réponse
void showErrorScreen(int correctIdx) {
  prepareDisplay(2);
  display.setCursor(34, 2);
  display.println("FAUX !");
  display.setTextSize(1);
  display.setCursor(10, 30);
  display.print("C'etait: ");
  display.println(couleurs[correctIdx]);
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.display();
  delay(2500);
}

// Affiche une barre de progression pendant la phase de mémorisation
void showLoadingBarProgress(int progress, int maxProgress) {
  int barWidth = SCREEN_WIDTH - 20;
  int filledWidth = (barWidth * progress) / maxProgress;

  prepareDisplay(1);
  display.setCursor(0, 0);
  display.println("Memorise...");
  display.drawRect(10, 40, barWidth, 10, SSD1306_WHITE);
  display.fillRect(10, 40, filledWidth, 10, SSD1306_WHITE);
  display.display();
}

// Affiche le meilleur score
void showBestScore() {
  prepareDisplay(1);
  display.setCursor(8, 4);
  display.println("Meilleur score");
  display.setTextSize(2);
  display.setCursor((SCREEN_WIDTH - 24) / 2, 28);
  display.println(bestScore);
  display.setTextSize(1);
  display.setCursor(10, 52);
  display.println("Rouge : Retour");
  display.drawRoundRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 5, SSD1306_WHITE);
  display.display();

  // Attend l'appui sur le bouton rouge pour revenir au menu
  while (true) {
    if (digitalRead(buttonPins[3]) == LOW) {
      delay(300); while (digitalRead(buttonPins[3]) == LOW);
      break;
    }
  }
  showMenu();
}

// Affiche et permet de modifier l'état du son
void showSoundStatus() {
  while (true) {
    prepareDisplay(2);
    display.setCursor(50, 4);
    display.println("SON");
    display.setTextSize(2);
    int x = soundEnabled ? 56 : 44;
    display.setCursor(x, 28);
    display.println(soundEnabled ? "ON" : "OFF");
    display.setTextSize(1);
    display.setCursor(0, 52);
    display.println("Rouge : Retour");
    display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
    display.display();

    // Appui sur Vert = toggle ON/OFF
    if (digitalRead(buttonPins[2]) == LOW) {
      delay(300); while (digitalRead(buttonPins[2]) == LOW);
      soundEnabled = !soundEnabled;
    }
    // Appui sur Rouge = retour
    if (digitalRead(buttonPins[3]) == LOW) {
      delay(300); while (digitalRead(buttonPins[3]) == LOW);
      break;
    }
  }
  showMenu();
}

// Allume la LED et joue le son correspondant
void blinkLed(int idx) {
  digitalWrite(ledPins[idx], HIGH);
  if (soundEnabled) tone(BUZZER_PIN, tones[idx], 300);
  delay(300);
  digitalWrite(ledPins[idx], LOW);
  noTone(BUZZER_PIN);
}

// Joue un son d’erreur spécifique
void playErrorSound() {
  if (!soundEnabled) return;
  tone(BUZZER_PIN, 100, 600);
  delay(600);
  noTone(BUZZER_PIN);
}

// Initialise une nouvelle partie
void startGame() {
  randomSeed(millis());
  sequence.clear();
  sequenceLength = 4;  // Séquence de départ

  for (int i = 0; i < sequenceLength; i++) {
    sequence.push_back(random(1, 5));
  }

  currentStep = 0;
  gameActive = true;

  // Animation de préparation
  const char* baseMsg = "Prepare-toi";
  prepareDisplay(1);
  for (int i = 0; i < 12; i++) {
    display.clearDisplay();
    display.setCursor(0, 20);
    display.print(baseMsg);
    for (int j = 0; j < (i / 4) % 4; j++) {
      display.print(".");
    }
    display.display();
    delay(250);
  }

  // Lecture de la séquence à mémoriser
  for (int i = 0; i < sequenceLength; i++) {
    showLoadingBarProgress(i, sequenceLength);
    blinkLed(sequence[i] - 1);
    delay(250);
  }

  showYourTurn();
}

// Joue la séquence courante à l'utilisateur
void playSequence() {
  for (int i = 0; i < sequenceLength; i++) {
    showLoadingBarProgress(i, sequenceLength);
    blinkLed(sequence[i] - 1);
    delay(250);
  }

  showYourTurn();
  currentStep = 0;
}

// Gère les entrées du joueur
void handleInput(int value) {
  blinkLed(value - 1);
  showChoice(value - 1);

  if (value == sequence[currentStep]) {
    currentStep++;
    // Si la séquence est réussie
    if (currentStep >= sequenceLength) {
      prepareDisplay(2);
      display.setCursor(20, 24);
      display.println("Correct !");
      display.display();
      delay(800);

      sequenceLength++;
      sequence.push_back(random(1, 5));

      // Mise à jour du meilleur score
      if (sequenceLength - 1 > bestScore) {
        bestScore = sequenceLength - 1;
        EEPROM.write(EEPROM_ADDR, bestScore);
        EEPROM.commit();
      }

      playSequence();
    }
  } else {
    // Mauvaise réponse
    int correctIdx = sequence[currentStep] - 1;
    gameActive = false;
    playErrorSound();
    showErrorScreen(correctIdx);
    showMenu();
  }
}

// Configuration initiale du programme
void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);       // Broches I2C (ESP32)
  EEPROM.begin(4);          // Initialisation EEPROM

  bestScore = EEPROM.read(EEPROM_ADDR);
  if (bestScore == 255) {
    bestScore = 0;
    EEPROM.write(EEPROM_ADDR, 0);
    EEPROM.commit();
  }

  pinMode(BUZZER_PIN, OUTPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  // Initialisation de l'écran OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("Échec OLED"));
    while (true);  // Bloque le programme si échec OLED
  }

  // Affiche les écrans d’accueil et de menu
  showWelcomeScreen();
  showMenu();
}

// Boucle principale du programme
void loop() {
  if (menuMode) {
    // Lecture des boutons pour le menu
    for (int i = 0; i < 4; i++) {
      bool buttonState = digitalRead(buttonPins[i]);
      if (lastButtonStates[i] == HIGH && buttonState == LOW) {
        switch (i) {
          case 0:  menuMode = false; startGame(); break;
          case 1:  showBestScore(); break;
          case 2:  soundEnabled = !soundEnabled; showSoundStatus(); break;
          case 3:  break;  // Quitter : pour l’instant, ne fait rien
        }
        delay(200);
      }
      lastButtonStates[i] = buttonState;
    }
    return;
  }

  // Pendant le jeu : lecture des boutons
  if (gameActive) {
    for (int i = 0; i < 4; i++) {
      bool buttonState = digitalRead(buttonPins[i]);
      if (lastButtonStates[i] == HIGH && buttonState == LOW) {
        handleInput(i + 1);
        delay(200);
      }
      lastButtonStates[i] = buttonState;
    }
  }
}
