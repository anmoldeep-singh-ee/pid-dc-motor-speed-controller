// Closed-Loop PID DC Motor Speed Controller (Arduino Uno/Nano)
// IR Speed Sensor OUT -> Pin 2 (Interrupt 0)
// Motor Driver ENA -> Pin 9 (PWM), IN1 -> Pin 7, IN2 -> Pin 8

const uint8_t IR_PIN = 2;
const uint8_t ENA_PIN = 9;
const uint8_t IN1_PIN = 7;
const uint8_t IN2_PIN = 8;

const uint8_t PULSES_PER_REV = 1;      // Change if using multiple slots/blades
const unsigned long SAMPLE_MS = 50;    // 50 ms PID loop period

volatile unsigned long pulseCount = 0;

// PID tuning parameters (start conservative and tune on hardware)
float kp = 0.08;
float ki = 0.04;
float kd = 0.005;

float targetRPM = 1200.0;
float actualRPM = 0.0;
float integralTerm = 0.0;
float prevError = 0.0;
int pwmOutput = 0;

unsigned long lastSampleTime = 0;

void onIrPulse() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT_PULLUP);
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);

  // Set initial motor direction
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);
  analogWrite(ENA_PIN, 0);

  attachInterrupt(digitalPinToInterrupt(IR_PIN), onIrPulse, FALLING);

  Serial.println("time_ms,target_rpm,actual_rpm,pwm");
  lastSampleTime = millis();
}

void loop() {
  // Optional: send a new target RPM from Serial Monitor, e.g. "1500"
  if (Serial.available() > 0) {
    float newTarget = Serial.parseFloat();
    if (newTarget >= 0.0) {
      targetRPM = newTarget;
    }
    while (Serial.available() > 0) {
      Serial.read();
    }
  }

  unsigned long now = millis();
  if (now - lastSampleTime >= SAMPLE_MS) {
    float dt = (now - lastSampleTime) / 1000.0;
    lastSampleTime = now;

    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float revs = (float)pulses / (float)PULSES_PER_REV;
    actualRPM = (revs / dt) * 60.0;

    float error = targetRPM - actualRPM;
    float pTerm = kp * error;

    integralTerm += ki * error * dt;
    integralTerm = constrain(integralTerm, -255.0, 255.0);

    float derivative = (error - prevError) / dt;
    float dTerm = kd * derivative;
    prevError = error;

    float pidOut = pTerm + integralTerm + dTerm;
    pwmOutput = (int)constrain(pidOut, 0.0, 255.0);

    if (targetRPM <= 1.0) {
      pwmOutput = 0;
      integralTerm = 0.0;
    }

    analogWrite(ENA_PIN, pwmOutput);

    Serial.print(now);
    Serial.print(",");
    Serial.print(targetRPM, 1);
    Serial.print(",");
    Serial.print(actualRPM, 1);
    Serial.print(",");
    Serial.println(pwmOutput);
  }
}
