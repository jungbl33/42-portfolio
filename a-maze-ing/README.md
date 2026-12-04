[English](README.en.md) · [상위 목록](../README.md)

# A-Maze-ing

설정 파일을 읽어 미로를 만들고 16진수 벽 데이터와 최단 경로를 파일로 저장한 뒤, 같은 미로를 MiniLibX 창으로 보여 주는 42 경산 Circle 2 Python 협업 과제입니다. `hyunlee`가 미로 생성·최단 경로 패키지([`submitted/mazegen/`](submitted/mazegen/generator.py))를, `jungblee`가 설정 파싱·파일 출력·MiniLibX 시각화([`submitted/a_maze_ing.py`](submitted/a_maze_ing.py))와 패키징을 맡았습니다. 그래픽 앱 안에 들어가면서도 미로 생성기만 따로 설치해 쓸 수 있는 패키지로 분리하는 일과, Python에서 C 그래픽 라이브러리(MiniLibX)의 메모리와 예외를 안전하게 다루는 데 집중했습니다.

## 핵심 고민과 선택 (`submitted/`)

### GUI 앱과 독립 패키지 경계 나누기

미로 생성기 안에 설정 파일 읽기나 그래픽 코드가 섞이면 다른 곳에서 재사용하기 어렵습니다. 그래서 [`mazegen`](submitted/mazegen/README.md)은 Python 표준 라이브러리만 써서 미로 생성(반복 DFS, 루프 추가, 중앙 `42` 패턴 배치)과 BFS 최단 경로 계산만 맡고, 설정 파싱·파일 저장·크기 경고·창 조작(`R`/`P`/`C`/`Escape`)은 모두 `a_maze_ing.py`에 두었습니다.

[`pyproject.toml`](submitted/pyproject.toml)에서도 `mazegen`의 런타임 의존성은 비워 두고, `flake8`·`mypy`·MiniLibX wheel은 개발 의존성(`dev`)으로 분리하며 타입 스텁([`typings/mlx/`](submitted/typings/mlx/mlx.pyi))은 `mypy` 설정에 따로 두어 단독 wheel로 빌드할 수 있게 했습니다. 난수 생성기도 내부에서 매번 새로 만들지 않고 호출자가 넘긴 `random.Random`을 그대로 쓰게 두어, 앱에서 한 번 만든 시드로 `R` 키를 눌러도 같은 미로가 반복되지 않고 다음 미로로 이어집니다.

### 미로 생성과 최단 경로 그래프 알고리즘 선택

