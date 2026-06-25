/*
  WS 방식 PE(1,0) - 좌하단 보드
  =====================================
  - W = A[1][0] = 4 (고정, 전송 안 함)
  - B[0][p]는 PE(0,0)에서 수신
  - P스텝(p=0..P-1)마다:
      B[0][p] ← 위쪽 PE(0,0)에서 수신
      PS = W * B[0][p] → 오른쪽 PE(1,1)로 전송

  핀 연결:
    D2(CLOCK_B_RX), D4(DATA_B_RX) ← PE(0,0)의 D3, D5  [B값 수신]
    D3(CLOCK_A_TX), D5(DATA_A_TX) → PE(1,1)의 D2, D4  [PS 전송]
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define P 값
    2. const int W 값 (A[1][0])
*/

#define P 2

const byte CLOCK_B_RX = 2;
const byte DATA_B_RX  = 4;
const byte CLOCK_A_TX = 3;
const byte DATA_A_TX  = 5;

const int W = 4;  // A[1][0] 고정 가중치 (전송 안 함)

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

  pinMode(CLOCK_B_RX, INPUT); pinMode(DATA_B_RX, INPUT);
  pinMode(CLOCK_A_TX, OUTPUT); pinMode(DATA_A_TX, OUTPUT);
  digitalWrite(CLOCK_A_TX, LOW);

  unsigned long startTime = micros();

  for (int p = 0; p < P; p++) {
    // 1. B[0][p] 위쪽(PE(0,0))에서 수신
    int b_val = receiveByte(CLOCK_B_RX, DATA_B_RX);
    commCount++;

    // 2. PS 계산 후 오른쪽(PE(1,1))으로 전송
    int ps = W * b_val;
    shiftOut(DATA_A_TX, CLOCK_A_TX, MSBFIRST, (byte)ps);
    commCount++;
  }

  unsigned long endTime = micros();

  Serial.println("===== WS PE(1,0) =====");
  Serial.print("고정 가중치 W[1][0] = "); Serial.println(W);
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
