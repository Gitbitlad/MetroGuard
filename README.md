# MetroGuard: Child Safety Alert System for Metro Coaches

No child left behind at closing doors.

Built for the GenHacks solo hackathon and simulated in Tinkercad with an Arduino Uno.

## How it works

| State | LCD | LEDs | Buzzer | Coach door (servo) |
|---|---|---|---|---|
| Normal | MetroGuard / Normal | Green | Off | 0 degrees (closed) |
| Child alert | ALERT! CHILD / LEFT BEHIND! | Red | Continuous | 90 degrees (open) |
| Parent alert | PARENT ALERT / Searching child | Green | Off | 90 degrees (open) |
| Passenger report | REPORT SENT / Coach2 Majestic | Red | Beep | 90 degrees (open) |

## Connections

| Part | Arduino pin |
|---|---|
| Parent / Child / Report buttons (other leg to GND) | 2 / 3 / 4 |
| Green / Red LED (each with 220 ohm resistor) | 6 / 7 |
| Buzzer | 8 |
| Servo signal | 9 |
| I2C LCD (PCF8574, 0x27) SDA / SCL | A4 / A5 |

## Run it

1. Build the circuit in Tinkercad.
2. Paste the .ino code into the code editor (Text mode).
3. Start the simulation and hold a button.

## Limitations

This is a simulated prototype. Buttons stand in for real detection, the coach and station are fixed text, and no message is actually sent to staff.

## Future scope

Automatic detection with tags, a staff dashboard, help for elderly or disabled passengers, forgotten bag reports, and a railway version.
