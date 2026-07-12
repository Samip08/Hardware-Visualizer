import serial
import argparse
import time
from rich.live import Live
from rich.table import Table
from rich.console import Console

def generate_table(pin_names, state_mask):
    table = Table(title="HARDWARE VISUALIZER [LIVE]", style="cyan", border_style="blue")
    table.add_column("PIN", justify="center", style="magenta")
    table.add_column("STATE", justify="center", width=20)

    for i, name in enumerate(pin_names):
        # Extract the bit for this specific pin index
        is_high = (state_mask & (1 << i)) != 0
        
        if is_high:
            state_ui = "[bold green]██████ HIGH ██████[/bold green]"
        else:
            state_ui = "[dim white]░░░░░░ LOW  ░░░░░░[/dim white]"
            
        table.add_row(name, state_ui)
        
    return table

def main():
    parser = argparse.ArgumentParser(description="HWViz Terminal Dashboard")
    parser.add_argument("--port", type=str, required=True, help="Serial port (e.g., COM3 or /dev/ttyUSB0)")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--names", type=str, required=True, help="Comma-separated names matching the watch() order (e.g., LPWM,RPWM,EN)")
    args = parser.parse_args()

    pin_names = [n.strip() for n in args.names.split(',')]
    console = Console()

    try:
        ser = serial.Serial(args.port, args.baud, timeout=1)
        console.print(f"[bold green]Connected to {args.port} at {args.baud} baud.[/bold green]")
        
        with Live(generate_table(pin_names, 0), refresh_per_second=20, console=console) as live:
            while True:
                # Hunt for the 'V' 'Z' sync bytes
                if ser.read(1) == b'V':
                    if ser.read(1) == b'Z':
                        # Read the 16-bit payload
                        payload = ser.read(2)
                        if len(payload) == 2:
                            state_mask = payload[0] | (payload[1] << 8)
                            live.update(generate_table(pin_names, state_mask))
                            
    except serial.SerialException as e:
        console.print(f"[bold red]Serial Error: {e}[/bold red]")
    except KeyboardInterrupt:
        console.print("[bold yellow]Exiting HWViz.[/bold yellow]")

if __name__ == "__main__":
    main()