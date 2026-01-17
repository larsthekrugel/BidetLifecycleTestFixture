#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4); // I2C address 0x27, 16 column and 2 rows

// Define the connection pins
const int pulsePin = 2; // Connect to PUL+
const int dirPin = 3;   // Connect to DIR+
//const int enablePin = 8; // Connect to ENA+
const int switchPinCW = 6; // Connect to middle switch
const int switchPinCCW = 7; // Connect to middle switch
const int pauseSwitch = 4; // Connect to left side switch
//const int startButton = 10;
const int stepButton = 5; // Connect to right side button
int cwSteps; // Sets amount of steps for clockwise rotation
int ccwSteps; // Sets amount of steps for counterclockwise rotation
int currSteps; // Used to reset motor position when setting rotation limits
int cwWait; // Time held for clockwise rotating cycle. Change to reduce or add time for wash cycle
int ccwWait; // Time held for counterclockwise cycle. Change to reduce or add time for wash cycle
int cycleWait; // Time held in between cycles.
int stepSpeedCycle; // Speed (in form of ms) for motor rotation when in lifecycle
int stepSpeedSet; // Speed (in form of ms) for motor rotation when setting rotation limits
int buttonBounce; // Speed (in form of ms) for removing button rebounding

long int numCycle; // Records number of cycles completed

enum {setCW, // swtich is pushed right
      setCCW, // switch is pushed left
      waitStart, // switch in middle, cwSteps and/or ccwSteps is > 0
      inCycle, // motor is in lifecycle test
      finishCycle}; // lifecycle test is finished

unsigned char switchState; // Used to set state of program

