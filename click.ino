// Include the Mouse control library (compatible with Arduino Uno/Nano/Mega2560 with USB HID support)
#include <Mouse.h>

// ====================== Hardware Parameter Configuration ======================
const int emgPin = A0;          // Analog pin for EMG signal input (modify if wiring to a different pin)
const int emgThreshold = 700;   // EMG threshold (adjust based on actual testing, range: 0-1023)
const int debounceDelay = 200;  // Debounce delay (milliseconds) to avoid multiple clicks from one contraction

// ====================== State Variables ======================
int lastEmgValue = 0;           // Previous EMG reading
unsigned long lastClickTime = 0;// Timestamp of the last click (for debouncing)
bool isClicked = false;         // Click state flag

void setup() {
  // Initialize serial communication (optional, for debugging EMG values)
  Serial.begin(9600);
  // Initialize mouse functionality (mandatory for mouse control)
  Mouse.begin();
  // Set analog pin as input (optional, explicit declaration for clarity)
  pinMode(emgPin, INPUT);
}

void loop() {
  // 1. Read current EMG analog value (0-1023, corresponding to 0-5V voltage)
  int currentEmgValue = analogRead(emgPin);
  
  // 2. Print current value to serial monitor (for debugging, can be removed)
  Serial.print("Current EMG Value: ");
  Serial.println(currentEmgValue);

  // 3. Check click conditions:
  // - Current value exceeds threshold
  // - Time since last click exceeds debounce delay
  // - Not in clicked state (avoid repeated triggers)
  if (currentEmgValue > emgThreshold && 
      millis() - lastClickTime > debounceDelay && 
      !isClicked) {
    
    // Execute mouse left-click (press + release)
    Mouse.click(MOUSE_LEFT);
    Serial.println("Mouse click triggered!"); // Debug prompt
    
    // Update state variables
    lastClickTime = millis();  // Record time of this click
    isClicked = true;          // Mark as clicked
  }
  // 4. Reset click state when EMG value is below threshold
  else if (currentEmgValue < emgThreshold) {
    isClicked = false;
  }

  // 5. Short delay to reduce CPU usage (adjust as needed)
  delay(100);
}