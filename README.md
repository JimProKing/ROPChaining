# ROP 체이닝 실습 (Return Oriented Programming)

스택 버퍼 오버플로로 복귀 주소를 덮어, 프로그램 안에 이미 있는 함수와 코드 조각(가젯)을 원하는 순서로 실행시키는 실습이다.
32비트 리눅스 프로그램 두 개를 대상으로, 주소를 찾는 것부터 gdb 로 스택을 한 줄씩 확인하는 것까지 따라 한다.

| | 대상 | 하는 일 |
| --- | --- | --- |
| 1차 체인 | `rop1a` | `rop1()` → `rop2()` → `rop3()` → `exit()` 를 차례로 호출 |
| 2차 체인 | `rop1b` | 인자가 있는 `rop2(int a)`, `rop3(int a, int b)` 를 호출하고 `pop; ret` 가젯으로 스택 정리 |
| Python | `payload.py` | `struct.pack` 으로 페이로드를 만들어 2차 체인을 다시 실행 |

## 준비물

- Windows 10/11
- [Docker Desktop](https://www.docker.com/products/docker-desktop/) (실행 중이어야 한다)
- Git

## 시작하기

```
git clone https://github.com/JimProKing/ROPChaining.git
```

1. `ROPChaining` 폴더의 `lab_start.bat` 을 더블클릭한다. 처음 한 번은 실습 이미지를 만드느라 5분쯤 걸린다. 끝나면 `root@rop-lab:~/labs/rop1#` 프롬프트가 뜨다.
2. `ROP체이닝_실습설명서.html` 을 브라우저로 열고 공정 0부터 상자 하나씩 따라 한다.

설명서 오른쪽의 기록표에 gdb 에서 읽은 주소를 적으면, 그 값이 명령어와 도해에 자동으로 들어간다.

## 구성

| 파일 | 내용 |
| --- | --- |
| `ROP체이닝_실습설명서.html` | 실습 설명서. 공정 0 ~ 9, 상자마다 할 일 · 보여야 하는 것 · 안 맞을 때 조치 |
| `lab_start.bat` | 실습 창을 연다. 이미지가 없으면 먼저 만든다 |
| `env/Dockerfile` | 실습 환경: Debian 11.0 (gcc 10.2.1, glibc 2.31-13, gdb 10.1 + peda, Python 2.7.18) |
| `main/rop1a.c` | 1차 체인의 취약 프로그램 |
| `main/rop1b.c` | 2차 체인의 취약 프로그램 |
| `main/payload.py` | 2차 체인을 만들어 실행하는 스크립트 (Python 2) |

`main` 폴더는 컨테이너 안의 `/root/labs/rop1` 로 연결된다. 실습 중에 만든 파일은 이 폴더에 남는다.

## 알아 둘 점

- 실습 중에 ASLR 을 끈다(`/proc/sys/kernel/randomize_va_space` = 0). 이 설정은 WSL2 전체에 적용된다. 설명서의 마지막 공정에서 되돌리고, `lab_start.bat` 도 창을 닫을 때 2로 되돌린다.
- 실습 컨테이너는 `--privileged` 로 실행된다. ASLR 설정을 바꾸고 gdb 가 프로그램을 붙잡기 위해서다.
- `rop1` · `rop2` · `rop3` 과 가젯의 주소는 같은 이미지에서 컴파일하므로 어느 PC 에서나 같다. `exit` 주소는 PC 에 따라 다를 수 있으니 직접 읽은 값을 쓴다.
- Windows 11 + Docker Desktop(WSL2) 에서 검증했다.
- 학습용 자료다. 자기 PC 의 실습 환경 안에서만 사용한다.

## 참고 자료

- [ired.team — ROP Chaining: Return Oriented Programming](https://www.ired.team/offensive-security/code-injection-process-injection/binary-exploitation/rop-chaining-return-oriented-programming): 예제 프로그램과 실습 구성의 바탕이 된 글
- [PEDA](https://github.com/longld/peda): 이 실습에서 쓰는 gdb 확장
