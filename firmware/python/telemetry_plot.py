import argparse
import csv
from pathlib import Path
import matplotlib.pyplot as plt
import serial


def main():
    parser = argparse.ArgumentParser(description="Log and plot PID motor RPM telemetry.")
    parser.add_argument("--port", required=True, help="Serial port, e.g. COM3 or /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=115200, help="Baud rate (default: 115200)")
    parser.add_argument("--out-csv", default="rpm_log.csv", help="Output CSV filename")
    parser.add_argument("--out-img", default="docs/step_response.png", help="Output plot filename")
    args = parser.parse_args()

    times_s = []
    target_rpm = []
    actual_rpm = []
    pwm_vals = []

    out_csv = Path(args.out_csv)
    out_img = Path(args.out_img)
    out_img.parent.mkdir(parents=True, exist_ok=True)

    print(f"Listening on {args.port} at {args.baud} baud. Press Ctrl+C to stop and plot.")
    with serial.Serial(args.port, args.baud, timeout=1) as ser, out_csv.open("w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["time_ms", "target_rpm", "actual_rpm", "pwm"])

        try:
            while True:
                line = ser.readline().decode("utf-8", errors="ignore").strip()
                if not line or line.startswith("time_ms"):
                    continue
                parts = line.split(",")
                if len(parts) != 4:
                    continue
                try:
                    t_ms = float(parts[0])
                    tgt = float(parts[1])
                    act = float(parts[2])
                    pwm = float(parts[3])
                except ValueError:
                    continue

                writer.writerow([t_ms, tgt, act, pwm])
                times_s.append(t_ms / 1000.0)
                target_rpm.append(tgt)
                actual_rpm.append(act)
                pwm_vals.append(pwm)
        except KeyboardInterrupt:
            print(f"\nSaved telemetry to {out_csv}")

    if not times_s:
        print("No valid telemetry rows captured.")
        return

    t0 = times_s[0]
    rel_t = [t - t0 for t in times_s]

    fig, (ax1, ax2) = plt.subplots(2, 1, sharex=True, figsize=(8, 5.5))
    ax1.plot(rel_t, target_rpm, "--", label="Target RPM")
    ax1.plot(rel_t, actual_rpm, label="Actual RPM")
    ax1.set_ylabel("Speed (RPM)")
    ax1.set_title("Closed-Loop PID Motor Speed Response")
    ax1.legend()
    ax1.grid(True)

    ax2.plot(rel_t, pwm_vals, label="PWM Output (0-255)")
    ax2.set_xlabel("Time (s)")
    ax2.set_ylabel("PWM")
    ax2.legend()
    ax2.grid(True)

    fig.tight_layout()
    fig.savefig(out_img, dpi=150)
    print(f"Saved plot to {out_img}")
    plt.show()


if __name__ == "__main__":
    main()
