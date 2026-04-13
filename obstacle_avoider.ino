#include <Servo.h>

const int trigPin = 11;
const int echoPin = 12;
const int servoPin = 13;

Servo myservo;

long duration;
int distance;
int distance_f;
int distance_r;
int distance_l;
int maxLowDistance = 50;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(4, OUTPUT);

  myservo.attach(servoPin);
  myservo.write(90);

  Serial.begin(9600);
}

long ping() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.0344 / 2;
  
  return distance;
}

void get_Distance() {
  distance_r = ping(); 

  myservo.write(0);
  delay(500);
  distance_r = ping();

  myservo.write(180); 
  delay(500);
  distance_l = ping();

  myservo.write(90);
}

void front() {
  Serial.println("Front Move");
  digitalWrite(9, HIGH); 
  digitalWrite(8, LOW);
  digitalWrite(5, LOW); 
  digitalWrite(4, LOW);
}

void right() {
  digitalWrite(9, LOW);
  digitalWrite(8, HIGH); 
  digitalWrite(5, LOW); 
  digitalWrite(4, LOW);
}

void left() {
  digitalWrite(9, LOW); 
  digitalWrite(8, LOW);
  digitalWrite(5, HIGH); 
  digitalWrite(4, LOW);
}

void back() {
  Serial.println("Back Move");
  digitalWrite(9, LOW); 
  digitalWrite(8, LOW);
  digitalWrite(5, LOW); 
  digitalWrite(4, HIGH); 
}

void Break() {
  digitalWrite(9, LOW); 
  digitalWrite(8, LOW);
  digitalWrite(5, LOW); 
  digitalWrite(4, LOW);
}

void loop() {
  distance_f = ping();

  if (distance_f > maxLowDistance) {
    front();
    delay(300);
  }

  else {
    Break();
    get_Distance();

    if (distance_r > maxLowDistance) {
      right();
      delay(300);
      front();
    }

    else if (distance_l > maxLowDistance) {
      left();
      delay(300);
      front();
    }

    else {
      back();
      delay(300);
      Break();
    }
  }
}

void displayDistance() {
  Serial.print("Right Distance: ");
  Serial.print(distance_r);
  Serial.print("Front Distance: ");
  Serial.print(distance_f);
  Serial.print("Left Distance: ");
  Serial.print(distance_l);
}
