"""Run the firmware in QEMU and check its log."""
import subprocess
import sys

CMD = ["qemu-system-arm", "-M", "mps2-an385", "-nographic", "-semihosting", "-kernel", "app.elf"]
log = subprocess.run(CMD, capture_output=True, text=True, timeout=20).stdout
rows = [line.split(",") for line in log.splitlines() if line.startswith("SAMPLE,")]

checks = {
    "50 samples received": len(rows) == 50,
    "in order": [int(r[1]) for r in rows] == list(range(50)),
    "WEAK flag below -110 dBm": all((int(r[2]) < -110) == (r[3] == "WEAK") for r in rows),
    "firmware finished": "DONE" in log,
}
for name, ok in checks.items():
    print("PASS" if ok else "FAIL", name)
sys.exit(0 if all(checks.values()) else 1)
