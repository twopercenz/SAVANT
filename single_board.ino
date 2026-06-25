/*
  단일 보드 대조군 - 폰 노이만 방식 모사
  ======================================
  행렬 A, B를 2차원 배열로 저장하고
  for문으로 한 칸씩 순서대로 접근하며 C = A x B 계산
  배열 접근 횟수와 처리 시간을 측정

  실험 시 변경할 것:
    1. M, N, P 값
    2. A, B 배열 원소값
*/

#define M 2   // A의 행, C의 행
#define N 2   // A의 열 = B의 행 (내부 차원)
#define P 2   // B의 열, C의 열

int A[M][N] = {
  {2, 3},
  {4, 5}
};

int B[N][P] = {
  {1, 2},
  {3, 4}
};

int C[M][P];
int accessCount = 0;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < M; i++)
    for (int j = 0; j < P; j++)
      C[i][j] = 0;

  unsigned long startTime = micros();

  // C = A x B
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < P; j++) {
      for (int k = 0; k < N; k++) {
        accessCount++;  // A[i][k] 접근
        accessCount++;  // B[k][j] 접근
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }

  unsigned long endTime = micros();

  Serial.println("===== 단일 보드 대조군 =====");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < P; j++) {
      Serial.print("C["); Serial.print(i);
      Serial.print("]["); Serial.print(j);
      Serial.print("] = "); Serial.println(C[i][j]);
    }
  }
  Serial.print("배열 접근 횟수: "); Serial.println(accessCount);
  Serial.print("처리 시간(us): "); Serial.println(endTime - startTime);
}

void loop() {}
