#!/usr/bin/env python3
import json
import sys
import time
from pathlib import Path

import serial
from rich.console import Console
from rich.panel import Panel
from rich.table import Table

console = Console()

COMMON_PORTS = [
    "/dev/ttyACM0",
    "/dev/ttyACM1",
    "/dev/ttyUSB0",
    "/dev/ttyUSB1",
]


class FlipTClient:
    def __init__(self, port: str, baudrate: int = 115200):
        self.port = port
        self.baudrate = baudrate
        self.ser = None

    def connect(self):
        self.ser = serial.Serial(self.port, self.baudrate, timeout=3)
        time.sleep(1)

    def close(self):
        if self.ser:
            self.ser.close()

    def send(self, payload: dict) -> dict:
        if not self.ser:
            raise RuntimeError("Not connected")

        raw = json.dumps(payload).encode("utf-8") + b"\n"
        self.ser.write(raw)
        self.ser.flush()

        line = self.ser.readline().decode("utf-8", errors="replace").strip()
        if not line:
            return {"ok": False, "error": "NO_RESPONSE"}

        try:
            return json.loads(line)
        except json.JSONDecodeError:
            return {"ok": False, "error": "BAD_JSON", "raw": line}

    def get_info(self):
        return self.send({"cmd": "GET_INFO"})

    def get_address(self):
        return self.send({
            "cmd": "GET_ADDRESS",
            "coin": "BTC_TESTNET",
            "path": "m/84'/1'/0'/0/0",
            "show_on_device": True
        })


def detect_port():
    for port in COMMON_PORTS:
        if Path(port).exists():
            return port
    return None


def menu(client: FlipTClient):
    while True:
        console.print()
        table = Table(title="FlipT Client")
        table.add_column("Option")
        table.add_column("Action")
        table.add_row("1", "Get device info")
        table.add_row("2", "Get BTC testnet address")
        table.add_row("3", "Exit")
        console.print(table)

        choice = input("> ").strip()

        if choice == "1":
            resp = client.get_info()
            console.print(Panel(json.dumps(resp, indent=2), title="GET_INFO"))

        elif choice == "2":
            resp = client.get_address()
            console.print(Panel(json.dumps(resp, indent=2), title="GET_ADDRESS"))

        elif choice == "3":
            break

        else:
            console.print("[red]Invalid option[/red]")


def main():
    console.print(Panel.fit("FlipT PC Client v0.0.2", subtitle="Crypto-first Flipper signer"))

    port = sys.argv[1] if len(sys.argv) > 1 else detect_port()

    if not port:
        console.print("[red]No Flipper serial port found.[/red]")
        console.print("Try manually:")
        console.print("  python main.py /dev/ttyACM0")
        sys.exit(1)

    console.print(f"Connecting to [cyan]{port}[/cyan]...")

    client = FlipTClient(port)

    try:
        client.connect()
        console.print("[green]Connected.[/green]")
        menu(client)
    except Exception as e:
        console.print(f"[red]Error:[/red] {e}")
    finally:
        client.close()


if __name__ == "__main__":
    main()
