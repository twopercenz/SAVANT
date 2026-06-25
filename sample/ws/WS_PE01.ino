/*
  WS 방식 PE(0,1) - 우상단 보드
  =====================================
  - W = A[0][1] = 3 (고정, 전송 안 함)
  - B_row1[p] = {3, 4} : B 행렬 1번 행 (자신이 보유)
  - PS는 PE(0,0)에서 수신
  - P스텝(p=0..P-1)마다:
      PS ← 왼쪽 PE(0,0)에서 수신
      C[0][p] = PS + W * B[1][p] 계산 → 0번 행의 최종 출력
      B[1][p] → 아래쪽 PE(1,1)로 전송

  핀 연결:
    D2(CLOCK_A_RX), D4(DATA_A_RX) ← PE(0,0)의 D2, D4  [PS 수신]
    D3(CLOCK_B_TX), D5(DATA_B_TX) → PE(1,1)의 D3, D5  [B값 전송]
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define P 값
    2. const int W 값 (A[0][1])
    3. B_row1 배열 원소값
*/

#define P 2

const byte CLOCK_A_RX = 2;
const byte DATA_A_RX  = 4;
const byte CLOCK_B_TX = 3;
const byte DATA_B_TX  = 5;

const int W = 3;          // A[0][1] 고정 가중치 (전송 안 함)
int B_row1[P] = {3, 4};  // B[1][0..P-1]
int C_row0[P];            // C[0][0..P-1] 최종 출력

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
  pinMode(CLOCK_B_TX, OUTPUT); pinMode(DATA_B_TX, OUTPUT);
  digitalWrite(CLOCK_B_TX, LOW);

  unsigned long startTime = micros();

  for (int p = 0; p < P; p++) {
    // 1. PS 왼쪽(PE(0,0))에서 수신
    int ps = receiveByte(CLOCK_A_RX, DATA_A_RX);
    commCount++;

    // 2. C[0][p] 최종 계산 (전송 없음, 이 보드가 최종 출력)
    C_row0[p] = ps + W * B_row1[p];

    // 3. B[1][p] 아래쪽(PE(1,1))으로 전송
    shiftOut(DATA_B_TX, CLOCK_B_TX, MSBFIRST, (byte)B_row1[p]);
    commCount++;
  }

  unsigned long endTime = micros();

  Serial.println("===== WS PE(0,1) =====");
  for (int p = 0; p < P; p++) {
    Serial.print("C[0]["); Serial.print(p);
    Serial.print("] = "); Serial.println(C_row0[p]);
  }
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
