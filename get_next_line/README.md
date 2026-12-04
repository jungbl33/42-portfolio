[English](README.en.md) · [상위 목록](../README.md)

# get_next_line

`read()`가 `BUFFER_SIZE`만큼 끊어 오는 바이트에서 호출할 때마다 개행(`\n`) 기준 한 줄씩 잘라 돌려주는 42 경산 Circle 1 과제입니다. 읽고 남은 데이터를 다음 호출까지 버퍼에 유지해야 하므로, 버퍼 수명과 메모리 복사·할당 비용을 직접 확인하는 데 집중했습니다.

## 자료구조 선택과 `strace`로 확인한 오해

읽은 데이터를 쌓는 방법으로 `ft_strjoin` 반복, 연결 리스트, 용량을 2배씩 키우는 동적 배열(`t_vector`) 세 가지를 비교했습니다. `ft_strjoin`은 줄이 길어질수록 매번 앞부분을 전부 복사해 제외했습니다.

연결 리스트와 동적 배열 사이에서는 `malloc`이 시스템 콜 비용을 크게 잡을 거라 생각하고, 할당 횟수를 줄일 수 있는 `t_vector`를 선택했습니다. 그런데 구현을 마치고 `strace`로 확인해 보니 Linux `glibc`의 `malloc`(`ptmalloc2`)이 사용자 공간에서 메모리를 재사용해 힙 확장(`brk`)은 몇 번만 일어났고, 시스템 콜 시간의 대부분은 `read()`였습니다. 처음 가졌던 가정이 틀렸고, 실제 성능 차이는 사용자 공간의 복사량과 버퍼 재사용 방식에서 갈린다는 점을 알게 되었습니다.

## 핵심 구현 선택 (`submitted/`)

- 불필요한 재탐색과 블로킹 줄이기 ([`get_next_line.h`](submitted/get_next_line.h), [`get_next_line.c`](submitted/get_next_line.c)): `static t_vector`에 이미 검사한 위치(`scanned`)를 남겨 새 데이터가 들어와도 앞부분을 다시 훑지 않게 했습니다. `read()`를 부르기 전에 버퍼에 `\n`이 이미 있는지 먼저 확인해 파이프나 표준 입력에서 불필요하게 대기하는 상황도 피했습니다.
- 긴 줄 이후 메모리 회수 (`vec_keep_tail`): 아주 긴 줄을 한 번 읽고 난 뒤 큰 버퍼를 계속 붙잡지 않으려고, 줄 끝까지 다 썼으면 버퍼를 비우고 데이터가 남았을 때도 새 `BUFFER_SIZE` 버퍼에 남은 부분만 옮겼습니다.
- 정리 경로와 제약: 버퍼 해제와 상태 갱신을 `vec_set` 하나로 묶고, `vec_keep_tail`이 실패하면 이미 만들어 둔 반환 문자열까지 함께 해제합니다. 반환한 줄은 호출자가 `free`하며, EOF·읽기 오류·할당 실패 모두 내부 버퍼를 비우고 `NULL`을 반환하므로 반환값만으로는 정상 끝과 오류를 구분할 수 없습니다.

## 돌아보며 확인한 점 (`code-locality/` 비교 및 측정)

제출본(`t_vector` + `vec_keep_tail`)과 비교본([`code-locality/reference/`](code-locality/reference/get_next_line.c): 고정 크기 `static` 버퍼에서 커서만 이동하고 `fd < 0` 호출 시 기존 버퍼를 건드리지 않으며, 다중 fd [`bonus/`](code-locality/reference/bonus/get_next_line_bonus.c) 추가)을 실제 시스템 콜 수, 복사한 바이트 수, 실행 시간으로 비교해 보았습니다(Linux `glibc`, `-O2` 중앙값).

