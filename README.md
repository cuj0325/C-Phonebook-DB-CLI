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

## Project Structure
'''text
.
├── phonebook.c       # 프로그램 진입점 및 메인 이벤트 루프
├── LinkedList.c/.h   # 더미 Head/Tail 기반 이중 연결 리스트 CRUD, 정렬, 메모리 해제
├── File.c/.h         # DATABASE.dat 바이너리 직렬화/역직렬화
├── UI.c/.h           # 인트로 배너, 메뉴 바, 레코드 테이블 출력
├── TerminalGuard.h   # termios 설정 변경 및 종료 시 원상복구 가드
└── Makefile
'''

## Build & Run
```bash
make 
./phonebook
