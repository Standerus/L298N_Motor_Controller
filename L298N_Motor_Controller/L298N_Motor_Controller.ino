/*
 * Programme: Motor Controller L298N
 * Introduction: The purpose of this project was to create a programme to allow an L298N H-bridge to interface
 * with an Arduino Uno and control the speed and direction of a DC motor.
 *   - Potentiometer on A0 sets the motor speed (PWM on the L298N's ENA pin).
 *   - Push-button on pin 4 reverses the motor's direction each time it is pressed.
*/

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  PIN NUMBER ASSIGNMENTS
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
const int enA = 9;              // PWM output to L298N, used to control motor's speed
const int potentiometer = A0;   // Analog A0 pin connected to potentiometer

// Digital Outputs connected to L298N
const int in1 = 7;            // Input direction 1 set to pin 7; when high while in2 is low, motor goes forward
const int in2 = 2;            // Input direction 2 set to pin 2; when high while in1 is low, motor goes in reverse
const int button = 4;         // Push-button used to toggle motor's direction (10 kΩ pull-down, HIGH when pressed)
const int buttonLED = 13;     // Internal LED used to indicate button press reading

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  CONSTANTS
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
const unsigned long debounceTime = 50;     // ms the button reading must stay the same to count as a real change
const unsigned long ledFlashTime = 200;    // ms the LED stays on after a press
const unsigned long reverseDelay = 100;    // ms the motor is stopped before changing direction

/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  Variable Declarations
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
bool reverse = false;                 // false = forward, true = reverse
int lastPotValue = -1;                // previous pot reading
int newPotValue = 0;                  // current pot reading
int PWMOutput = 0;                    // PWM value to be written to L298N via pin 9 (enA)

int buttonState = LOW;                // debounced button state
int lastButtonReading = LOW;          // raw reading from the previous loop
unsigned long lastChangeTime = 0;     // time the raw reading last changed
unsigned long ledOnTime = 0;          // time the LED was switched on
bool ledOn = false;

void setup()
{
  Serial.begin(9600);

  // Output declarations
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(buttonLED, OUTPUT);

  // Input declarations
  pinMode(potentiometer, INPUT);
  pinMode(button, INPUT);

  // Set initial motor direction to forward
  setDirection(false);
}

void loop()
{
    unsigned long now = millis();

    // ---- Speed control ----
    newPotValue = analogRead(potentiometer);     // Read the voltage from the pot (10-bit ADC, 0 --> 1023)
    PWMOutput = map(newPotValue, 0, 1023, 0, 255);  // Scale the pot's value to a range of 0 --> 255
    analogWrite(enA, PWMOutput);                 // Send PWM value to L298N's enable pin

    // Print potentiometer reading only if it has changed by more than the ADC noise
    if (abs(newPotValue - lastPotValue) > 2)
    {
        Serial.print("Potentiometer Reading: ");
        Serial.println(newPotValue);

        lastPotValue = newPotValue;
    }

    // ---- Direction button (debounced with millis(), so the loop never stops) ----
    int reading = digitalRead(button);

    if (reading != lastButtonReading)
    {
        lastChangeTime = now;                    // reading changed, restart the debounce timer
    }

    if ((now - lastChangeTime) > debounceTime && reading != buttonState)
    {
        buttonState = reading;

        if (buttonState == HIGH)                 // act only on the press, not the release
        {
            reverse = !reverse;

            // Safety pause: stop the motor before reversing to protect the motor and driver
            analogWrite(enA, 0);
            delay(reverseDelay);
            setDirection(reverse);

            // Turn on the LED to show the press was registered
            digitalWrite(buttonLED, HIGH);
            ledOn = true;
            ledOnTime = now;
        }
    }

    lastButtonReading = reading;

    // Turn the LED off once its flash time has passed
    if (ledOn && (now - ledOnTime) >= ledFlashTime)
    {
        digitalWrite(buttonLED, LOW);
        ledOn = false;
    }
}

// Set the L298N direction inputs and report the new direction on the serial monitor
void setDirection(bool rev)
{
    if (rev)
    {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
        Serial.println("Reverse motor rotation enabled");
    }

    else
    {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
        Serial.println("Forward motor rotation enabled");
    }
}
