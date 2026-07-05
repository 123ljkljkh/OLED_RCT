import time
from datetime import datetime

import serial
from serial import SerialException


PORT = "COM5"
BAUDRATE = 115200
TIMEOUT = 2


def build_time_command():
    now = datetime.now()
    return now.strftime("T%Y%m%d%H%M%S")


def main():
    command = build_time_command()

    try:
        with serial.Serial(
            port=PORT,
            baudrate=BAUDRATE,
            bytesize=serial.EIGHTBITS,
            parity=serial.PARITY_NONE,
            stopbits=serial.STOPBITS_ONE,
            timeout=TIMEOUT,
        ) as ser:
            time.sleep(1)
            ser.write(command.encode("ascii"))
            ser.flush()
            print(f"Sent: {command}")

            reply = ser.readline().decode("ascii", errors="replace").strip()
            if reply:
                print(f"STM32: {reply}")
            else:
                print("STM32: no reply before timeout")

    except SerialException as exc:
        print(f"Serial error: {exc}")
    except OSError as exc:
        print(f"OS error: {exc}")


if __name__ == "__main__":
    main()
