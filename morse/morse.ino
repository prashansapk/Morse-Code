har message[64];
byte idx = 0;

const char* MORSE_TABLE[36] = {
  // A–Z
  ".-",    // A
  "-...",  // B
  "-.-.",  // C
  "-..",   // D
  ".",     // E
  "..-.",  // F
  "--.",   // G
  "....",  // H
  "..",    // I
  ".---",  // J
  "-.-",   // K
  ".-..",  // L
  "--",    // M
  "-.",    // N
  "---",   // O
  ".--.",  // P
  "--.-",  // Q
  ".-.",   // R
  "...",   // S
  "-",     // T
  "..-",   // U
  "...-",  // V
  ".--",   // W
  "-..-",  // X
  "-.--",  // Y
  "--..",  // Z

  // 0–9
  "-----", // 0
  ".----", // 1
  "..---", // 2
  "...--", // 3
  "....-", // 4
  ".....", // 5
  "-....", // 6
  "--...", // 7
  "---..", // 8
  "----."  // 9
};

int dotDuration = 300;
int dashDuration = 1500;
int intraCharOffDuration = 400;
int interCharOffDuration = 1500;


// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  Serial.begin(9600);

  // Below 2 lines to wait for Serial Monitor to be ready
  while (!Serial) {}   // safe for USB boards
  Serial.println("Ready. Type something:");

  pinMode(LED_BUILTIN, OUTPUT);
}

// the run function runs once
void loop() {
/*********************       Take Input     *******************/
  while (true) {
    if (Serial.available()) {
      char c = Serial.read();
      if (c == '\n') {          // Enter pressed
        message[idx] = '\0';    // null-terminate
        break;
      }

      if (c != '\r' && idx < sizeof(message) - 1) {
        message[idx++] = c;
      }
    }
  }
/***************************************************************/  

  Serial.print("You typed ");
  Serial.println(message); 

  String msg = String(message); // Convert character array message into String

  int i,j, l = msg.length(), morseLen;

  for(i=0; i<l; i++) {
    char c = msg[i];
    int ascii = c+0;
    
    // Convert lower case letter s to Upper Case
    if(ascii >= 97 && ascii <= 123) {
      ascii = ascii - 32;
    }

    int index = ascii - 65;

    String morseCode = MORSE_TABLE[index];

    Serial.println(morseCode);

    morseLen = morseCode.length();

    for(j=0; j<morseLen; j++) {
      char dotOrDash = morseCode[j];

      if(dotOrDash == '.') {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(dotDuration);                    
        digitalWrite(LED_BUILTIN, LOW); 
        delay(intraCharOffDuration);    
      }
      else {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(dashDuration);                    
        digitalWrite(LED_BUILTIN, LOW); 
        delay(intraCharOffDuration);    
      }
    }
    digitalWrite(LED_BUILTIN, LOW); 
    delay(interCharOffDuration);
  }

  while (true) {} // Stop the infinite loop
}

