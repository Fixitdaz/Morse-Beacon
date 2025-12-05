Arduino Morse Beacon / Foxhunt Transmitter

Authors: fixitdaz, M7ENP

Library: markfickett/arduinomorse

This Arduino project functions as either a CW (Morse Code) Beacon or a Foxhunt Transmitter. It uses the arduinomorse library to generate Morse code on an output pin (for keying a radio) or a speaker pin (for audio tones).

Features

Beacon Mode (mode = 0): Keys a radio transmitter at set intervals.

Foxhunt Mode (mode = 1): Transmits an audio tone continuously for a set duration, then pauses.

Status LEDs: RGB LED indication for Standby (Green), Beacon Transmit (Blue), and Foxhunt Transmit (Red).

Dependencies

This sketch requires the arduinomorse library. It is not available in the Arduino Library Manager and must be installed manually.

Download the ZIP from https://github.com/markfickett/arduinomorse.

Extract the ZIP file.

Rename the folder arduinomorse-master to arduinomorse.

Move the folder to your Arduino libraries directory:

Windows: Documents\Arduino\libraries\

Mac: Documents/Arduino/libraries/

Linux: ~/Arduino/libraries

Restart the Arduino IDE.

Configuration

Edit the variables at the top of the .ino file to change settings:

mode: Set to 0 for Beacon, 1 for Foxhunt.

beacon_call: Your callsign/message (Must be lowercase).

key_speed: WPM (Words Per Minute).

interval: Time in seconds between transmissions.

repeat: Duration of transmission in Foxhunt mode.

Wiring

RGB LED (Common Anode)

Pin 7: Blue Leg (Beacon TX)

Pin 8: Green Leg (Standby)

Pin 9: Red Leg (Foxhunt TX)

5V: Common Anode

Output

Pin 11: Speaker/Buzzer + (Foxhunt Audio)

Pin 12: Radio PTT/Key line (Use a relay or optocoupler)

License

This project is licensed under the GNU General Public License v3.0. See the LICENSE file for details.