- 기본 트리 생성 (반복 DFS vs 재귀 DFS·Kruskal·Prim): 모든 통행 칸을 연결하는 스패닝 트리를 만들 때 재귀 DFS, 무작위 Kruskal, Prim 같은 후보 중 명시적 스택을 쓰는 반복 DFS를 택했습니다. 재귀 DFS는 `100x100` 이상 큰 미로에서 Python 재귀 한도를 넘길 수 있고, Kruskal은 후보 간선을 전부 만들어 섞고 유니온 파인드까지 유지해야 합니다. Kruskal이나 Prim으로 복도 모양을 바꿔도 과제 요구 조건을 더 잘 만족하는 것은 아니었습니다. 반면 반복 DFS는 1차원 `bytearray` 벽 배열에서 사방이 막힌 값(`15`)을 그대로 미방문 표시로 써서 별도 방문 집합이 필요 없고, `O(V + E)` 시간과 `O(V)` 메모리로 구현이 단순합니다. `PERFECT=True`일 때는 사이클이 없는 트리라 열린 `3x3` 공간도 자연히 생기지 않습니다.
- 루프 추가와 열린 `3x3` 배제 (`PERFECT=False`): 기본 모드에서는 열 수 있는 막다른길을 없애고 독립 순환을 2개 이상 만들면서도 열린 `3x3` 공간은 피해야 합니다. 일부 벽을 미리 못 열게 막아 두거나 벽을 열 때마다 `3x3`을 검사해 되돌리는 대신, 위에서 아래·왼쪽에서 오른쪽 순서로 막다른길(벽 3개)을 훑으며 북·동·남·서 순으로 첫 허용 벽을 열었습니다. 추가된 순환이 2개 미만일 때만 남은 동·남쪽 벽을 열어 2개까지 보충합니다. 무방향 DFS 트리에서는 트리에 없는 간선이 서로 다른 자식 가지 사이를 잇지 않기 때문에, DFS와 이 고정 순서를 함께 쓰면 별도 검사 없이도 열린 `3x3`이 생기지 않습니다(보충 단계도 순환 2개에서 멈추므로 순환 4개가 필요한 열린 `3x3`은 불가능합니다). 다만 이 보장이 DFS와 처리 순서에 묶이므로, 나중에 Kruskal처럼 다른 트리 알고리즘으로 바꾸거나 순서를 바꿀 때는 `3x3` 방지 조건을 다시 확인해야 합니다.
- 최단 경로 탐색 (BFS): 모든 통로의 이동 비용이 1로 같기 때문에 Dijkstra나 A*처럼 우선순위 큐를 쓸 이유가 없었습니다. 최종 벽 배열 위에서 BFS 한 번으로 `O(V + E)` 최단 경로를 구해 `MazeGenerator.path`에 담아 두었고, 파일 출력과 화면 표시가 같은 경로를 그대로 쓰게 했습니다.

### 재사용 패키지 라이선스 선택

재사용 패키지의 라이선스는 흔히 쓰는 MIT 대신 [Blue Oak Model License 1.0.0](submitted/LICENSE.md)을 선택했습니다. MIT는 단순하지만 명시적인 특허 허락이 없고, Apache-2.0은 특허 조항이 있는 대신 변경 표시 같은 재배포 부담이 늘어납니다. Blue Oak는 문장이 짧고 읽기 쉬우면서 기여자 범위의 특허 허락을 명시하고, 재배포할 때도 본문이나 링크만 전달하면 됩니다. 실수로 고지를 빠뜨려도 30일 안에 보완할 수 있습니다. 인지도는 MIT보다 낮지만 다른 프로젝트에서 부담 없이 가져다 쓰기 좋다고 판단해 채택했고, 개발용으로 동봉한 MiniLibX는 `mazegen` wheel에 넣지 않고 원래 MIT 라이선스([`third_party/mlx/LICENSE.md`](submitted/third_party/mlx/LICENSE.md))를 그대로 유지했습니다.

### MiniLibX 렌더링 최적화와 네이티브 자원 관리

- 타일 전처리와 배경 캐시: 매번 타일 이미지를 MLX로 다시 그리거나 경로 표시(`P`)를 켜고 끌 때마다 미로 전체를 새로 그리면 낭비가 큽니다. [`submitted/a_maze_ing.py`](submitted/a_maze_ing.py)는 시작할 때 PNG 타일 8장을 한 번만 읽어 투명 여백과 줄 패딩을 걷어 낸 픽셀 데이터만 남기고 임시 이미지는 바로 해제합니다. 정적 벽 레이어는 `self.background`에 캐시해 두었다가, `P`를 누를 때는 배경 바이트만 복사하고 경로와 입출구만 다시 그립니다(색상 변경 `C`나 재생성 `R` 때만 캐시를 비웁니다).
- 메모리 수명과 화면 동기화: MLX 프레임 버퍼를 직접 가리키는 `memoryview`가 열린 채로 이미지를 해제하면 문제가 생기므로, 항상 `memoryview`를 먼저 닫은 뒤 이미지·창·MLX 인스턴스 순으로 정리했습니다. 화면 출력 직후 `mlx_sync`로 GPU가 프레임을 다 읽을 때까지 기다려 다음 입력이 픽셀 버퍼를 덮어쓰지 않게 했고, 새 미로는 파일 저장이 끝난 뒤에만 화면을 교체했습니다. 또 Python 예외가 C 콜백 밖으로 튀어나가지 않도록 콜백 안에서 처리했습니다.

