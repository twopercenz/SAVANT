/*
  OS 방식 PE(0,1) - 우상단 보드
  =====================================
  - B[k][1] = {2, 4} : B 행렬 1번 열 (자신이 보유)
  - A[0][k]는 PE(0,0)으로부터 수신
  - N라운드(k=0..N-1)마다:
      A[0][k] ← 왼쪽 PE(0,0)에서 수신
      B[k][1] → 아래쪽 PE(1,1)로 전송
      자신은 C[0][1] 누산

  핀 연결:
    D2(CLOCK_A_RX), D4(DATA_A_RX) ← PE(0,0)의 D2, D4
    D3(CLOCK_B_TX), D5(DATA_B_TX) → PE(1,1)의 D3, D5
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define N 값
    2. B_col1 배열 원소값
*/

#define N 2

const byte CLOCK_A_RX = 2;
const byte DATA_A_RX  = 4;
const byte CLOCK_B_TX = 3;
const byte DATA_B_TX  = 5;

int B_col1[N] = {2, 4};  // B[0..N-1][1]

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
  pinMode(CLOCK_B_TX, OUTPUT); pinMode(DATA_B_TX, OUTPUT);
  digitalWrite(CLOCK_B_TX, LOW);

  unsigned long startTime = micros();

  for (int k = 0; k < N; k++) {
    // 1. A[0][k] 왼쪽(PE(0,0))에서 수신
    int a_val = receiveByte(CLOCK_A_RX, DATA_A_RX);
    commCount++;

    // 2. 자신의 곱셈 누산
    localSum += (long)a_val * B_col1[k];

    // 3. B[k][1] 아래쪽(PE(1,1))으로 전송
    shiftOut(DATA_B_TX, CLOCK_B_TX, MSBFIRST, (byte)B_col1[k]);
    commCount++;
  }

  unsigned long endTime = micros();

  Serial.println("===== OS PE(0,1) =====");
  Serial.print("C[0][1] = "); Serial.println(localSum);
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
