// Arduino Uno: LiFi-controlled differential-drive robot receiver
// Packet: START, COMMAND, DURATION, CHECKSUM, END.
// DURATION is received/logged, but is not used to time motor movement.
int m1a=4, m1b=5, m2a=6, m2b=7, m3a=9, m3b=10, m4a=11, m4b=12;
#define trigPin 2
#define echoPin 3
#define receiverPin A0
#define BIT_TIME 100
#define START_BYTE 0xAA
#define END_BYTE 0x55
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 5
#define COMMAND_TIMEOUT 3000
unsigned long lastValidCommand=0;

void setup() {
  pinMode(m1a,OUTPUT); pinMode(m1b,OUTPUT);
  pinMode(m2a,OUTPUT); pinMode(m2b,OUTPUT);
  pinMode(m3a,OUTPUT); pinMode(m3b,OUTPUT);
  pinMode(m4a,OUTPUT); pinMode(m4b,OUTPUT);
  pinMode(trigPin,OUTPUT); pinMode(echoPin,INPUT);
  pinMode(receiverPin,INPUT);
  Serial.begin(9600); stopMotors(); lastValidCommand=millis();
  Serial.println("LiFi Robot Receiver Ready");
}
void loop() {
  if(analogRead(receiverPin)<500) receivePacket();
  if(millis()-lastValidCommand>COMMAND_TIMEOUT) stopMotors();
}
void receivePacket() {
  byte packet[5];
  for(int i=0;i<5;i++) packet[i]=receiveByte();
  if(packet[0]!=START_BYTE) { Serial.println("ERROR: Invalid START byte"); stopMotors(); return; }
  if(packet[4]!=END_BYTE) { Serial.println("ERROR: Invalid END byte"); stopMotors(); return; }
  if(packet[1]<FORWARD || packet[1]>STOP) { Serial.println("ERROR: Invalid command"); stopMotors(); return; }
  byte expectedChecksum=(packet[1]+packet[2])%256;
  if(packet[3]!=expectedChecksum) { Serial.println("ERROR: Checksum failed"); stopMotors(); return; }
  lastValidCommand=millis();
  Serial.print("VALID PACKET | Command = "); Serial.print(packet[1]);
  Serial.print(" | Duration = "); Serial.println(packet[2]);
  switch(packet[1]) {
    case FORWARD: runForward(); break;
    case BACKWARD: runBackward(); break;
    case LEFT: turnLeft(); break;
    case RIGHT: turnRight(); break;
    case STOP: stopMotors(); break;
  }
}
byte receiveByte() {
  byte value=0;
  while(analogRead(receiverPin)<500) { }
  delay(BIT_TIME/2);
  for(int i=0;i<8;i++) {
    if(analogRead(receiverPin)<500) value|=(1<<i);
    delay(BIT_TIME);
  }
  delay(BIT_TIME);
  return value;
}
void runForward() {
  digitalWrite(m1a,HIGH); digitalWrite(m1b,LOW);
  digitalWrite(m2a,HIGH); digitalWrite(m2b,LOW);
  digitalWrite(m3a,HIGH); digitalWrite(m3b,LOW);
  digitalWrite(m4a,HIGH); digitalWrite(m4b,LOW);
}
void runBackward() {
  digitalWrite(m1a,LOW); digitalWrite(m1b,HIGH);
  digitalWrite(m2a,LOW); digitalWrite(m2b,HIGH);
  digitalWrite(m3a,LOW); digitalWrite(m3b,HIGH);
  digitalWrite(m4a,LOW); digitalWrite(m4b,HIGH);
}
void turnLeft() {
  digitalWrite(m1a,LOW); digitalWrite(m1b,HIGH);
  digitalWrite(m2a,LOW); digitalWrite(m2b,HIGH);
  digitalWrite(m3a,HIGH); digitalWrite(m3b,LOW);
  digitalWrite(m4a,HIGH); digitalWrite(m4b,LOW);
}
void turnRight() {
  digitalWrite(m1a,HIGH); digitalWrite(m1b,LOW);
  digitalWrite(m2a,HIGH); digitalWrite(m2b,LOW);
  digitalWrite(m3a,LOW); digitalWrite(m3b,HIGH);
  digitalWrite(m4a,LOW); digitalWrite(m4b,HIGH);
}
void stopMotors() {
  digitalWrite(m1a,LOW); digitalWrite(m1b,LOW);
  digitalWrite(m2a,LOW); digitalWrite(m2b,LOW);
  digitalWrite(m3a,LOW); digitalWrite(m3b,LOW);
  digitalWrite(m4a,LOW); digitalWrite(m4b,LOW);
}
