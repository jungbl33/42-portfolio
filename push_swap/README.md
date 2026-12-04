[English](README.en.md) · [상위 목록](../README.md)

# push_swap

배열 임의 접근 없이 두 스택(`a`, `b`)과 11개 명령(`sa sb ss pa pb ra rb rr rra rrb rrr`)만으로 중복 없는 정수를 오름차순 정렬하는 42 경산 Circle 1 협업 과제(`jungblee, sumpark`)입니다. 실행 시간보다 출력되는 명령 횟수를 줄이는 것이 핵심이며, 입력이 얼마나 뒤섞여 있는지(`disorder`)에 따라 전략을 자동으로 고르는 `--adaptive`와 개별 전략 옵션(`--simple`, `--medium`, `--complex`), 통계를 출력하는 `--bench`를 구현했습니다.

## 핵심 고민과 선택 (`submitted/`)

### 입력 상태에 맞춘 전략 선택과 작은 입력 처리

값의 크기가 제각각이어도 정렬 순서는 상대 크기만 알면 되므로 먼저 [`rank.c`](submitted/src/rank.c)에서 입력을 `0..n-1` 순위로 압축했습니다. 거의 정렬된 입력에 무거운 전략을 쓰거나 완전히 뒤섞인 입력에 단순 전략을 쓰면 명령 수가 크게 늘어나므로, [`disorder.c`](submitted/src/disorder.c)에서 펜윅 트리로 역전 쌍 비율(`disorder`)을 `O(n log n)`에 계산한 뒤 [`adaptive.c`](submitted/src/adaptive.c)가 전략을 고르게 했습니다. 원소가 5개 이하인 입력은 휴리스틱 대신 깊이 제한 탐색([`exact.c`](submitted/src/sort/exact.c))으로 실제 최소 명령열을 찾고, 이미 원형으로 정렬된 입력은 `0`이 맨 위에 오도록 짧은 방향으로 회전만 하고 끝냅니다.

| 모드 | 플래그 | `--bench` 표기 | 방식 | `n=100` / `n=500` 연산 수 (무작위 시드 42) |
| --- | --- | --- | --- | ---: |
| Simple | `--simple` | `O(n²)` | 남은 최솟값·최댓값 중 가까운 쪽을 `b` 양 끝으로 옮긴 뒤 복원 | 1,218 / 21,999 |
| Medium | `--medium` | `O(n√n)` | 원형 LIS를 `a`에 남기고 회전 비용이 가장 적은 원소부터 삽입 | 529 / 5,135 |
| Complex | `--complex` | `O(n log n)` | 진법 `2..11` 중 명령이 가장 적은 진법으로 양 끝 왕복 기수 정렬 | 695 / 4,300 |
| Adaptive | `--adaptive` (기본값) | disorder 기준 선택 | `disorder < 20%`면 Simple, `< 50%`면 Medium, 그 이상은 Complex | 695 (50.55%) / 5,135 (49.05%) |

### 두 스택 제약에 맞춘 전략과 자료구조

- Simple ([`simple.c`](submitted/src/sort/simple.c)): 최솟값 하나만 쫓아가면 스택 끝쪽 원소 때문에 회전이 길어집니다. 남은 최솟값과 최댓값 중 `a` 꼭대기에서 더 가까운 쪽을 골라 `b`의 위·아래로 나눠 보내 회전 낭비를 줄였습니다.
- Medium ([`medium.c`](submitted/src/sort/medium/medium.c), [`reinsert.c`](submitted/src/sort/medium/reinsert.c)): `0`부터 시작하는 원형 최장 증가 부분 수열(LIS)을 `a`에 그대로 두고 나머지만 `b`로 보낸 뒤, `b`의 원소마다 `a`·`b`를 동시에 돌리는 경우(`rr`, `rrr`)까지 따져 총 명령 수가 가장 적은 원소부터 다시 끼워 넣습니다.
- Complex ([`complex.c`](submitted/src/sort/complex/complex.c), [`radix.c`](submitted/src/sort/complex/radix.c)): 두 스택에서 2진 기수 정렬(`base=2`)을 쓰면 패스가 너무 많아집니다. 진법 `2..11`을 비교해 한 패스마다 자리값 두 개를 목적지 스택 위·아래로 나누고 `a`와 `b`를 왕복하게 바꿨더니, 2진 기수보다 명령 수가 약 40% 줄었습니다(`n=100`에서 1,116회에서 695회, `n=500`에서 7,216회에서 4,300회). 양 끝 배치와 왕복을 거치면 최종 순서가 뒤바뀌지만, 그 결과는 초기 입력이 아니라 원소 수와 진법에만 결정됩니다. 그래서 `0..n-1`에 미리 한 번 돌려(`eval_base`) 명령이 가장 적은 진법과 순서를 되돌릴 변환표(`codes`)를 함께 얻었습니다.
- 아레나 할당과 로그 먼저 기록 ([`stack.c`](submitted/src/stack/stack.c), [`op.c`](submitted/src/op/op.c)): 노드마다 `malloc`을 부르지 않고 스택 크기만큼 배열을 한 번만 할당해 원형 이중 연결 리스트로 묶었습니다. 회전과 이동을 `O(1)` 포인터 변경으로 끝내고 종료할 때도 한 번에 해제합니다. 또 명령을 적용할 때 로그 배열에 먼저 기록하고 성공했을 때만 스택을 바꿔, 중간에 할당이 실패해도 기록과 스택 상태가 어긋나지 않게 했습니다.

