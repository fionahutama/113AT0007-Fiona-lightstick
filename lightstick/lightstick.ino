// Pin setup
const int redPin = 3;
const int greenPin = 5;
const int bluePin = 4;
const int buttonPin = 2;

bool COMMON_ANODE = true;  // ✅ change to false if colors inverted

// Colors (Light Blue, Purple, Dark Blue)
int colors[3][3] = {
  {0, 100, 255},   // Light Blue
  {180, 0, 255},   // Purple
  {0, 0, 180}      // Dark Blue
};

int colorIndex = 0; // Current color
int mode = 0;       // 0=Static, 1=Blink, 2=Breathing, 3=Off

// Timing variables
unsigned long lastButtonPress = 0;
bool lastButtonState = HIGH;
unsigned long modeStartTime = 0;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  updateColor();
}

void loop() {
  int buttonState = digitalRead(buttonPin);
  unsigned long currentTime = millis();

  // --- Button handling ---
  if (buttonState == LOW && lastButtonState == HIGH) {
    lastButtonPress = currentTime;
  }

  // Long press = change mode
  if (buttonState == LOW && (currentTime - lastButtonPress > 1000)) {
    mode = (mode + 1) % 4; // cycle modes
    modeStartTime = currentTime;
    updateColor();
    while (digitalRead(buttonPin) == LOW); // wait for release
    delay(200);
  }

  // Short press = change color
  if (buttonState == HIGH && lastButtonState == LOW && (currentTime - lastButtonPress < 1000)) {
    colorIndex = (colorIndex + 1) % 3;
    modeStartTime = currentTime; // reset breathing
    updateColor();
    delay(200);
  }

  lastButtonState = buttonState;

  // --- Mode behavior ---
  switch (mode) {
    case 0: // Static
      // Just show the selected color
      break;

    case 1: // Fast Blink
      if ((currentTime / 200) % 2 == 0)
        setColor(colors[colorIndex][0], colors[colorIndex][1], colors[colorIndex][2]);
      else
        setColor(0, 0, 0);
      break;

    case 2: { // Breathing: fade between current color and next only
      int nextColorIndex = (colorIndex + 1) % 3; // next color in sequence

      float t = (sin((currentTime - modeStartTime) / 1500.0 * PI) + 1) * 0.5; 
      // t goes smoothly 0 -> 1 -> 0 over ~3s

      int r = colors[colorIndex][0] * (1 - t) + colors[nextColorIndex][0] * t;
      int g = colors[colorIndex][1] * (1 - t) + colors[nextColorIndex][1] * t;
      int b = colors[colorIndex][2] * (1 - t) + colors[nextColorIndex][2] * t;

      setColor(r, g, b);
      break;
    }

    case 3: // Off
      setColor(0, 0, 0);
      break;
  }
}

// --- Helper functions ---
void setColor(int r, int g, int b) {
  if (COMMON_ANODE) {
    r = 255 - r;
    g = 255 - g;
    b = 255 - b;
  }
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void updateColor() {
  if (mode == 3)
    setColor(0, 0, 0);
  else
    setColor(colors[colorIndex][0], colors[colorIndex][1], colors[colorIndex][2]);
}
