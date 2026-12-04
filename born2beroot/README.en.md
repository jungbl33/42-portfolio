[한국어](README.md) · [Overview](../README.en.md)

# Born2beRoot

42 Gyeongsan Circle 2 system administration project manually installing a minimal Rocky Linux 10.2 server in VirtualBox to set up disk encryption, LVM, account and password policies, firewall/SELinux rules, and scheduled monitoring. Virtual disk images (`.vdi`) are excluded; this directory keeps [`monitoring.sh`](monitoring.sh), the final disk SHA-1 digest ([`signature.txt`](signature.txt)), and the setup notes.

## Key decisions and lessons

### Disk encryption and partition layout

On an approximately 30 GiB virtual disk, only `/boot` (2 GiB, `ext4`) sits outside encryption. GRUB needs to read the kernel and `initramfs` early in boot before it can ask for the LUKS passphrase and unlock the rest of the disk. The remaining space layers four LVM logical volumes on top of LUKS, leaving roughly 8 GiB free in the volume group for future growth.

| Logical volume | Size | Role |
| --- | ---: | --- |
| `root` | 10 GiB | `ext4`, `/` (OS, packages, system state) |
| `home` | 4 GiB | `ext4`, `/home` (user files) |
| `var_log` | 2 GiB | `ext4`, `/var/log` (isolated system and `sudo` I/O logs) |
| `swap` | 4 GiB | Swap space under memory pressure |

LUKS protects an offline `.vdi` image if the disk file is copied, while runtime file access after unlock depends on Unix permissions and SELinux. Putting `/var/log` on its own volume keeps log growth from filling `/`, though log rotation and free-space checks still matter because a full `var_log` volume can interrupt `sudo` I/O logging.

### SSH, firewall, SELinux, and account policies

Host `127.42.42.42:4242` forwards over NAT to guest `4242/tcp` with direct `root` SSH login disabled. Because `firewalld` and SELinux (`Enforcing`) both run on Rocky Linux, moving SSH to a custom port requires keeping `sshd_config`, the firewall rule, and the SELinux port label aligned or connections fail.

Admin actions go through `sudo` (3-attempt limit, `requiretty`, fixed `secure_path`, `/var/log/sudo/` I/O logs), paired with PAM password rules (at least 10 characters, mixed case and digits, no more than 3 identical consecutive characters, no username substring, at least 7 characters changed from the previous password, 2-day minimum and 30-day maximum password age, applied to `root` as well).

### Keeping `monitoring.sh` reliable under `cron`

[`monitoring.sh`](monitoring.sh) gathers 12 host metrics (OS/kernel, CPU, memory/disk, last boot, LVM status, TCP connections, logged-in users, IP/MAC, `sudo` count) and sends them with `wall`. Installing it at `/usr/local/sbin/monitoring.sh` (`root`, mode `755`) in `root`'s `crontab` meant handling differences between an interactive shell and `cron`:

- Fixed paths and locale: Because `cron` uses a minimal `PATH`, both the interpreter and script use absolute paths. Setting `export LC_ALL=C` at the top keeps `free`/`df` labels (`Mem:`, `total`) and decimal formatting consistent regardless of locale.
- Current CPU load and usable memory: The first line of `vmstat 1 2` is the cumulative average since boot, so CPU load uses `100 - $15` (idle) from the second sample. Memory shows `available` from `free -m` alongside `used` so Linux page cache does not distort headroom, and disk totals pass `-x tmpfs -x devtmpfs` to skip virtual filesystems.
- Machine-friendly command flags: Rather than slicing human-formatted output, the script uses stable formats (`lscpu -p`, `lsblk -rn -o TYPE`, `ss -Htn state established`, `ip -4 -o`, `/sys/class/net/enp0s3/address`, `sudoreplay -d /var/log/sudo -l`), deduplicates logged-in usernames from `who`, and pipes `{ ... } | wall` so all 12 lines arrive together.

```text
*/10 * * * * /bin/bash /usr/local/sbin/monitoring.sh
@reboot /bin/bash /usr/local/sbin/monitoring.sh
```

## Files and check

- [`monitoring.sh`](monitoring.sh): status broadcast script
- [`signature.txt`](signature.txt): final SHA-1 digest of the submitted `.vdi` image

```sh
bash -n monitoring.sh
```