| 입력 (크기) | `BUFFER_SIZE` | `read()` (동일) | `brk` (원본 / 비교본) | 복사량 (원본 / 비교본) | 실행 시간 `-O2` (원본 / 비교본) |
| --- | ---: | ---: | --- | --- | --- |
| 8B 줄 10,000개 (80 KB) | 42 | 1,906 | 3 / 3 | 286 KB / 86 KB | 2.39 ms / 1.56 ms |
| 8B 줄 10,000개 (80 KB) | 8,192 | 11 | 3 / 3 | 40.2 MB / 80 KB | 1.46 ms / 0.41 ms |
| 8B 줄 10,000개 (80 KB) | 65,536 | 3 | 3 / 3 | 281.6 MB / 80 KB | 7.45 ms / 0.40 ms |
| 16 KiB 줄 16개 (256 KiB) | 42 | 6,243 | 3 / 3 | 603 KB / 606 KB | 4.51 ms / 4.63 ms |
| 64 KiB 줄 64개 (4 MiB) | 8,192 | 513 | 131 / 4 | 7.86 MB / 7.86 MB | 5.87 ms / 4.08 ms |

- `BUFFER_SIZE`를 키웠더니 오히려 느려진 이유: 80 KB 짧은 줄 파일에서 버퍼를 `65,536`으로 키우면 `read()`는 3번으로 줄어드는데도, 제출본은 `vec_keep_tail`이 매 줄마다 남은 버퍼를 새로 복사하면서 총 `281.6 MB`(파일 크기의 3,500배 이상)를 복사했습니다. 그 결과 `-O2`에서 비교본보다 18배 이상 느려졌고(`7.45 ms` vs `0.40 ms`), 최적화가 없는 `-O0` 빌드에서는 `486 ms` vs `0.40 ms`까지 벌어졌습니다.
- 작은 버퍼와 큰 버퍼의 병목 차이: `BUFFER_SIZE=42`로 16 KiB 줄을 읽을 때는 `read()`가 6,243번 발생해 양쪽 실행 시간이 거의 같습니다(`4.51 ms` vs `4.63 ms`). 버퍼가 작으면 시스템 콜이, 버퍼가 크면 사용자 공간의 버퍼 재사용 방식이 속도를 좌우했습니다.
- 긴 줄 반복 시 `brk` 진동: 64 KiB 줄 64개는 `read()` 횟수와 복사량이 양쪽 다 똑같은데도 제출본만 `brk`가 131번 일어났습니다(비교본 4번). 제출본은 입력 버퍼(`vec.buf`)와 반환 버퍼(`ret`)가 힙에 동시에 올라갔다 해제되면서 힙 크기가 매 줄마다 늘었다 줄었다 했기 때문입니다. 비교본은 입력 버퍼를 정적 메모리에 두고 완성된 줄을 그대로 돌려줘 이런 출렁임이 없었습니다.

## 구성 및 컴파일

- [`submitted/`](submitted/get_next_line.c): 42 제출 원본 3개 파일(`get_next_line.c`, `get_next_line.h`, `get_next_line_utils.c`)
- [`code-locality/reference/`](code-locality/reference/get_next_line.c), [`code-locality/norm/`](code-locality/norm/get_next_line.c): 고정 `static` 버퍼 비교본 및 다중 fd [`bonus/`](code-locality/norm/bonus/get_next_line_bonus.c)

```sh
cc -Wall -Wextra -Werror -DBUFFER_SIZE=42 -I submitted \
    submitted/get_next_line.c submitted/get_next_line_utils.c main.c -o gnl_submitted

cc -std=c11 -Wall -Wextra -Werror -pedantic-errors -DBUFFER_SIZE=42 \
    -I code-locality/reference code-locality/reference/get_next_line.c main.c -o gnl_ref

cc -std=c11 -Wall -Wextra -Werror -pedantic-errors -DBUFFER_SIZE=42 \
    -I code-locality/norm code-locality/norm/get_next_line.c main.c -o gnl_norm
```
