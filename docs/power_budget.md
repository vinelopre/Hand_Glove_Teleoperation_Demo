# System power budget

I prepared this sizing worksheet in June 2024 (source: `ARA Power Budget.xlsx`) for the design as it was planned then: an Arduino Mega in the arm driving 7 MG996R and 5 SG90 servos, and an Arduino Nano in the glove. The system as built (see the main README) ended up with two Unos, a PCA9685 driver and 5 MG996R servos. The method is the same.

**Method:** power = V × I. That is scaled by the expected duty cycle, then by a 30% contingency, then by the part count. Servo currents use **stall current** (worst case under load), so the totals are deliberately conservative.

## Arm system

| Component | V | mA | W | Duty | Contingency | Count | Total (W) |
| :-- | --: | --: | --: | --: | --: | --: | --: |
| Arduino Mega 2560 Rev3 | 9 | 20 | 0.18 | 100% | 30% | 1 | 0.23 |
| MG996R servo (stall) | 6 | 2500 | 15.0 | 20% | 30% | 7 | 27.30 |
| SG90 micro servo (stall) | 6 | 600 | 3.6 | 10% | 30% | 5 | 2.34 |
| nRF24L01+ (receive) | 3.3 | 45 | 0.15 | 100% | 30% | 1 | 0.19 |
| **Arm total** | | | | | | | **30.07** |

## Glove system

| Component | V | mA | W | Duty | Contingency | Count | Total (W) |
| :-- | --: | --: | --: | --: | --: | --: | --: |
| Arduino Nano | 9 | 20 | 0.18 | 100% | 30% | 1 | 0.23 |
| nRF24L01+ (transmit) | 3.3 | 115 | 0.38 | 100% | 30% | 1 | 0.49 |
| 95 mm flex sensors | | | 1 (rated) | | | 5 | 1.00 |
| **Glove total** | | | | | | | **1.73** |

## Battery sizing (1 hour of run time)

| | Glove | Arm |
| :-- | --: | --: |
| Energy needed | 1.73 Wh | 30.07 Wh |
| Battery capacity chosen | 2 Wh | 40 Wh |
| Margin | 13.6% | 24.8% |
| Nominal voltage | 6 V | 6 V |
| Equivalent capacity | 333 mAh | 6,667 mAh |

## Notes from the worksheet

- Servo current uses stall current, so these figures are higher than typical operation.
- The flex-sensor datasheet gives only a power rating, not a consumption figure, so a rated 1 W was used as a placeholder.
- The nRF24L01+ transmitter and receiver are the same part in different operating modes.