## 돌아보며 확인한 점 (`code-locality/` 비교)

출력 결과는 그대로 유지하면서 [`code-locality/`](code-locality/a_maze_ing.py)로 다시 정리해 보니 제출본에서 아쉬웠던 세 가지가 분명해졌고, 린트 예외 주석(`# noqa`)도 모두 없앨 수 있었습니다.

- C 콜백의 포괄적 예외 처리: 제출본은 C 콜백 밖으로 예외가 새지 않게 하려고 모든 `Exception`을 한꺼번에 잡았습니다. 그러다 보니 파일·화면 오류와 실제 코드 버그가 섞여 버렸습니다. 비교본에서는 예상 가능한 `DisplayError`·`OSError`만 `stderr`에 남기고, 나머지 예기치 않은 예외는 따로 담아 두었다가 이벤트 루프(`mlx_loop`)가 끝난 직후 다시 발생시키게 나누었습니다.
- `hasattr` 기반 정리에서 `ExitStack`으로: 제출본 `Window.close`는 초기화 중간에 실패했을 때 어디까지 만들어졌는지 `hasattr`로 일일이 확인하며 해제했습니다. 비교본은 자원 생성과 이벤트 루프를 [`run_window`](code-locality/a_maze_ing.py)의 `ExitStack` 스코프 하나로 묶어, 중간에 실패하든 정상 종료하든 만든 역순으로 안전하게 정리되고 콜백마다 창이 닫혔는지 확인할 필요도 없어졌습니다.
- 설정 검증과 내부 구현 의존 끊기: [`parse_config`](code-locality/a_maze_ing.py)가 딕셔너리 대신 불변 `MazeConfig` 데이터클래스를 돌려주도록 바꿔 검증을 한곳에 모았습니다. 또 제출본 `a_maze_ing.py`는 "`42` 패턴 칸만 사방이 벽(`15`)으로 남는다"는 생성기 내부 규칙에 기대 `walls` 전체를 훑어 패턴 유무를 판단했는데, 비교본 [`MazeGenerator`](code-locality/mazegen/generator.py)는 읽기 전용 속성(`__slots__`·`@property`)과 함께 `has_pattern`을 직접 제공해 이 의존을 끊었습니다.

## 구성 및 실행

- [`submitted/`](submitted/a_maze_ing.py): 42 제출 원본, PNG 에셋([`assets/`](submitted/assets/wall-0.png)), `mypy` 스텁([`typings/mlx/`](submitted/typings/mlx/__init__.pyi)), Ubuntu MiniLibX 2.2 wheel([`third_party/mlx/`](submitted/third_party/mlx/README.md)), [`mazegen-1.0.0-py3-none-any.whl`](submitted/mazegen-1.0.0-py3-none-any.whl)
- [`code-locality/`](code-locality/Makefile): 비교본(`a_maze_ing.py`, `mazegen/`); wheel·스텁·PNG 에셋은 `../submitted/`에서 참조

```sh
# 42 제출 원본 (Linux x86-64 + X11/XWayland + Vulkan + uv)
make -C submitted install && make -C submitted run
make -C submitted lint && make -C submitted lint-strict

# code-locality 비교본
make -C code-locality install && make -C code-locality run
make -C code-locality lint && make -C code-locality lint-strict
```

그래픽 환경 없이 `mazegen`만 단독으로 사용할 때는 다음과 같이 호출합니다.

```python
from random import Random
from mazegen import MazeGenerator

maze = MazeGenerator(25, 17, (0, 0), (24, 16), rng=Random(42), perfect=False)
print(maze.entry, maze.exit, len(maze.path))
```
