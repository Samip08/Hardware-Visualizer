import serial
import argparse
from rich.live import Live
from rich.table import Table
from rich.console import Console

def generate_table(pin_names, analog_values):
    table = Table(title="HWViz Analog Stream", border_style="dim")
    table.add_column("Pin", justify="left")
    table.add_column("Value (0-1023)", justify="right")

    for i, name in enumerate(pin_names):
        val = analog_values[i]
        table.add_row(name, str(val))
        
    return table

def main():
    parser = argparse.ArgumentParser(description="HWViz Minimal Analog Terminal")
    parser.add_argument("--port", type=str, required=True, help="Serial port (e.g., COM3 or /dev/ttyUSB0)")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--names", type=str, required=True, help="Comma-separated names (e.g., A0,A1,A2)")
    args = parser.parse_args()

    pin_names = [n.strip() for n in args.names.split(',')]
    num_pins = len(pin_names)
    console = Console()

    try:
        ser = serial.Serial(args.port, args.baud, timeout=1)
        console.print(f"Connected to {args.port} at {args.baud} baud.")
        
        with Live(generate_table(pin_names, [0]*num_pins), refresh_per_second=15, console=console) as live:
            while True:
                if ser.read(1) == b'V':
                    if ser.read(1) == b'A':
                        # Read 2 bytes for every watched pin
                        expected_bytes = num_pins * 2
                        payload = ser.read(expected_bytes)
                        
                        if len(payload) == expected_bytes:
                            analog_values = []
                            # Reassemble the low and high bytes
                            for i in range(num_pins):
                                low_byte = payload[i*2]
                                high_byte = payload[i*2 + 1]
                                full_val = low_byte | (high_byte << 8)
                                analog_values.append(full_val)
                                
                            live.update(generate_table(pin_names, analog_values))
                            
    except serial.SerialException as e:
        console.print(f"Serial Error: {e}")
    except KeyboardInterrupt:
        console.print("\nExiting HWViz.")

if __name__ == "__main__":
    main()