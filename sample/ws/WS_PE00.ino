/*
  WS 방식 PE(0,0) - 좌상단 시작 보드
  =====================================
  OS와 가장 큰 차이: 가중치 W = A[0][0]은 절대 전송하지 않음
  대신 입력값 B[0][p]와 부분합(PS)만 전송

  - W = A[0][0] = 2 (고정, 전송 안 함)
  - B_row0[p] = {1, 2} : B 행렬 0번 행 (자신이 보유)
  - P스텝(p=0..P-1)마다:
      B[0][p] → 아래쪽 PE(1,0)로 전송
      PS = W * B[0][p] → 오른쪽 PE(0,1)로 전송

  핀 연결:
    D2(CLOCK_A), D4(DATA_A) → PE(0,1)의 D2, D4  [PS 전송]
    D3(CLOCK_B), D5(DATA_B) → PE(1,0)의 D2, D4  [B값 전송]
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define P 값
    2. const int W 값 (A[0][0])
    3. B_row0 배열 원소값
*/

#define P 2

const byte CLOCK_A = 2;
const byte DATA_A  = 4;
const byte CLOCK_B = 3;
const byte DATA_B  = 5;

const int W = 2;          // A[0][0] 고정 가중치 (전송 안 함)
int B_row0[P] = {1, 2};  // B[0][0..P-1]

int commCount = 0;

void setup() {
  Serial.begin(9600);

  pinMode(CLOCK_A, OUTPUT); pinMode(DATA_A, OUTPUT);
  pinMode(CLOCK_B, OUTPUT); pinMode(DATA_B, OUTPUT);
  digitalWrite(CLOCK_A, LOW);
  digitalWrite(CLOCK_B, LOW);

  delay(1000);  // 다른 보드 준비 대기

  unsigned long startTime = micros();

  for (int p = 0; p < P; p++) {
    // 1. B[0][p] 아래쪽(PE(1,0))으로 전송 (먼저 보내야 PE(1,1) 동기 맞음)
    shiftOut(DATA_B, CLOCK_B, MSBFIRST, (byte)B_row0[p]);
    commCount++;

    // 2. 부분합 PS 계산 후 오른쪽(PE(0,1))으로 전송
    int ps = W * B_row0[p];
    shiftOut(DATA_A, CLOCK_A, MSBFIRST, (byte)ps);
    commCount++;
  }

  unsigned long endTime = micros();

  Serial.println("===== WS PE(0,0) =====");
  Serial.print("고정 가중치 W[0][0] = "); Serial.println(W);
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
