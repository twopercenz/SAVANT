/*
  OS 방식 PE(0,0) - 좌상단 시작 보드
  =====================================
  - A[0][k] = {2, 3} : A 행렬 0번 행 (자신이 보유)
  - B[k][0] = {1, 3} : B 행렬 0번 열 (자신이 보유)
  - N라운드(k=0..N-1)마다:
      A[0][k] → 오른쪽 PE(0,1)로 전송
      B[k][0] → 아래쪽 PE(1,0)로 전송
      자신은 C[0][0] 누산

  핀 연결:
    D2(CLOCK_A), D4(DATA_A) → PE(0,1)의 D2, D4
    D3(CLOCK_B), D5(DATA_B) → PE(1,0)의 D2, D4
    GND → 공통 레일 (필수)

  실험 시 변경할 것:
    1. #define N 값
    2. A_row0, B_col0 배열 원소값
*/

#define N 2

const byte CLOCK_A = 2;
const byte DATA_A  = 4;
const byte CLOCK_B = 3;
const byte DATA_B  = 5;

int A_row0[N] = {2, 3};  // A[0][0..N-1]
int B_col0[N] = {1, 3};  // B[0..N-1][0]

long localSum  = 0;
int  commCount = 0;

void setup() {
  Serial.begin(9600);

  pinMode(CLOCK_A, OUTPUT); pinMode(DATA_A, OUTPUT);
  pinMode(CLOCK_B, OUTPUT); pinMode(DATA_B, OUTPUT);
  digitalWrite(CLOCK_A, LOW);
  digitalWrite(CLOCK_B, LOW);

  delay(1000);  // 다른 보드 준비 대기

  unsigned long startTime = micros();

  for (int k = 0; k < N; k++) {
    // 1. 자신의 곱셈 누산
    localSum += (long)A_row0[k] * B_col0[k];

    // 2. A[0][k] 오른쪽(PE(0,1))으로 전송
    shiftOut(DATA_A, CLOCK_A, MSBFIRST, (byte)A_row0[k]);
    commCount++;

    // 3. B[k][0] 아래쪽(PE(1,0))으로 전송
    shiftOut(DATA_B, CLOCK_B, MSBFIRST, (byte)B_col0[k]);
    commCount++;
  }

  unsigned long endTime = micros();

  Serial.println("===== OS PE(0,0) =====");
  Serial.print("C[0][0] = "); Serial.println(localSum);
  Serial.print("통신 횟수: "); Serial.println(commCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
