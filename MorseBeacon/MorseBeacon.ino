// Author: fixitdaz, M7ENP
// Modified to use markfickett/arduinomorse library
/*
 This program is free software: you can redistribute it and/or modify
 it under the terms of the version 3 GNU General Public License as
 published by the Free Software Foundation.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU General Public License for more details.
*/

// DEPENDENCY: markfickett/arduinomorse Library
// This library is NOT in the Library Manager. Install manually from GitHub.

#include <morse.h> 

#define blue 7    // Blue Led Pin
#define green 8   // Green LED Pin
#define red 9     // Red Led Pin 

const int mode = 0;   // Mode 0 = Beacon 1 = Foxhunt
const char beacon_call[] = "de m7enp beacon";   // Message to Send (MUST BE LOWERCASE)
const int key_speed = 20;   // CW send speed in WPM
int interval = 10;     // Timer interval in seconds
int repeat = 1; // Repeat message time in seconds - must be a minimum of 1
const int beep_pin = 11; // Pin for CW tone (used in Foxhunt Mode)
int key_pin = 12;   // Pin for PTT/Rig Key (used in Beacon Mode)

long end_time;   // Foxhunt timing
bool first_pass = true;   // Flag to tell us this is the first time through
unsigned long offset = 0L;   // Timer value

// Create sender objects for both modes
LEDMorseSender keySender(key_pin);     // For Beacon mode (keying rig)
SpeakerMorseSender beepSender(beep_pin); // For Foxhunt mode (audio tone)

// Timer function - returns the time in seconds since last Timer Reset
unsigned long Timer()
{
  return (millis() - offset) / 1000;   // return time in seconds
}

// Timer Reset function
void TimerReset(unsigned long val = 0L)
{
  offset = millis() - val;   
}

void setup()
{
  pinMode(key_pin, OUTPUT);            // set PTT/Key pin to output
  pinMode(red, OUTPUT);   // Set up the LED pins for output
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);   
  digitalWrite(key_pin, LOW); // Turn off the PTT/Key relay
  
  // Setup both senders
  keySender.setup();
  keySender.setWPM(key_speed);
  beepSender.setup();
  beepSender.setWPM(key_speed);
  
  ledOff();   // Turn off the LED
  delay(5000);   // Wait 5 seconds
  TimerReset();   // Reset the Timer to zero
  ledGreen();   // Turn on the Green LED to indicate Beacon/Keyer ready
}   // End Setup Loop

void loop()   // Main Program Loop
{
  
  if (Timer() > interval || first_pass)   // Send if the Timer has expired or if this is the first time through
  {
    
    first_pass = false;   // Set the flag to off

    if (mode == 0)   // Beacon Mode (Keying Rig)
    {
      ledBlue();   // Turn on the Blue LED to indicate Beacon Message Transmitting
      digitalWrite(key_pin, HIGH); // Key the PTT/Rig at the start of transmission
      
      keySender.setMessage(String(beacon_call));
      keySender.startSending();
      
      // Wait for transmission to complete
      while(keySender.continueSending()) {
        delay(1); // Keep calling continueSending until done
      }
      
      digitalWrite(key_pin, LOW);   // Turn off the PTT
    } 
    else // Foxhunt Mode
    {
      ledRed();   // Turn on the Red LED to indicate Foxhunt Message Transmitting
      digitalWrite(key_pin, HIGH);   // Key the PTT
      
      end_time = Timer() + repeat;   // Repeat the message until the repeat time has expired
      
      while(Timer() < end_time)   // Check to make sure repeat timer has not expired
      {
        beepSender.setMessage(String(beacon_call) + " "); // Add space between repeats
        beepSender.startSending();
        
        // Wait for this transmission to complete
        while(beepSender.continueSending()) {
          delay(1);
        }
      }
      
      digitalWrite(key_pin, LOW);   // Make sure the PTT is off
    }
    
    ledGreen();   // Turn the LED Green to indicate Ready condition
    TimerReset();   // Reset the timer to restart the Interval between messages
  }
  
  delay(10); // Small delay to prevent tight loop
}   // End of Loop

// LED Off function
void ledOff()
{
  digitalWrite(red, HIGH);   // Set all RBG LED pins High (Off)
  digitalWrite(green, HIGH);
  digitalWrite(blue, HIGH);
}

// RED LED ON function
void ledRed()
{
  digitalWrite(red, LOW);   // Turn on the RGB Red LED On
  digitalWrite(green, HIGH);
  digitalWrite(blue, HIGH);
}

// Green LED ON function
void ledGreen()
{
  digitalWrite(red, HIGH);
  digitalWrite(green, LOW);   // Turn on the RGB Green LED On
  digitalWrite(blue, HIGH);
}

// Blue LED ON function
void ledBlue()
{
  digitalWrite(red, HIGH);
  digitalWrite(green, HIGH);
  digitalWrite(blue, LOW);   // Turn on the RGB Blue LED On
}