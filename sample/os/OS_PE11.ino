/*
  OS 방식 PE(1,1) - 우하단 마지막 보드
  =====================================
  - 모든 값을 수신, 보내는 곳 없음
  - N라운드(k=0..N-1)마다:
      B[k][1] ← 위쪽 PE(0,1)에서 수신 (먼저 도달)
      A[1][k] ← 왼쪽 PE(1,0)에서 수신
      자신은 C[1][1] 누산

  수신 순서 주의:
    PE(0,0)이 A를 먼저 오른쪽으로 보내고 B를 아래로 보내기 때문에
    PE(0,1)이 PE(1,0)보다 먼저 처리를 완료함
    → B(위쪽)를 먼저 받고, A(왼쪽)를 나중에 받아야 함

  핀 연결:
    D2(CLOCK_A_RX), D4(DATA_A_RX) ← PE(1,0)의 D3, D5
    D3(CLOCK_B_RX), D5(DATA_B_RX) ← PE(0,1)의 D3, D5
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define N 값
*/

#define N 2

const byte CLOCK_A_RX = 2;
const byte DATA_A_RX  = 4;
const byte CLOCK_B_RX = 3;
const byte DATA_B_RX  = 5;

long localSum  = 0;
int  commCount = 0;

byte receiveByte(byte clockPin, byte dataPin) {
  byte value = 0;
  for (int i = 0; i < 8; i++) {
    while (digitalRead(clockPin) == LOW);
    value = (value << 1) | digitalRead(dataPin);
    while (digitalRead(clockPin) == HIGH);
  }
  return value;
}

void setup() {
  Serial.begin(9600);

  pinMode(CLOCK_A_RX, INPUT); pinMode(DATA_A_RX, INPUT);
  pinMode(CLOCK_B_RX, INPUT); pinMode(DATA_B_RX, INPUT);

  unsigned long startTime = micros();

  for (int k = 0; k < N; k++) {
    // 1. B[k][1] 위쪽(PE(0,1))에서 먼저 수신
    int b_val = receiveByte(CLOCK_B_RX, DATA_B_RX);
    commCount++;

    // 2. A[1][k] 왼쪽(PE(1,0))에서 수신
    int a_val = receiveByte(CLOCK_A_RX, DATA_A_RX);
    commCount++;

    // 3. 자신의 곱셈 누산
    localSum += (long)a_val * b_val;
  }

  unsigned long endTime = micros();

  Serial.println("===== OS PE(1,1) 최종 =====");
  Serial.print("C[1][1] = "); Serial.println(localSum);
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
