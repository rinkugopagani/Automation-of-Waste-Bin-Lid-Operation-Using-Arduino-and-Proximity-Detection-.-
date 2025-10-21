#include <Servo.h>  

Servo lidServo;

const int trigPin = 9; 
const int echoPin = 10; 
long duration;
float distance;

void setup() {
  lidServo.attach(3);     
  lidServo.write(0);      
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);     
}

float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);  
  distance = duration * 0.034 / 2;    
  return distance;
}

void openLid() {
  lidServo.write(90); 
}

void closeLid() {
  lidServo.write(0);  
}

void loop() {
  float dist = readDistance();  

  Serial.print("Distance: ");
  Serial.print(dist);
  Serial.println(" cm");

  if (dist < 20) {  
    openLid();
    Serial.println("Dustbin Open");
    delay(3000);   
  } else {
    closeLid();
    Serial.println("Dustbin Closed");
  }

  delay(500);  
}
