[English](README.en.md) · [상위 목록](../README.md)

# Libft

C 표준 문자열·메모리 함수와 보조 유틸리티, 단일 연결 리스트까지 총 43개 함수를 직접 구현해 정적 라이브러리 `libft.a`로 묶는 42 경산 Circle 0 과제입니다. 이후 과제의 바탕이 되는 라이브러리라, 각 함수가 책임져야 할 범위와 예외 조건을 분명히 잡는 데 집중했습니다.

## 핵심 고민과 선택

### 방어 코드 남발 대신 호출자 계약 지키기

모든 함수 앞에 `if (!s)`를 넣어 잘못된 호출을 덮기보다, `NULL` 입력이나 `memcpy` 영역 겹침처럼 호출자가 지켜야 할 조건과 함수가 처리해야 할 경계(`size == 0`, 곱셈 오버플로, `INT_MIN`, `'\0'` 탐색, 중간 할당 실패)를 분명히 나누었습니다.

`man` 페이지는 함수가 지켜야 할 외부 약속만 적어 놓기 때문에, 실제 표준 라이브러리가 그 안에서 어떤 선택을 하는지 보려고 `glibc`, `musl`, `libbsd` 코드를 함께 읽어 보았습니다. 플랫폼별 어셈블리와 하위 호환 코드가 복잡한 `glibc`와 달리 순수 C로 단순하게 짠 `musl`의 방향이 이번 과제 목적에 맞아 그 방식을 기준 삼았습니다.

### 구현에서 신경 쓴 경계 조건과 선택

- `char`와 `unsigned char` 구분: C에서 `char`는 환경에 따라 음수가 될 수 있어, `ft_memcmp`·`ft_strncmp`·`ft_memchr`·`ft_strchr`·`ft_strrchr`처럼 바이트 값을 비교하거나 찾는 함수는 `unsigned char`(0~255)로 처리했습니다(`ft_isalpha`·`ft_isdigit`·`ft_isprint`도 `unsigned` 뺄셈으로 범위 비교를 한 번으로 줄였습니다). 반면 동작이 같으면 더 짧은 타입을 쓰는 `musl` 스타일을 따라 단순 복사·채우기(`ft_memset`, `ft_memcpy`, `ft_memmove`)에는 `char`를 썼고, 평가(defense)에서도 `unsigned`가 필요한 곳과 그렇지 않은 곳을 나눠 설명하기 좋겠다고 판단했습니다.
- 정수 경계 처리: 2의 보수에서는 `INT_MIN`을 양수로 바꾸면 오버플로가 나므로 `ft_atoi`는 숫자를 음수로 누적했고, `ft_calloc`과 `ft_substr`도 곱셈·덧셈 전에 나눗셈과 뺄셈으로 범위를 먼저 확인했습니다.
- 1패스 vs 2패스 선택: `ft_strlcpy`·`ft_strlcat`은 전체 길이를 미리 세지 않고 복사한 뒤 남은 부분만 세는 1패스로 짰습니다. 반면 `ft_strrchr`은 경로 `'/'`나 확장자 `'.'`처럼 찾는 문자가 뒤쪽에 있는 경우가 많아 길이를 구한 뒤 뒤에서 앞으로 찾는 2패스 방식을 택했습니다.
- 실패 시 정리와 `write()` 처리: `ft_split`은 단어 수를 먼저 세어 배열을 한 번만 할당하고 중간 실패 시 앞선 문자열을 전부 해제합니다. `ft_lstmap`은 `tail` 포인터로 `O(n)`에 연결하면서 노드 생성이 실패하면 방금 만든 `content`까지 `del`로 정리합니다. [`ft_putstr_fd`](submitted/ft_putstr_fd.c)는 `write()`가 요청보다 적게 쓰고 돌아오는 상황에 대비해 루프로 끝까지 쓰지만, 반환형이 `void`라 쓰기 실패를 호출자에게 알릴 수 없는 한계가 남았습니다.

## 돌아보며 확인한 점 (`code-locality/` 비교)

43개 파일을 6개 모듈([`code-locality/reference/`](code-locality/reference/include/libft.h))과 12개 42 Norm 모듈([`code-locality/norm/`](code-locality/norm/Makefile))로 합쳐 엄격한 C11 옵션(`-std=c11 -pedantic-errors`)으로 다시 정리하며 다음을 확인했습니다.

- 컴파일러 의존 코드와 경계 버그 제거: 제출본 [`ft_memmove`](submitted/ft_memmove.c)에 남아 있던 `void *` 포인터 연산과 `dest < src` 비교는 엄격한 C11 컴파일에서 걸렸고, [`ft_substr`](submitted/ft_substr.c)는 `start >= strlen(s)`일 때도 `s + start` 주소를 계산했습니다. 비교본에서는 `unsigned char *`와 `uintptr_t` 비교로 고치고, `char *`로 두었던 복사·채우기 함수(`ft_memset`, `ft_memcpy`, `ft_memmove`)도 `unsigned char *`로 통일했으며, `sub_len > 0`일 때만 `s + start`에 접근하게 바꿨습니다.
- 구조 단순화: `ft_strlcpy`·`ft_strlcat`의 1패스는 그대로 유지하면서, 순방향 1패스 `ft_strrchr`, 부호 없는 변환으로 `INT_MIN` 분기를 없앤 `ft_itoa`·`ft_putnbr_fd`, 이중 포인터로 첫 노드 분기를 없앤 [`ft_lstmap`](code-locality/reference/src/list.c)으로 구조를 더 단순하게 정리했습니다.

## 구성 및 빌드

- [`submitted/`](submitted/Makefile): 42 제출 원본 43개 함수(전체 선언은 [`libft.h`](submitted/libft.h))
- [`code-locality/reference/`](code-locality/reference/Makefile), [`code-locality/norm/`](code-locality/norm/Makefile): 6개 모듈 C11 기준본과 12개 모듈 42 Norm 버전

```sh
make -C submitted
cc -Wall -Wextra -Werror main.c -L submitted -lft -I submitted -o test_submitted

make -C code-locality/reference
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/reference -lft -I code-locality/reference/include -o test_ref

make -C code-locality/norm
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/norm -lft -I code-locality/norm/include -o test_norm
```
