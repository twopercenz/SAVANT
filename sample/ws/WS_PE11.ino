/*
  WS 방식 PE(1,1) - 우하단 마지막 보드
  =====================================
  - W = A[1][1] = 5 (고정, 전송 안 함)
  - PS는 PE(1,0)에서 수신 (먼저 도달)
  - B[1][p]는 PE(0,1)에서 수신
  - P스텝(p=0..P-1)마다:
      PS   ← 왼쪽 PE(1,0)에서 먼저 수신
      B[1][p] ← 위쪽 PE(0,1)에서 수신
      C[1][p] = PS + W * B[1][p] → 1번 행의 최종 출력

  수신 순서 주의:
    PE(0,0)이 B를 아래로 먼저 보내기 때문에
    PE(1,0)이 PE(0,1)보다 먼저 처리를 완료함
    → PS(왼쪽)를 먼저 받고, B(위쪽)를 나중에 받아야 함

  핀 연결:
    D2(CLOCK_A_RX), D4(DATA_A_RX) ← PE(1,0)의 D3, D5  [PS 수신]
    D3(CLOCK_B_RX), D5(DATA_B_RX) ← PE(0,1)의 D3, D5  [B값 수신]
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define P 값
    2. const int W 값 (A[1][1])
*/

#define P 2

const byte CLOCK_A_RX = 2;
const byte DATA_A_RX  = 4;
const byte CLOCK_B_RX = 3;
const byte DATA_B_RX  = 5;

const int W = 5;  // A[1][1] 고정 가중치 (전송 안 함)
int C_row1[P];    // C[1][0..P-1] 최종 출력

int commCount = 0;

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

  for (int p = 0; p < P; p++) {
    // 1. PS 왼쪽(PE(1,0))에서 먼저 수신 (PE(1,0)이 더 빨리 도달)
    int ps = receiveByte(CLOCK_A_RX, DATA_A_RX);
    commCount++;

    // 2. B[1][p] 위쪽(PE(0,1))에서 수신
    int b_val = receiveByte(CLOCK_B_RX, DATA_B_RX);
    commCount++;

    // 3. C[1][p] 최종 계산
    C_row1[p] = ps + W * b_val;
  }

  unsigned long endTime = micros();

  Serial.println("===== WS PE(1,1) 최종 =====");
  for (int p = 0; p < P; p++) {
    Serial.print("C[1]["); Serial.print(p);
    Serial.print("] = "); Serial.println(C_row1[p]);
  }
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
