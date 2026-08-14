// Pin Definitions
const int eyeSensorPin = A0;   // IR Sensor connected to Analog Pin 0
const int buzzerPin = 9;       // Buzzer connected to Digital Pin 9

// Settings
int blinkThreshold = 600;      // Adjust based on sensor's serial readings
int drowsinessTime = 500;      // Time in milliseconds to trigger alarm

unsigned long closedStartTime = 0;
bool isClosed = false;

void setup() {
    pinMode(buzzerPin, OUTPUT);
    Serial.begin(9600);        // For calibration
}

void loop() {
    int sensorValue = analogRead(eyeSensorPin);

    // High value usually means eyelid is closed (reflecting IR)
    if (sensorValue > blinkThreshold) {

        if (!isClosed) {
            // Record the exact moment the eye closed
            closedStartTime = millis();
            isClosed = true;
        }

        // Check if the eye has been closed longer than the allowed time
        if (millis() - closedStartTime > drowsinessTime) {
            digitalWrite(buzzerPin, HIGH);
        }

    } else {
        // Eye is open: turn off buzzer and reset timer
        digitalWrite(buzzerPin, LOW);
        isClosed = false;
    }
}
