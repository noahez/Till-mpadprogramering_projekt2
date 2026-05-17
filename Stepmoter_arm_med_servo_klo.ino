
// lägger till servo libraryt så jag kan styra servosen
#include <Servo.h>
// skapar servo objekt
Servo myservo;
Servo myservo2;

// variabler
bool openclose = false;  // håller koll på om gripklon är öpen eller stängd
bool closeagin = true;   // ser till att man åste släppa knappen för att kunna öpna/stänga igen
// variabler för potensiometernas pin(s)
const int pot1pin = A2;
const int pot2pin = A1;
// används för att bevara vad pot1pin och pot2pin är på
int pot1Val = 0;
int pot2Val = 0;
// sparar hur många steg den har gått totalt i varge led
int posistionstorex = 0;
int posistionstorey = 0;
// variabler för det verse pins
const int enPin = 8;
const int stepXPin = 2;  //X.STEP
const int dirXPin = 5;   // X.DIR
const int stepYPin = 3;  //Y.STEP
const int dirYPin = 6;   // Y.DIR
int stepPin = stepYPin;
int dirPin = dirYPin;
// mängden tid som går mellan varge pulls till stepmotorn båda är micro den andras namn är fel
int pulseWidthMicros = 1200;  // microseconds
int millisBtwnSteps = 1200;

void setup() {
  Serial.begin(9600);  // startar seriel monitorn
  //startar alla pins
  pinMode(enPin, OUTPUT);
  digitalWrite(enPin, LOW);
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(stepXPin, OUTPUT);
  pinMode(dirXPin, OUTPUT);
  // använder input_pullup för att använda den inbyggda resistorn för knapparna
  pinMode(10, INPUT_PULLUP);
  pinMode(9, INPUT_PULLUP);

  Serial.println(F("CNC Shield Initialized"));
  // startar båda servosen på sina pins
  myservo.attach(11);
  myservo2.attach(12);

  // startar med gripklon öppen
  myservo.write(130);
  myservo2.write(50);
}

