// Arduino Uno: ultrasonic obstacle avoidance proof of concept
int m1a=4, m1b=5, m2a=6, m2b=7, m3a=9, m3b=10, m4a=11, m4b=12;
#define trigPin 2
#define echoPin 3

void setup() {
  pinMode(m1a,OUTPUT); pinMode(m1b,OUTPUT);
  pinMode(m2a,OUTPUT); pinMode(m2b,OUTPUT);
  pinMode(m3a,OUTPUT); pinMode(m3b,OUTPUT);
  pinMode(m4a,OUTPUT); pinMode(m4b,OUTPUT);
  pinMode(trigPin,OUTPUT); pinMode(echoPin,INPUT);
  Serial.begin(9600);
  randomSeed(analogRead(0));
}
long getDistance() {
  digitalWrite(trigPin,LOW); delayMicroseconds(2);
  digitalWrite(trigPin,HIGH); delayMicroseconds(10);
  digitalWrite(trigPin,LOW);
  long duration=pulseIn(echoPin,HIGH);
  return duration*0.034/2;
}
void loop() {
  long distance=getDistance();
  Serial.print("Distance: "); Serial.println(distance);
  if(distance>0 && distance<30) { stopMotors(); delay(200); turnRandom(); }
  else runForward();
  delay(100);
}
void runForward() {
  digitalWrite(m1a,HIGH); digitalWrite(m1b,LOW);
  digitalWrite(m2a,HIGH); digitalWrite(m2b,LOW);
  digitalWrite(m3a,HIGH); digitalWrite(m3b,LOW);
  digitalWrite(m4a,HIGH); digitalWrite(m4b,LOW);
}
void stopMotors() {
  digitalWrite(m1a,LOW); digitalWrite(m1b,LOW);
  digitalWrite(m2a,LOW); digitalWrite(m2b,LOW);
  digitalWrite(m3a,LOW); digitalWrite(m3b,LOW);
  digitalWrite(m4a,LOW); digitalWrite(m4b,LOW);
}
void turnRandom() { if(random(0,2)==0) turnLeft(); else turnRight(); }
void turnLeft() {
  digitalWrite(m1a,LOW); digitalWrite(m1b,HIGH);
  digitalWrite(m2a,LOW); digitalWrite(m2b,HIGH);
  digitalWrite(m3a,HIGH); digitalWrite(m3b,LOW);
  digitalWrite(m4a,HIGH); digitalWrite(m4b,LOW);
  delay(400);
}
void turnRight() {
  digitalWrite(m1a,HIGH); digitalWrite(m1b,LOW);
  digitalWrite(m2a,HIGH); digitalWrite(m2b,LOW);
  digitalWrite(m3a,LOW); digitalWrite(m3b,HIGH);
  digitalWrite(m4a,LOW); digitalWrite(m4b,HIGH);
  delay(400);
}