void setup() {

  lcd.init(); // initialize the lcd
  lcd.backlight(); // turn on backlight 

  Serial.begin(9600);

  // Set the pin modes
  pinMode(pulsePin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(switchPinCW, INPUT_PULLUP); // Inputs set to PULLUP to use grounding as on/off indicator
  pinMode(switchPinCCW, INPUT_PULLUP);
  pinMode(stepButton, INPUT_PULLUP);
  pinMode(pauseSwitch, INPUT_PULLUP);

  switchState = waitStart; // Initially set state to waitStart

  stepSpeedCycle = 20; // Change to increase/decrease speed of motor rotation when in cycle. Higher = slower, lower = faster
  stepSpeedSet = 50; // Change to increase/decrease speed of motor rotation when setting limits. Higher = slower, lower = faster
  buttonBounce = 30;
}

void loop() {

switch (switchState) {

  case setCW:
    digitalWrite(dirPin, HIGH); //set to have motor rotate CW. HIGH = Clockwise, LOW = Counterclockwise
    Serial.println("Set CW Rotation Steps");

    lcd.clear();  
    lcd.setCursor(0,1); 
    lcd.print("Set CW Turn Steps"); 
    lcd.setCursor(0,2);
    lcd.print("CW Steps: ");
    lcd.setCursor(10,2);
    lcd.print(cwSteps); // Print amount of steps recorded for setting clockwise rotation

    while (digitalRead(switchPinCW) == LOW) {

      if (digitalRead(stepButton) == LOW) { // When button is pressed or held down, will rotate motor
        digitalWrite(pulsePin, HIGH);
        delay(stepSpeedSet);
        digitalWrite(pulsePin, LOW);
        delay(stepSpeedSet);
        cwSteps++;
        currSteps++;
        Serial.print("CW Steps: ");
        Serial.println(cwSteps);
        lcd.setCursor(10,2);
        lcd.print(cwSteps);
        
    }

    } //end of while loop for CW switch

        digitalWrite(dirPin, LOW); // reverse direction to return to home

        for (int i = currSteps; i > 0; i--) { // returns motor to initial position
          digitalWrite(pulsePin, HIGH);
          delay(stepSpeedSet);
          digitalWrite(pulsePin, LOW);
          delay(stepSpeedSet);
          //Serial.println("step back"); 
      }

      currSteps = 0; // resets motor position memory
      switchState = waitStart; // bring state back to menu 
      Serial.println("Exit CW Set");
      break;

  case setCCW:
    digitalWrite(dirPin, LOW); //set to turn CCW
    Serial.println("Set CCW Rotation Steps");

    lcd.clear();
    lcd.setCursor(0,1);
    lcd.print("Set CCW Turn Steps");
    lcd.setCursor(0,2);
    lcd.print("CCW Steps: ");
    lcd.setCursor(11,2);
    lcd.print(ccwSteps);


    while (digitalRead(switchPinCCW) == LOW) {

    if (digitalRead(stepButton) == LOW) {
        digitalWrite(pulsePin, HIGH);
        delay(stepSpeedSet);
        digitalWrite(pulsePin, LOW);
        delay(stepSpeedSet);
        ccwSteps++;
        currSteps++;
        Serial.print("CCW Steps: ");
        Serial.println(ccwSteps);
        lcd.setCursor(11,2);
        lcd.print(ccwSteps);
    }

    } //end of while loop

        digitalWrite(dirPin, HIGH); //reverse direction

        for (int i = currSteps; i > 0; i--) {
          digitalWrite(pulsePin, HIGH);
          delay(stepSpeedSet);
          digitalWrite(pulsePin, LOW);
          delay(stepSpeedSet);
          Serial.println("step back");
      }

      currSteps = 0;
      switchState = waitStart;
      break;
  

    case waitStart:
      if (cwSteps == 0 && ccwSteps == 0) {
        Serial.println("Set Rotation Limits"); // Will not allow lifecycle to start if both rotation limits are not set 

        lcd.clear();
        lcd.setCursor(0,1);
        lcd.print("Set Rotation Limits");
        while (switchState == waitStart) { // Waits until user pushes rotation set switch

          if (digitalRead(switchPinCW) == LOW) {
          switchState = setCW;
          delay(buttonBounce);
          break;
          }

          if (digitalRead(switchPinCCW) == LOW) {
          switchState = setCCW;
          delay(buttonBounce);
          break;
    
          }
        }
      }

      if (cwSteps > 0 || ccwSteps > 0) { // Will allow lifecycle test to begin if one or both rotation limits are set
        Serial.println("Press start or set other rotational limit");
        Serial.print("CW Steps Set: ");
        Serial.println(cwSteps);
        Serial.print("CCW Steps Set: ");
        Serial.println(ccwSteps);

        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Press Start To Begin");
        lcd.setCursor(0,1);
        lcd.print("CW Steps Set: ");
        lcd.setCursor(14,1);
        lcd.print(cwSteps);
        lcd.setCursor(0,2);
        lcd.print("CCW Steps Set: ");
        lcd.setCursor(15,2);
        lcd.print(ccwSteps);

        while (switchState = waitStart) {
      
          if (digitalRead(stepButton) == LOW) { // Press step button to start lifecycle
          Serial.println("Starting Cycle");
          lcd.clear();
          lcd.setCursor(1,1);
          lcd.print("Starting Lifecycle");
          switchState = inCycle; // Brings state to inCycle
          delay(buttonBounce);
          break;
          }
      
          if (digitalRead(switchPinCW) == LOW) { //switch pushed right
          cwSteps = 0;
          switchState = setCW;
          delay(buttonBounce);
          break;
      }
          if (digitalRead(switchPinCCW) == LOW) { //switch pushed left
          ccwSteps = 0;
          switchState = setCCW;
          delay(buttonBounce);
          break;

          }
        } //while loop
      } 
      break;

      case inCycle:
      
      cwWait = 3000; // Change to increase or decrease time for each spray pattern to hold after clockwise rotation
      ccwWait = 3000; // Change to increase or decrease time for each spray pattern to hold after clockwise rotation
      cycleWait = 3000; // Change to increase or decrease wait time in between cycles.

      if (cwSteps == 0) { // If clockwise rotation was not set, does not run clockwise cycle
        cwWait = 0;
      }
      if (ccwSteps == 0) { // If counterclockwise rotation was not set, does not run counterclockwise cycle
        ccwWait = 0;
      }

      delay(cycleWait); // Wait 5 sec between running new cycle

      lcd.clear();
      lcd.setCursor(1,1);
      lcd.print("Lifecycle  Running");
      lcd.setCursor(0,2);
      lcd.print("Count: ");
      lcd.setCursor(7,2);
      lcd.print(numCycle);
      while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle
        delay(100);
        Serial.println("Paused");
      }

      digitalWrite(dirPin, HIGH); 
      Serial.println("CW Rotation");
      for (int i = cwSteps; i > 0; i--) {
        digitalWrite(pulsePin, HIGH);
        delay(stepSpeedCycle);
        digitalWrite(pulsePin, LOW);
        delay(stepSpeedCycle);

        while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle, mid-rotation
        delay(100);
        Serial.println("Paused");
      }
      }

      Serial.println("Wait CW Cycle");
      delay(cwWait);

      while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle
        delay(100);
        Serial.println("Paused");
      }

      digitalWrite(dirPin, LOW); //reverse direction
      Serial.println("Return to Center");

      for (int i = cwSteps; i > 0; i--) {
        digitalWrite(pulsePin, HIGH);
        delay(stepSpeedCycle);
        digitalWrite(pulsePin, LOW);
        delay(stepSpeedCycle);

        while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle, mid-rotation
        delay(100);
        Serial.println("Paused");
      }

      }

      Serial.println("At Center");
      delay (cycleWait);
      Serial.println("CCW Rotation");

      while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle
        delay(100);
        Serial.println("Paused");
      }

      for (int i = ccwSteps; i > 0; i--) {
        digitalWrite(pulsePin, HIGH);
        delay(stepSpeedCycle);
        digitalWrite(pulsePin, LOW);
        delay(stepSpeedCycle);

        while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle, mid-rotation
        delay(100);
        Serial.println("Paused");
      }

      } 
      Serial.println("Wait CCW Cycle");
      delay(ccwWait);

      digitalWrite(dirPin, HIGH); //reverse direction
      Serial.println("Return to Center");

      while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle
        delay(100);
        Serial.println("Paused");
      }
      
      for (int i = ccwSteps; i > 0; i--) {
        digitalWrite(pulsePin, HIGH);
        delay(stepSpeedCycle);
        digitalWrite(pulsePin, LOW);
        delay(stepSpeedCycle);

        while (digitalRead(pauseSwitch) == LOW) {  //Pausing mid cycle, mid-rotation
        delay(100);
        Serial.println("Paused");
      }

      } 

      numCycle++;
      Serial.print("Cycle Count: ");
      Serial.println(numCycle);
      lcd.setCursor(7,2);
      lcd.print(numCycle); // Update LCD screen with cycle count

      if (numCycle == 25000) {
        ccwSteps = 0;
      }

      if (numCycle > 75000) { // bring state to finish cycle once cycle count is reached
        switchState = finishCycle;
      }
      break;

      case (finishCycle):

     
      lcd.clear();
      lcd.setCursor(1,1);
      lcd.print("Lifecycle Finished");

       while (switchState = finishCycle) { // Waits for input to set new rotational limits
      
          if (digitalRead(switchPinCW) == LOW) { //switch pushed right
          cwSteps = 0;
          switchState = setCW;
          delay(20);
          break;
          }
          if (digitalRead(switchPinCCW) == LOW) { //switch pushed left
          ccwSteps = 0;
          switchState = setCCW;
          delay(20);
          break;
          }
        } //while loop

    
      default:
      switchState = waitStart;
      break;


  }
}
