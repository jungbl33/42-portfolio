[English](README.en.md) · [상위 목록](../README.md)

# Born2beRoot

VirtualBox 위에 Rocky Linux 10.2 Minimal 서버를 수동 설치해 디스크 암호화·LVM, 계정·비밀번호 정책, 방화벽·SELinux, 자동 모니터링을 직접 구성하고 검증한 42 경산 Circle 2 시스템 관리 과제입니다. 가상 디스크 이미지(`.vdi`)는 제외하고 제출한 [`monitoring.sh`](monitoring.sh), 최종 디스크 SHA-1 체크섬([`signature.txt`](signature.txt)), 주요 구성 근거를 보관합니다.

## 핵심 고민과 확인한 점

### 디스크 암호화와 파티션 구성

약 30 GiB 가상 디스크에서 `/boot`(2 GiB, `ext4`)만 암호화 밖에 두었습니다. 부팅 초기 단계에서 GRUB이 커널과 `initramfs`를 먼저 읽어야 LUKS 암호를 입력받아 나머지 디스크를 열 수 있기 때문입니다. 나머지 공간은 `LUKS` 위에 `LVM` 논리 볼륨 4개를 올렸고, 나중에 파티션을 늘릴 수 있도록 볼륨 그룹에 약 8 GiB의 여유 공간을 남겨 두었습니다.

| 논리 볼륨 | 크기 | 용도 |
| --- | ---: | --- |
| `root` | 10 GiB | `ext4`, `/` (OS·패키지·시스템 상태) |
| `home` | 4 GiB | `ext4`, `/home` (사용자 파일) |
| `var_log` | 2 GiB | `ext4`, `/var/log` (시스템·`sudo` 입출력 로그 분리) |
| `swap` | 4 GiB | 메모리 압박 시 사용하는 스왑 공간 |

LUKS는 꺼진 가상 디스크 파일(`.vdi`)이 유출됐을 때를 막는 장치이고, 부팅 후 실행 중인 파일 접근은 유닉스 권한과 SELinux가 막습니다. 또 로그가 쌓여 `/`가 가득 차는 일을 막으려고 `/var/log`를 별도 볼륨으로 뺐지만, 이 볼륨 자체가 가득 차도 `sudo` 입출력 기록이 막힐 수 있어 로그 순환과 용량 점검이 함께 필요합니다.

### SSH, 방화벽, SELinux와 계정 권한

호스트 `127.42.42.42:4242`를 게스트 `4242/tcp`로 NAT 포워딩하고 `root`의 직접 SSH 로그인을 막았습니다. Rocky Linux는 `firewalld`와 SELinux(`Enforcing`)가 함께 켜져 있어, SSH 포트를 바꿀 때 `sshd_config`, 방화벽 허용 포트, SELinux 포트 레이블 세 곳을 모두 맞춰야 접속된다는 점을 확인했습니다.

관리자 권한은 `sudo`(인증 실패 3회 제한, `requiretty`, `secure_path` 고정, `/var/log/sudo/` 입출력 기록)로만 허용했고, 비밀번호 정책(10자 이상, 대소문자·숫자 포함, 같은 문자 3회 초과 금지, 사용자명 포함 금지, 이전 비밀번호와 7자 이상 차이, 변경 최소 2일·최대 30일 주기, `root`에도 적용)을 PAM으로 묶었습니다.

### `cron`에서 안정적으로 동작하는 `monitoring.sh`

[`monitoring.sh`](monitoring.sh)는 OS·커널, CPU, 메모리·디스크, 마지막 부팅 시각, LVM 여부, TCP 연결, 로그인 사용자 수, IP·MAC, `sudo` 횟수 등 12개 지표를 모아 `wall`로 알리는 스크립트입니다. `/usr/local/sbin/monitoring.sh`(`root`, `755`)에 두고 `root`의 `crontab`에 등록하면서, 사람이 터미널에서 실행할 때와 다른 `cron` 환경에서 조용히 깨질 수 있는 부분들을 손봤습니다.

- 경로와 로캘 고정: `cron`은 로그인 셸과 `PATH`가 달라 인터프리터와 스크립트 경로를 모두 절대 경로로 적었습니다. 맨 앞에 `export LC_ALL=C`를 넣어 시스템 언어 설정 때문에 `free`·`df` 출력 문구(`Mem:`, `total`)나 소수점 형식이 바뀌지 않게 했습니다.
- 현재 CPU 부하와 실제 여유 메모리: `vmstat 1 2`의 첫 줄은 부팅 이후 누적 평균이므로 두 번째 줄의 유휴 비율(`100 - $15`)로 현재 부하를 구했습니다. 메모리는 Linux 페이지 캐시 때문에 `used`만 보면 헷갈려 `free -m`의 `available`을 함께 보여 주고, 디스크는 `-x tmpfs -x devtmpfs`로 가상 파일 시스템을 뺐습니다.
- 파싱하기 쉬운 옵션 사용: 사람이 읽기 좋은 출력에서 문자열을 잘라 쓰지 않고 `lscpu -p`, `lsblk -rn -o TYPE`, `ss -Htn state established`, `ip -4 -o`, `/sys/class/net/enp0s3/address`, `sudoreplay -d /var/log/sudo -l`처럼 형식이 고정된 출력을 썼습니다. 로그인 사용자는 `who` 결과에서 중복을 제거했고, 12줄을 `{ ... } | wall`로 묶어 한 번에 전송했습니다.

```text
*/10 * * * * /bin/bash /usr/local/sbin/monitoring.sh
@reboot /bin/bash /usr/local/sbin/monitoring.sh
```

## 파일 및 확인

- [`monitoring.sh`](monitoring.sh): 시스템 상태 방송 스크립트
- [`signature.txt`](signature.txt): 제출용 `.vdi` 가상 디스크의 최종 SHA-1 체크섬

```sh
bash -n monitoring.sh
```
