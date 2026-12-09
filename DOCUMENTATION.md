# GSM Based Home Appliance Control System:

## 1. Abstract

This project enables remote control of home appliances using SMS communication. The GSM modem receives commands sent through a mobile phone, and the LPC2129 (ARM7) microcontroller processes them to control the corresponding appliances. A 20x4 LCD displays the current status of each appliance. Additionally, a push button connected to an external interrupt provides an instant all-off function to switch OFF all appliances simultaneously.

## 2. Objectives
- Remotely operate home appliances from anywhere with mobile network access.
- Display the current operating status of all appliances on the LCD.
- Identify invalid SMS commands and notify the user through an SMS response.
- Include a manual push button to switch OFF all appliances simultaneously.

## 3. Components
| Component | Purpose |
|---|---|
| LPC2129 (ARM7) | Main controller |
| GSM modem (SIM800/SIM900) | Receives and sends SMS |
| 20x4 LCD | Displays appliance status |
| L293D motor driver | Drives the DC fan |
| DC fan | Appliance 3 |
| 2 LEDs | Light 1 and Light 2 |
| Buzzer | Appliance 4 |
| Push button | Emergency "all off" (EINT1) |
| Power supply | 5V logic, separate motor supply |

## 4. Block Diagram
```mermaid
flowchart LR
    A[Mobile phone] -- SMS --> B[GSM modem]
    B -- UART0 --> C[LPC2129]
    C --> D[Light 1 / Light 2]
    C --> E[L293D + DC fan]
    C --> F[Buzzer]
    C --> G[20x4 LCD]
    H[Reset button] -- EINT1 --> C
```

## 5. Pin Connections
| Device | Pin |
|---|---|
| GSM modem (UART0 TX/RX) | P0.0, P0.1 |
| LCD data and control | P0.4 to P0.13 |
| Reset button (EINT1) | P0.14 |
| Light 1, Light 2 | P0.17, P0.18 (active low) |
| Fan (L293D 1A, 2A) | P0.19, P0.20 |
| Buzzer | P0.27 (active low) |

### Fan control (L293D)
| 1A | 2A | Fan |
|---|---|---|
| 0 | 0 | OFF |
| 0 | 1 | ON |
| 1 | 0 | RESERVE |
| 0 | 1 | OFF |

## 6. SMS Commands
| Command | Action |
|---|---|
| `light1on` / `light1off` | Light 1 ON / OFF |
| `light2on` / `light2off` | Light 2 ON / OFF |
| `fanon` / `fanoff` | Fan ON / OFF |
| `buzzeron` / `buzzeroff` | Buzzer ON / OFF |

->Commands must be lowercase with no spaces. Any other text sends back "Invalid Command is received".

## 7. Working
1. **Start-up:** GPIO, UART0 (9600 baud), LCD and the external interrupt are initialised. All appliances start OFF.
2. **GSM setup:** the controller sends these AT commands:
   - `AT` checks the modem
   - `AT+CMGF=1` selects SMS text mode
   - `AT+CNMI=2,2,0,0,0` sends new SMS straight to the UART
3. **Ready message:** an SMS "Gsm Is Ready To receive the commands" is sent to the owner.
4. **Command handling:** the program reads the `+CMT` header and the message body from the UART and compares the text with the known commands using `strcmp`.
5. **Action:** the matching appliance is switched and the LCD line is updated. An unknown command triggers the invalid-command SMS.
6. **Emergency off:** pressing the button raises the EINT1 interrupt. The ISR turns all appliances OFF and refreshes the LCD.

## 8. Flowchart
```mermaid
flowchart TD
    A[Start] --> B[Initialise GPIO, UART, LCD, interrupt]
    B --> C[Configure GSM modem]
    C --> D[Send ready SMS]
    D --> E[Wait for SMS]
    E --> F{Valid command?}
    F -- Yes --> G[Switch appliance and update LCD]
    F -- No --> H[Send invalid command SMS]
    G --> E
    H --> E
    I[Button pressed] -.-> J[ISR: all appliances OFF]
```

## 9. Software
- Language: Embedded C
- IDE: Keil uVision
- Flash tool: Flash Magic
- Files:
  - `main.c` is the main program
  - `uart.h` has the UART driver and timer delays
  - `lcd_driver.h` is the LCD driver
  - `delay.h` has the delay functions

## 10. Results
Every appliance responded correctly to its SMS command, the LCD showed the matching status, invalid commands produced the alert SMS, and the reset button turned all appliances off.

## 11. Applications
- Smart home automation and appliance management.
- Remote operation of agricultural pumps and motors.
- Wireless control of electrical appliances in offices and commercial shops.
- Remote monitoring and control of industrial equipment.
- Electrical appliance management in schools, hospitals, and other institutions.

## 12. Future Scope
- Restrict appliance control to registered mobile numbers for secure access.
- Provide SMS notifications to confirm the execution of each command.
- Expand appliance control by integrating additional relays.
- Implement PWM-based fan speed regulation.
- Integrate temperature, gas, and fire sensors to generate safety alerts.

## 13. Conclusion
This system enables users to remotely operate lights, a fan, and a buzzer through SMS commands without requiring an internet connection. It offers a cost-effective solution for home automation and can be easily expanded to support additional appliances.
