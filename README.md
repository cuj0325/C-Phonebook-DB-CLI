# C CLI Phonebook Database (`phonebook-db-cli`)

C언어 기반의 이중 연결 리스트(Doubly Linked List)와 바이너리 파일 입출력(`DATABASE.dat`), 
Linux `termios` 제어로 구현한 터미널 기반 연락처 데이터베이스 프로그램입니다.

## Tech Stack
- **Language:** C (C17)
- **OS / Build:** Ubuntu Linux, `gcc`, `GNU Make`
- **System / Low-level:** POSIX `termios` (Raw/Canonical 모드 제어), ANSI Escape Sequences, Binary File I/O

## Features
- **CRUD 관리:** 연락처(이름, 전화번호, 나이) 추가(`ADD`), 삭제(`REMOVE`), 검색(`SEARCH`), 수정(`EDIT`)
- **정렬 및 조회:** 나이 기준 정렬(`SORT`) 및 정렬된 테이블 포맷 출력(`PRINT`)
- **영속성 저장:** 프로그램 종료/실행 시 `DATABASE.dat` 바이너리 파일 자동 동기화
- **터미널 UX:** `Enter` 없이 단일 키 입력 처리 및 종료 시 터미널 상태(`ECHO`, `ICANON`) 자동 복구

## Troubleshooting & Engineering Notes

### 1. 초기 실행 후 `PRINT` 시 데이터가 깨져 보이던 문제
- **원인:** `DATABASE.dat`에서 레코드를 읽어 연결 리스트에 적재할 때 포인터·버퍼 초기화 및 링크 연결 순서가 어긋나 `SEARCH` 수행 전까지 출력이 정상 동작하지 않음.
- **해결:** 파일 로드 루틴에서 노드 동적 할당 직후 필드를 명확히 초기화하고, 더미 `Head`–`Tail` 사이 삽입 로직(`LinkedList`)을 일관되게 재사용하도록 수정.

### 2. 비정상 종료 시 터미널 입력 에코(`ECHO`) 미복구 문제
- **원인:** 단일 키 입력을 위해 `termios`에서 `ICANON`과 `ECHO` 플래그를 비활성화한 뒤, 복구 경로를 거치지 않고 종료되면 셸 프롬프트에서 키 입력이 보이지 않는 현상 발생.
- **해결:** `TerminalGuard.h`로 기존 `termios` 속성 백업 및 복원 로직을 분리하여 종료 경로에서 터미널 상태가 항상 복구되도록 처리.

### 3. 동적 할당 노드 해제 및 포인터 경계 안전성
- **원인:** 연결 리스트 전체 해제 시 `Head`부터 `Tail`까지 순회하면서 `free` 순서가 꼬이면 Dangling Pointer 접근 위험이 존재.
- **해결:** 다음 노드 포인터를 먼저 백업한 뒤 현재 노드를 해제하고, 빈 리스트·단일 노드·중복 값 정렬 등 경계 케이스를 점검.

## Demo

<p align="center">
  <img src="docs/일반화면.png" alt="Intro Banner" width="48%" />
  <img src="docs/정렬후화면.png" alt="SORT by Age" width="48%" />
</p>

<details>
<summary>전체 시나리오 스크린샷 10장 보기</summary>

| # | Screen | # | Screen |
| :---: | :--- | :---: | :--- |
| 1 | <img src="docs/초기화면.png" width="380" /> | 2 | <img src="docs/메뉴.png" width="380" /> |
| 3 | <img src="docs/검색.png" width="380" /> | 4 | <img src="docs/편집.png" width="380" /> |
| 5 | <img src="docs/소트.png" width="380" /> | 6 | <img src="docs/정렬후화면.png" width="380" /> |
| 7 | <img src="docs/삭제.png" width="380" /> | 8 | <img src="docs/삭제후화면.png" width="380" /> |
| 9 | <img src="docs/일반화면.png" width="380" /> | 10 | <img src="docs/종료.png" width="380" /> |

</details>

## Project Structure
```text
.
├── phonebook.c       # 프로그램 진입점 및 메인 이벤트 루프
├── LinkedList.c/.h   # 더미 Head/Tail 기반 이중 연결 리스트 CRUD, 정렬, 메모리 해제
├── File.c/.h         # DATABASE.dat 바이너리 직렬화/역직렬화
├── UI.c/.h           # 인트로 배너, 메뉴 바, 레코드 테이블 출력
├── TerminalGuard.h   # termios 설정 변경 및 종료 시 원상복구 가드
└── Makefile
```

## Build & Run
```bash
make 
./phonebook
