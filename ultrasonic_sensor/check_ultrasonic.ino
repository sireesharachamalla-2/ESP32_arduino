#define trigPin 5
#define echoPin 18

long duration;
int distance;
int objectThreshold = 15;  
bool objectPresent = false; 

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("Object detection started...");
}

void loop() {
  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);  
  distance = duration * 0.0343 / 2;          

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  
  if (distance > 0 && distance < objectThreshold && !objectPresent) {
    objectPresent = true;
    Serial.println("Object Enter");
  }

  
  if ((distance >= objectThreshold || distance == 0) && objectPresent) {
    objectPresent = false;
    Serial.println("Exited");
  }

  delay(500); 
}
