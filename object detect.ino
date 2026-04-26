#include<LiquidCrystal.h>
#include<Servo.h>
Servo myServo;
const int rs = 2,
          en = 3,
          d4 = 4,
          d5 = 5,
          d6 = 6,
          d7 = 7,
          trigPin = 8,
          echoPin = 9,
          redLED = 10,
          greenLED = 11,
          speaker = 13,
          minangle = 0,
          maxangle = 180,
          step = 1;

unsigned long lastBeepTime = 0;
unsigned long beepInterval = 0;
float duration, cm;
int pos = 0;
int lastState = -1;
int state;
        
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);//16 colloums,2rows
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);
  pinMode(redLED,OUTPUT);
  pinMode(greenLED,OUTPUT);
  pinMode(speaker,OUTPUT);
  myServo.attach(12);

}

void loop() {
  sweep(minangle,maxangle,step); 

  sweep(maxangle,minangle,step); 

}
float microsecondsToCentimeters(float microseconds){
  //sound's speed is 340 m/s or 29 ms per centimeters
  return microseconds/29/2;
}

void setRGB(int redValue, int greenValue) {
  analogWrite(redLED, redValue);
  analogWrite(greenLED, greenValue);
}

void sweep(int startangle,int endangle,int step){
  int dir;

  if (startangle == 0) {
    dir = step;      
  }else {
    dir = -step;     
  }

  for (int angle = startangle;(dir > 0) ? (angle <= endangle) : (angle >= endangle);angle += dir){
    myServo.write(angle);
    delay(15);
    scan();
  }
}


void scan(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  cm = microsecondsToCentimeters(duration);

  sound(cm);
  Serial.println(cm);

  lcd.clear();
  lcd.setCursor(5, 0);
  lcd.print(cm, 2);lcd.print("cm");

  lcd.setCursor(4, 1);
  if (cm < 10){
    lcd.print("danger!");
    
  }
  if(cm >= 10 and cm <20){
    lcd.print("caution!");
    
    
  }
  lcd.setCursor(7, 1);
  if( cm >20){
    lcd.print("OK");
    
  }
  if (cm < 10) {
    state = 0;   // danger
  }
  else if (cm < 20) {
    state = 1;   // caution (yellow)
  }
  else {
    state = 2;   // OK
  }

  if (state != lastState) {

    setRGB(0,0);
    if (state == 0) {
      setRGB(255, 0);
    }
    else if (state == 1) {
      setRGB(255, 255);
    }
    else {
      setRGB(0, 255);
    }
    lastState = state;
}
  
}

void sound(float cm){
  unsigned long now = millis();

  if (cm < 10) {
    beepInterval = 100;   
  }
  else if (cm < 20) {
    beepInterval = 300;   
  }
  else if (cm < 30) {
    beepInterval = 600;   
  }
  else {
    noTone(speaker);      
    return;
  }

  if (now - lastBeepTime >= beepInterval) {
    tone(speaker, 800, 50);  
    lastBeepTime = now;
  }
}


