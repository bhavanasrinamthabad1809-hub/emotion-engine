
#include <Adafruit_NeoPixel.h>



const int buttonPins[] = {
  1, 2, 3, 4, 5
};

const int NUMBER_OF_BUTTONS = 5;


const int encoderA = 6;
const int encoderB = 7;


const int emotionLedPin = 8;
const int diyaLedPin = 9;


const int NUMBER_OF_EMOTION_LEDS = 5;
const int NUMBER_OF_DIYA_LEDS = 1;


Adafruit_NeoPixel emotionLeds(
  NUMBER_OF_EMOTION_LEDS,
  emotionLedPin,
  NEO_GRB + NEO_KHZ800
);

Adafruit_NeoPixel diyaLed(
  NUMBER_OF_DIYA_LEDS,
  diyaLedPin,
  NEO_GRB + NEO_KHZ800
);



const char* emotions[] = {
  "LOVE",
  "COURAGE",
  "SORROW",
  "JOY",
  "PEACE"
};


uint32_t emotionColors[] = {
  emotionLeds.Color(255, 40, 120), 
  emotionLeds.Color(255, 40, 0),    
  emotionLeds.Color(0, 40, 255),    
  emotionLeds.Color(255, 150, 0),   
  emotionLeds.Color(0, 180, 80)     
};


const unsigned long debounceTime = 40;

int lastButtonReading[NUMBER_OF_BUTTONS];
int stableButtonState[NUMBER_OF_BUTTONS];

unsigned long lastDebounceTime[NUMBER_OF_BUTTONS];


int lastEncoderState = 0;
int encoderPosition = 0;

const int encoderStepsPerClick = 4;

int animationSpeed = 200;

const int minimumSpeed = 40;
const int maximumSpeed = 500;
const int speedChange = 20;



int selectedEmotion = -1;
int currentLed = 0;

unsigned long lastAnimationTime = 0;
unsigned long lastDiyaUpdate = 0;


void setup() {

  Serial.begin(115200);

  
  for (int i = 0; i < NUMBER_OF_BUTTONS; i++) {

    pinMode(buttonPins[i], INPUT_PULLUP);

    lastButtonReading[i] = HIGH;
    stableButtonState[i] = HIGH;

    lastDebounceTime[i] = 0;
  }

  
  pinMode(encoderA, INPUT_PULLUP);
  pinMode(encoderB, INPUT_PULLUP);

  lastEncoderState =
    (digitalRead(encoderA) << 1) |
    digitalRead(encoderB);

  
  emotionLeds.begin();
  diyaLed.begin();

  emotionLeds.setBrightness(80);
  diyaLed.setBrightness(80);

  emotionLeds.clear();
  diyaLed.clear();

  emotionLeds.show();
  diyaLed.show();

  Serial.println("READY");
}



void loop() {

  checkButtons();

  readEncoder();

  updateEmotionAnimation();

  updateDiya();
}



void checkButtons() {

  for (int i = 0; i < NUMBER_OF_BUTTONS; i++) {

    int reading = digitalRead(buttonPins[i]);

    if (reading != lastButtonReading[i]) {

      lastDebounceTime[i] = millis();
    }

    if (millis() - lastDebounceTime[i] > debounceTime) {

      if (reading != stableButtonState[i]) {

        stableButtonState[i] = reading;

        // Button pressed
        if (stableButtonState[i] == LOW) {

          selectEmotion(i);
        }
      }
    }

    lastButtonReading[i] = reading;
  }
}



void selectEmotion(int emotionIndex) {

  selectedEmotion = emotionIndex;

  currentLed = 0;

  lastAnimationTime = 0;


  Serial.println(emotions[emotionIndex]);

}



void readEncoder() {

  int currentState =
    (digitalRead(encoderA) << 1) |
    digitalRead(encoderB);

  
  const int8_t encoderTable[] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
  };

  int index = (lastEncoderState << 2) | currentState;

  encoderPosition += encoderTable[index];

  lastEncoderState = currentState;

  if (encoderPosition >= encoderStepsPerClick) {

    changeAnimationSpeed(-speedChange);

    encoderPosition = 0;
  }

  else if (encoderPosition <= -encoderStepsPerClick) {

    changeAnimationSpeed(speedChange);

    encoderPosition = 0;
  }
}



void changeAnimationSpeed(int amount) {

  animationSpeed += amount;

  animationSpeed = constrain(
    animationSpeed,
    minimumSpeed,
    maximumSpeed
  );

  Serial.print("LED_SPEED:");
  Serial.println(animationSpeed);
}



void updateEmotionAnimation() {

  if (selectedEmotion == -1) {
    return;
  }

  if (millis() - lastAnimationTime >= animationSpeed) {

    lastAnimationTime = millis();

    emotionLeds.clear();

    emotionLeds.setPixelColor(
      currentLed,
      emotionColors[selectedEmotion]
    );

    emotionLeds.show();

    currentLed++;

    if (currentLed >= NUMBER_OF_EMOTION_LEDS) {

      currentLed = 0;
    }
  }
}



void updateDiya() {

  if (millis() - lastDiyaUpdate < 30) {
    return;
  }

  lastDiyaUpdate = millis();

  // Gentle diya-like glow
  float wave = (sin(millis() / 500.0) + 1.0) / 2.0;

  int brightness = 60 + (int)(wave * 120);

  diyaLed.setPixelColor(
    0,
    diyaLed.Color(
      brightness,
      brightness / 3,
      0
    )
  );

  diyaLed.show();
}
