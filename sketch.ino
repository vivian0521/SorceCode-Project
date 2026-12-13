// 주제명: 지구에서 본 달의 공전 활동
// 주제설명: 가변저항으로 달의 위치를 움직이면 하늘 밝기와 시간대가 변하고, 그 값이 LED와 RGB LED에 표시됨
// 학번: 2024111477
// 이름: 김태영

#define LED 6
#define BUTTON 2
#define VARIABLE_R1 A1
#define VARIABLE_R2 A2
const int RGB[] = { 11, 5, 3 };  // Red 11, Green 5, Blue 3

void setup() {
  pinMode(LED, OUTPUT);
  for (int i = 0; i < 3; i++) {
    pinMode(RGB[i], OUTPUT);
  }
  pinMode(BUTTON, INPUT);
  pinMode(VARIABLE_R1, INPUT);
  pinMode(VARIABLE_R2, INPUT);
  Serial.begin(9600);
  while (Serial.available() == 0) {  // 수신 버퍼에 수신값이 없는 동안 반복 실행
    Serial.println('A');             // 시작신호 전송
    delay(300);                      // 0.3초 대기
  }
}

void loop() {}

// 수신값이 있으면 자동 호출: 수신 2개(하늘 밝기, 시간대) 적용 후 센서값 3개 송신
void serialEvent() {
  int light = Serial.parseInt();  // 하늘 밝기 (0 ~ 255)
  int phase = Serial.parseInt();  // 시간대 (0 = 낮, 1 = 노을, 2 = 밤)
  analogWrite(LED, light);
  setPhaseColor(phase);

  int value1 = analogRead(VARIABLE_R1);
  int value2 = analogRead(VARIABLE_R2);
  int value3 = digitalRead(BUTTON);
  Serial.print(value1);
  Serial.print(",");
  Serial.print(value2);
  Serial.print(",");
  Serial.println(value3);  // 최종 송신 문자열: "value1,value2,value3\r\n"
}

// 시간대에 맞는 RGB 색 출력 (밝기 100 이하로 고정)
void setPhaseColor(int phase) {
  switch (phase) {
    case 0:  // 낮: 노랑
      setRGB(100, 80, 0);
      break;
    case 1:  // 노을: 주황
      setRGB(100, 30, 0);
      break;
    case 2:  // 밤: 파랑
      setRGB(0, 0, 100);
      break;
  }
}

void setRGB(int r, int g, int b) {
  analogWrite(RGB[0], r);
  analogWrite(RGB[1], g);
  analogWrite(RGB[2], b);
}
