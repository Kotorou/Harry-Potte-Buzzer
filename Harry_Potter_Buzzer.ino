#define BUZZER_PIN 21
#define Button_Pin   32
hw_timer_t My_timer = NULL;

// โน้ต Octave 6 (อ้างอิงตารางของคุณ)
#define NOTE_B5  988
#define NOTE_E6  1319
#define NOTE_G6  1568
#define NOTE_FS6 1480
#define NOTE_A6  1760
#define NOTE_B6  1976
#define NOTE_D7  1175  // ขยับไป 7 นิดหน่อยเพื่อความแหลม
#define REST     0

float tempoValues[] = {2.0, 1.5, 1.0, 0.6, 0.3};

int melody[] = {
  NOTE_B5, 
  NOTE_E6, NOTE_G6, NOTE_FS6, 
  NOTE_E6, NOTE_B6, NOTE_A6, 
  NOTE_FS6, 
  NOTE_E6, NOTE_G6, NOTE_FS6, 
  NOTE_D7, NOTE_FS6, NOTE_B5
};

int noteDurations[] = {
  200, 
  300, 150, 200, 
  400, 200, 500, 
  500, 
  300, 150, 200, 
  400, 200, 500
};

void IRAM_ATTR onTimer() {
  digitalWrite(BUZZER_PIN, !digitalRead(BUZZER_PIN));
}
int speedStep = 2;
void IRAM_ATTR Button() {
   long last_interrupt_time = 0;
   long interrupt_time = millis();

  // Debounce ป้องกันปุ่มเด้ง (250ms)
  if (interrupt_time - last_interrupt_time > 250) {
    speedStep++; 
    if (speedStep > 4) {
      speedStep = 0; /
    }
  }
  last_interrupt_time = interrupt_time;
}

void playNote(int frequency) {
  if (frequency == REST) {
    timerStop(My_timer);
  } else {
    uint64_t alarmValue = 1000000 / (frequency 2);
    timerAlarm(My_timer, alarmValue, true, 0);
    timerStart(My_timer);
  }
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(Button_Pin,INPUT);
  attachInterrupt(Button_Pin,Button,RISING);
  My_timer = timerBegin(1000000); 
  timerAttachInterrupt(My_timer, &onTimer);
}

void loop() {
  for (int i = 0; i < sizeof(melody)/sizeof(int); i++) {
    playNote(melody[i]);
    delay(noteDurations[i] * tempoValues[speedStep]); 

    timerStop(My_timer);
    delay(30); 
  }
  playNote(REST);
  delay(3000);
}