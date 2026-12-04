[English](README.en.md) · [상위 목록](../README.md)

# ft_printf

표준 `FILE *` 없이 POSIX `write()` 위에서 C `printf`의 주요 서식(`%c %s %p %d %i %u %x %X %%`)을 구현해 정적 라이브러리 `libftprintf.a`로 만드는 42 경산 Circle 1 과제입니다. 가변 인자 처리, 전역 상태 없는 출력 버퍼링, 쓰기 오류 처리를 다루는 데 집중했습니다.

## 핵심 고민과 선택 (`submitted/`)

### `ft_vdprintf` 중심 설계와 `va_list` 복사

`stdout`에만 출력하는 `ft_printf`만 만들면 `stderr`나 다른 파일 디스크립터에 쓸 수 없습니다. `musl`의 `vfprintf` 구조처럼 [`ft_vdprintf`](submitted/include/ft_printf.h)를 코어로 두고 `ft_printf`와 `ft_dprintf`가 이를 감싸는 3단 인터페이스로 나누었습니다. `va_list`를 그대로 넘겨 소비하면 호출자 쪽 상태가 바뀔 수 있어 `va_copy`/`va_end`로 복사해 사용했고, `%c`는 가변 인자 승격 규칙에 맞춰 `int`로 읽었습니다.

```c
int ft_printf(const char *__restrict format, ...);
int ft_dprintf(int fd, const char *__restrict format, ...);
int ft_vdprintf(int fd, const char *__restrict format, va_list ap);
```

### 전역 변수·힙 할당 없이 `write()` 줄이기

한 글자씩 `write()`를 부르면 시스템 콜이 너무 많아지고, 전역 버퍼를 두면 호출 사이에 상태가 남아 재진입 문제가 생깁니다. [`ft_printf_io.c`](submitted/src/ft_printf_io.c)에서는 함수 호출 안에서만 살아 있는 스택 버퍼(`BUFSIZ`)에 출력을 모았다가 줄바꿈이나 호출 끝에서 내보냈고, 버퍼 여유보다 큰 문자열은 복사하지 않고 바로 `write()`했습니다. 개행 없는 서식 혼합 출력은 `write()` 1회, 16 KiB `%s`가 섞인 출력은 2회로 끝납니다. 정수와 문자도 스택 버퍼에 채워 힙 할당을 전혀 쓰지 않습니다.

### 단순한 변환 경로와 부분 쓰기 한계

- [`ft_printf.c`](submitted/src/ft_printf.c)는 일반 텍스트를 다음 `%`까지 구간으로 한 번에 넘기고 이어지는 `%%`도 앞 구간에 합쳐, 모든 출력이 같은 `io_write` 경로를 타게 했습니다.
- [`ft_printf_fmt.c`](submitted/src/ft_printf_fmt.c)에서는 16진수 대문자 표 하나에 비트 연산으로 소문자를 만들어 중복 표를 없앴고, 부호 있는 정수는 음수 상태에서 자릿수를 뽑아 `INT_MIN` 별도 분기를 없앴습니다.
- 짧은 쓰기(short write)를 끝까지 처리하도록 내장 `libft`에 [`ft_putnstr_fd`](submitted/libft/src/ftcustom/ft_putnstr_fd.c)를 추가했고, `write()`가 실패하면 즉시 `-1`을 반환합니다. 다만 이미 커널에 쓰인 앞부분 바이트는 되돌릴 수 없으며, 반환값 누적에는 `INT_MAX` 오버플로 검사를 두었습니다.

## 돌아보며 확인한 점 (`code-locality/` 비교)

내장 `libft` 의존을 떼어 내고 단일 C11 파일([`code-locality/reference/`](code-locality/reference/src/ft_printf.c))과 42 Norm 3파일([`code-locality/norm/`](code-locality/norm/Makefile))로 다시 짜면서 몇 가지 경계를 정리했습니다.

- 개행 출력 버퍼링 개선: 제출본은 `"hello %d %s!\n"`처럼 줄바꿈으로 끝나는 출력에서 기존 버퍼를 먼저 `write()`하고 `"\n"`을 한 번 더 `write()`해 시스템 콜이 2번 일어났습니다. 비교본은 개행 구간이 버퍼 여유에 들어가면 복사한 뒤 한 번만 flush하도록 고쳐 `write()`를 1회로 줄였습니다.
- 출력 전에 누적 길이가 `INT_MAX`를 넘는지 먼저 검사하고, 한 번의 `write()` 크기도 `INT_MAX` 이하로 나누었습니다.
- `%%`는 리터럴 `"%"`로 단순하게 출력하고, `%u`·`%x`·`%X`·`%p`를 진법 테이블 기반 `format_unsigned` 하나로 합쳤습니다.
- 문자열 끝에 혼자 남은 `%`, 지원하지 않는 서식, 쓰기 오류 모두 `-1`을 반환하도록 통일했습니다.

## 구성 및 빌드

- [`submitted/`](submitted/Makefile): 42 제출 원본(`src/`, `include/`, 내장 `libft/`)
- [`code-locality/reference/`](code-locality/reference/Makefile), [`code-locality/norm/`](code-locality/norm/Makefile): `libft` 의존 없는 `-std=c11 -pedantic-errors` 비교본

```sh
make -C submitted
cc -Wall -Wextra -Werror main.c -L submitted -lftprintf -I submitted/include -o test_submitted

make -C code-locality/reference
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/reference -lftprintf -I code-locality/reference/include -o test_ref

make -C code-locality/norm
cc -std=c11 -Wall -Wextra -Werror -pedantic-errors main.c \
    -L code-locality/norm -lftprintf -I code-locality/norm/include -o test_norm
```
