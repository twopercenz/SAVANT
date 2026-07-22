/*
  OS 방식 PE(1,0) - 좌하단 보드
  =====================================
  - A[1][k] = {4, 5} : A 행렬 1번 행 (자신이 보유)
  - B[k][0]은 PE(0,0)으로부터 수신
  - N라운드(k=0..N-1)마다:
      B[k][0] ← 위쪽 PE(0,0)에서 수신
      A[1][k] → 오른쪽 PE(1,1)로 전송
      자신은 C[1][0] 누산

  핀 연결:
    D2(CLOCK_B_RX), D4(DATA_B_RX) ← PE(0,0)의 D3, D5
    D3(CLOCK_A_TX), D5(DATA_A_TX) → PE(1,1)의 D2, D4
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define N 값
    2. A_row1 배열 원소값
*/

#define N 2

const byte CLOCK_B_RX = 2;
const byte DATA_B_RX  = 4;
const byte CLOCK_A_TX = 3;
const byte DATA_A_TX  = 5;

int A_row1[N] = {4, 5};  // A[1][0..N-1]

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

  pinMode(CLOCK_B_RX, INPUT); pinMode(DATA_B_RX, INPUT);
  pinMode(CLOCK_A_TX, OUTPUT); pinMode(DATA_A_TX, OUTPUT);
  digitalWrite(CLOCK_A_TX, LOW);

  unsigned long startTime = micros();

  for (int k = 0; k < N; k++) {
    // 1. B[k][0] 위쪽(PE(0,0))에서 수신
    int b_val = receiveByte(CLOCK_B_RX, DATA_B_RX);
    commCount++;

    // 2. 자신의 곱셈 누산
    localSum += (long)A_row1[k] * b_val;

    // 3. A[1][k] 오른쪽(PE(1,1))으로 전송
    shiftOut(DATA_A_TX, CLOCK_A_TX, MSBFIRST, (byte)A_row1[k]);
    commCount++;
  }

  unsigned long endTime = micros();

  Serial.println("===== OS PE(1,0) =====");
  Serial.print("C[1][0] = "); Serial.println(localSum);
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
