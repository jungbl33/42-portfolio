[English](README.en.md)

# 42 Gyeongsan Portfolio

42 경산 Common Core(Circle 0부터 Circle 2, 2026년 5월~10월)에서 완료한 핵심 과제 6건의 제출 코드와, 통과 이후 구조를 다시 정리해 본 비교본을 모아 둔 저장소입니다.

## 수록 과제

| 과제 | Circle | 영역 | 핵심 주제 | 구분 |
| --- | --- | --- | --- | --- |
| [Libft](libft/README.md) | 0 | C | C 표준 기본 함수(`libc`), 문자열·연결 리스트 정적 라이브러리 구현 | 단독 |
| [get_next_line](get_next_line/README.md) | 1 | C | 파일 디스크립터에서 정적 버퍼를 유지하며 한 줄씩 읽기 | 단독 |
| [ft_printf](ft_printf/README.md) | 1 | C | 가변 인자와 서식 문자열을 해석해 출력하는 `printf` 계열 라이브러리 구현 | 단독 |
| [push_swap](push_swap/README.md) | 1 | C | 두 스택과 11개 명령만으로 정수를 정렬하는 알고리즘 구현 | 협업 (`jungblee, sumpark`) |
| [Born2beRoot](born2beroot/README.md) | 2 | Linux | 최소 Linux 서버 구축(LUKS/LVM, SSH·방화벽·SELinux, `sudo`/PAM, `cron` 모니터링) | 단독 |
| [A-Maze-ing](a-maze-ing/README.md) | 2 | Python | 재사용 가능한 미로 생성·탐색 패키지와 MiniLibX 시각화 앱 구현 | 협업 (`jungblee, hyunlee`) |

## 저장소 구성

```text
42-portfolio/
├── libft/          # submitted/, code-locality/
├── get_next_line/  # submitted/, code-locality/
├── ft_printf/      # submitted/, code-locality/
├── push_swap/      # submitted/, code-locality/
├── born2beroot/    # monitoring.sh, signature.txt
└── a-maze-ing/     # submitted/, code-locality/
```

- `submitted/`: 42 평가 당시 제출한 원본 코드입니다. 시스템 설정 과제인 `born2beroot/`는 제출 파일(`monitoring.sh`, `signature.txt`)만 루트에 두었습니다.
- `code-locality/`: 통과 이후 코드 리뷰 스킬 [`code-locality`](https://github.com/jungbl33/code-locality)와 AI 코딩 에이전트를 활용해 구조·오류 처리·성능을 다시 정리해 본 비교본입니다. 제출 원본과 섞이지 않도록 따로 분리했습니다.
  - C 과제 4건은 42 Norm 없이 정리한 `reference/`와 42 Norm에 맞춘 `norm/`을 함께 두었습니다.
  - `a-maze-ing/code-locality/`는 바이너리 wheel, 타입 스텁, PNG 이미지를 복사하지 않고 `submitted/`의 파일을 그대로 씁니다.

각 과제의 고민과 선택, 비교 내용, 빌드·실행 방법은 위 표의 과제별 `README.md`에 적었습니다.