void loop() {
  // kollar vad potensiometerna är på
  pot1Val = analogRead(pot1pin);
  pot2Val = analogRead(pot2pin);
  // printar ut ur långt projektet är från orginal positonen
  Serial.print("posstorex");
  Serial.println(posistionstorex);
  Serial.print("posstorey");
  Serial.println(posistionstorey);
  // ifall potesniometer 1 är under 341 så rör den armen uppot i y led
  while (pot1Val < 341) {
    digitalWrite(dirPin, LOW);              // gör så att stepmotorn kopplad till y på cnc shielden går motsols
    digitalWrite(stepPin, HIGH);            // gör så att stepmotorn flyttas ett steg
    delayMicroseconds(pulseWidthMicros);    // pausar i macro sekunder
    digitalWrite(stepPin, LOW);             // ställer om stepmotorn så att den kan ta ett till steg
    delayMicroseconds(millisBtwnSteps);     // pausar i macro sekunder
    posistionstorey = posistionstorey + 1;  // räknar hur många steg den har tagit från där den började i y led
    // kollar om pos1val och pos2val ifall dem har gått utanför intervallet för dena operation
    pot1Val = analogRead(pot1pin);
    // pot2Val = analogRead(pot2pin);
    // printar pos1val och pos2val till serialmonitorn
    Serial.println(analogRead(pot1pin));
    //  Serial.println(analogRead(pot2pin));
  }
  // ifall potesniometer 1 är över 681 så rör den armen nedot i y led

  while (pot1Val > 681) {
    digitalWrite(dirPin, HIGH);             /// gör så att stepmotorn kopplad till y på cnc shielden går medsols
    digitalWrite(stepPin, HIGH);            // gör så att stepmotorn flyttas ett steg
    delayMicroseconds(pulseWidthMicros);    // pausar i macro sekunder
    digitalWrite(stepPin, LOW);             // ställer om stepmotorn så att den kan ta ett till steg
    delayMicroseconds(millisBtwnSteps);     // pausar i macro sekunder
    posistionstorey = posistionstorey - 1;  // räknar hur många steg den har tagit från där den började i x led
                                            // kollar om pos1val och pos2val ifall dem har gått utanför intervallet för dena operation
    pot1Val = analogRead(pot1pin);
    // pot2Val = analogRead(pot2pin);
    // printar pos1val och pos2val till serialmonitorn
    Serial.println(analogRead(pot1pin));
    //  Serial.println(analogRead(pot2pin));
  }
  // ifall potesniometer 2 är under 341 så rör den armen åt vänster
  while (pot2Val < 341) {
    digitalWrite(dirXPin, HIGH);            // gör så att stepmotorn kopplad till x på cnc shielden går medsols
    digitalWrite(stepXPin, HIGH);           // gör så att stepmotorn flyttas ett steg
    delayMicroseconds(pulseWidthMicros);    // pausar i macro sekunder
    digitalWrite(stepXPin, LOW);            // ställer om stepmotorn så att den kan ta ett till steg
    delayMicroseconds(millisBtwnSteps);     // pausar i macro sekunder
    posistionstorex = posistionstorex + 1;  // räknar hur många steg den har tagit från där den började i x led
                                            // kollar pos2val ifall dem har gått utanför intervallet för dena operation
    // pot1Val = analogRead(pot1pin);
    pot2Val = analogRead(pot2pin);
    // printar  pos2val till serialmonitorn
    Serial.println(analogRead(pot2pin));
  }

  // ifall potesniometer 2 är över 681 så rör den armen åt höger
  while (pot2Val > 681) {
    digitalWrite(dirXPin, LOW);             // gör så att stepmotorn kopplad till x på cnc shielden går motsols
    digitalWrite(stepXPin, HIGH);           // gör så att stepmotorn flyttas ett steg
    delayMicroseconds(pulseWidthMicros);    // pausar i macro sekunder
    digitalWrite(stepXPin, LOW);            // ställer om stepmotorn så att den kan ta ett till steg
    delayMicroseconds(millisBtwnSteps);     // pausar i macro sekunder
    posistionstorex = posistionstorex - 1;  // räknar hur många steg den har tagit från där den började
                                            // kollar om pos1val och pos2val ifall dem har gått utanför intervallet för dena operation
    // pot1Val = analogRead(pot1pin);
    pot2Val = analogRead(pot2pin);
    // printar pos1val och pos2val till serialmonitorn
    // Serial.println(analogRead(pot1pin));
    Serial.println(analogRead(pot2pin));
  }
  // ifall knappen är ned trykt och gripklon är stänged och knappen har varit ike nedtrykt så går den tillbaka antingen till positionene porjektet startade i eller positionen som sattes via knappen till satt pin 9 och sedan öpnnar den gripklon
  if (openclose == false and digitalRead(10) == LOW and closeagin == true) {
    // ifall projektet har gått längre motsols i gämförelse med medsols så går den antalet steg från orginal medsols i x led
    if (posistionstorex < 0) {
      for (int i = 0; i < posistionstorex * -1; i++) {
        digitalWrite(dirXPin, HIGH);          // gör så att stepmotorn kopplad till x på cnc shielden går medsols
        digitalWrite(stepXPin, HIGH);         // gör så att stepmotorn flyttas ett steg
        delayMicroseconds(pulseWidthMicros);  // pausar i macro sekunder
        digitalWrite(stepXPin, LOW);          // ställer om stepmotorn så att den kan ta ett till steg
        delayMicroseconds(millisBtwnSteps);   // pausar i macro sekunder
      }
    }
    // ifall projektet har gått längre medsols i gämförelse med motsols så går den antalet steg från orginal motsols i x led
    if (posistionstorex > 0) {
      for (int i = 0; i < posistionstorex; i++) {
        digitalWrite(dirXPin, LOW);           // gör så att stepmotorn kopplad till x på cnc shielden går medsols
        digitalWrite(stepXPin, HIGH);         // gör så att stepmotorn flyttas ett steg
        delayMicroseconds(pulseWidthMicros);  // pausar i macro sekunder
        digitalWrite(stepXPin, LOW);          // ställer om stepmotorn så att den kan ta ett till steg
        delayMicroseconds(millisBtwnSteps);   // pausar i macro sekunder
                                              // ifall projektet har gått längre motsols i gämförelse med medsols så går den antalet steg från orginal medsols i y led
      }
    }
    if (posistionstorey < 0) {
      for (int i = 0; i < posistionstorey * -1; i++) {
        digitalWrite(dirPin, LOW);            // gör så att stepmotorn kopplad till x på cnc shielden går medsols
        digitalWrite(stepPin, HIGH);          // gör så att stepmotorn flyttas ett steg
        delayMicroseconds(pulseWidthMicros);  // pausar i macro sekunder
        digitalWrite(stepPin, LOW);           // ställer om stepmotorn så att den kan ta ett till steg
        delayMicroseconds(millisBtwnSteps);   // pausar i macro sekunder
      }
    }
    // ifall projektet har gått längre medsols i gämförelse med motsols så går den antalet steg från orginal motsols i y led
    if (posistionstorey > 0) {
      for (int i = 0; i < posistionstorey; i++) {
        digitalWrite(dirPin, HIGH);           // gör så att stepmotorn kopplad till x på cnc shielden går medsols
        digitalWrite(stepPin, HIGH);          // gör så att stepmotorn flyttas ett steg
        delayMicroseconds(pulseWidthMicros);  // pausar i macro sekunder
        digitalWrite(stepPin, LOW);           // ställer om stepmotorn så att den kan ta ett till steg
        delayMicroseconds(millisBtwnSteps);   // pausar i macro sekunder
      }
    }
    //ställer om mängden projektet har rörtsig till noll
    posistionstorey = 0;
    posistionstorex = 0;
    // öppnar gripklon
    myservo.write(130);
    myservo2.write(50);
    Serial.println("open");
    delay(1000);
    // ser till att nästa knapptryck stänger istället för att öppna
    openclose = true;
    // ser till att man behöver släppa knappen för att stänga klon
    closeagin = false;
  }
  // Ifall knappen inte är nedtrykt låter den gripklon att ändras
  if (digitalRead(10) == HIGH) {
    closeagin = true;
  }
  // ifall knappen är ned trykt och gripklon är öppen och knappen har varit ike nedtrykt så stänger den gripklon
  if (openclose == true and digitalRead(10) == LOW and closeagin == true) {
    myservo.write(0);
    myservo2.write(180);
    Serial.println("closed");
    delay(1000);
    openclose = false;
    closeagin = false;
  }
  // ställer om vart orginal positionen är till nuvarande
  if (digitalRead(9) == LOW) {
    posistionstorey = 0;
    posistionstorex = 0;
  }
}