## 돌아보며 확인한 점 (`code-locality/` 비교 및 측정)

동일한 정렬 명령열과 `--bench` 결과를 유지하면서 [`code-locality/reference/`](code-locality/reference/main.c)(3개 C11 파일)와 [`code-locality/norm/`](code-locality/norm/src/main.c)(42 Norm)으로 다시 짜고, 기본 `Makefile` 빌드 기준으로 `write()` 횟수, 힙 할당 횟수, 실행 시간을 비교해 보았습니다.

| 입력 및 전략 | 출력 연산 수 | `write()` (원본 / 비교본) | `malloc`·`calloc` (원본 / 비교본) | 실행 시간 (원본 / 비교본) |
| --- | ---: | --- | --- | --- |
| `n=5` 최악 입력 (`3 2 1 0 4`) | 8 | 8 / 1 | 26,335 / 5 | 5.8 ms / 4.6 ms |
| `n=500` (`--medium`) | 5,135 | 5,135 / 3 | 13 / 17 | 42.9 ms / 4.1 ms |
| `n=500` (`--complex`) | 4,300 | 4,300 / 2 | 103 / 17 | 6.1 ms / 3.4 ms |
| `n=5,000` (`--complex`) | 60,875 | 60,875 / 23 | 141 / 24 | 77.2 ms / 29.1 ms |

- 숨어 있던 비효율 (`O(n^2)` 중복 검사와 탐색 중 힙 할당): 제출본은 순위 압축 때 이미 `O(n log n)` 정렬을 해 놓고도 입력 중복 검사는 따로 `O(n^2)` 루프를 돌았습니다([`input.c`](submitted/src/input.c)). 또 `n <= 5` 탐색([`exact.c`](submitted/src/sort/exact.c))이 단계마다 임시 로그를 `malloc`해 원소 5개짜리 입력에서만 힙 할당이 26,335번 일어났고, 기수 정렬의 진법 비교도 횟수만 세면 되는데 전체 로그를 쌓았습니다. 비교본에서는 정렬 직후 인접 원소만 비교해 중복을 거르고, 작은 입력 탐색은 스택 배열만 쓰며, 시험 실행은 로그와 별도 변환 배열 없이 계산해 `n=5` 할당을 5번으로 줄였습니다.
- 출력 버퍼링과 최소 내장 `libft`: 제출본 [`log.c`](submitted/src/op/log.c)는 명령을 한 줄씩 `write()`로 찍어 `n=5,000`에서 시스템 콜이 60,875번 발생했습니다. 스택 버퍼에 모아 출력하자 `write()`가 23번으로 줄고 실행 시간도 `77.2 ms`에서 `29.1 ms`로 줄었습니다. 또 내장 `libft`도 58개 파일 전체를 들고 다니지 않고 실제 쓰는 함수와 C11 `ft_dprintf`만 9개 파일로 줄였습니다([`code-locality/libft/`](code-locality/libft/Makefile)).
- 원형 배열과 이진 탐색·하한 가지치기 (`n=500 --medium`): 연결 리스트 대신 평탄한 원형 배열([`plan.c`](code-locality/reference/plan.c))로 바꾸면서 처음에는 안쪽 루프의 `%` 나머지 연산 때문에 오히려 제출본보다 느려졌습니다. `stack_at`에서 나머지 연산을 없애고, `a` 스택이 `0` 기준으로 이미 원형 정렬되어 있다는 성질로 삽입 위치를 이진 탐색(`O(log |a|)`)하면서 현재 최솟값보다 회전 거리가 큰 `b` 후보는 건너뛰도록 고치자, 출력 명령열은 그대로 유지하면서 실행 시간을 `4.1 ms`로 제출본(`42.9 ms`)보다 10배 이상 줄였습니다.

## 구성 및 실행

- [`submitted/`](submitted/Makefile): 42 제출 원본(`src/`, `include/`, 내장 `libft/`)
- [`code-locality/reference/`](code-locality/reference/Makefile), [`code-locality/norm/`](code-locality/norm/Makefile), [`code-locality/libft/`](code-locality/libft/Makefile): `-std=c11 -pedantic-errors` 비교본 및 내장 `libft`

```sh
make -C submitted
./submitted/push_swap --adaptive --bench 40 -10 7 0

make -C code-locality/reference
./code-locality/reference/push_swap --medium --bench 6 2 5 1 7 0 4 3

make -C code-locality/norm
./code-locality/norm/push_swap --medium --bench 6 2 5 1 7 0 4 3
```

옵션은 첫 번째 정수 앞에 와야 하며, 전략 플래그와 `--bench`는 각각 최대 한 번 지정할 수 있습니다.
