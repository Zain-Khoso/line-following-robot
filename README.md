<div align="center">

# 🤖 Line Follower Robot

**A 3-sensor Arduino line follower that takes curves, 45° and 90° turns, junctions and gaps, and parks itself on the finish square.**

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-Arduino%20Sketch-00599C?logo=cplusplus&logoColor=white)
![Motor Driver](https://img.shields.io/badge/Driver-L298N-orange)
![Result](https://img.shields.io/badge/IEEE%20Fest%202026-Top%205%20of%2017-gold)
![License](https://img.shields.io/badge/License-MIT-green)

<img src="assets/lfr.jpeg" alt="Line Follower Robot" width="720">

</div>

---

## 🏆 Result

Built for the **IEEE Fest 2026 Line Follower Robot Competition at NUTECH**.

- **17 teams** entered, and roughly 90% of them were seniors.
- Our team of first-year students finished in the **top 5** and shared the stage with the four senior teams.
- Most robots in the field could not stay on the line at all.

---

## ✨ Features

| Capability | How it's handled |
|---|---|
| **Straight lines** | Speeds up after a smooth stretch with no corrections |
| **Gentle curves and 45° turns** | Inner wheel slowed or reversed slightly, outer wheel at base speed |
| **Sharp 90° corners** | Full pivot until the center sensor finds the line again |
| **Junctions and crosses** | Rolls straight through at reduced speed |
| **Lost line** | Remembers the last side it steered toward and searches that way |
| **Gaps in the line** | If it was centred before the line vanished, it keeps going straight |

---

## 🔧 Hardware

| Part | Notes |
|---|---|
| Arduino Uno | Main controller |
| L298N motor driver | Drives the left and right motor pairs |
| 4 DC gear motors (2 per side) | Skid-steer chassis |
| 3 × digital IR sensors | Left, center, right |
| Battery pack | Supply voltage matters: low voltage means weak motors and a dead side |

### Pin map

| Function | Arduino pin |
|---|---|
| Right motors PWM (`EN_A`) | `D5` |
| Left motors PWM (`EN_B`) | `D6` |
| Right motors direction (`IN_1`, `IN_2`) | `D2`, `D4` |
| Left motors direction (`IN_3`, `IN_4`) | `D7`, `D8` |
| Left sensor | `A0` |
| Center sensor | `A1` |
| Right sensor | `A2` |

---

## 🧠 How it works

The three sensors form a 3-bit pattern (`L C R`, where `1` = black line), and each pattern triggers a different behavior:

| Pattern | Meaning | Action |
|:---:|---|---|
| `010` | On the line | Drive straight |
| `110` / `011` | Gentle curve or 45° turn | Slow or reverse the inner wheel |
| `100` / `001` | Sharp corner | Pivot until the center sensor sees the line |
| `111` | Junction, cross, or finish square | Roll straight; stop if black lasts long enough |
| `101` | Odd pattern | Treat as straight |
| `000` | Line lost | Search toward the last side seen, or go straight if it was centred |

```mermaid
flowchart TD
    A[Read L, C, R sensors] --> B{Pattern}
    B -->|010| C[Straight]
    B -->|110 or 011| D[Gentle turn]
    B -->|100 or 001| E[Pivot toward line]
    B -->|111| F{All black longer than FINISH_MS and armed?}
    F -->|Yes| G[Brake and stop]
    F -->|No| H[Roll through junction]
    B -->|000| I{Last side known?}
    I -->|Yes| J[Pivot toward last side]
    I -->|No| K[Go straight over gap]
```

### Design decisions

- **Three sensors, not two.** With two sensors, "centred" and "line lost" look the same. The center sensor tells them apart.
- **Graduated steering.** Reversing a wheel for every small drift makes the robot oscillate off the line. Gentle patterns get gentle corrections, and only sharp ones get a full pivot.
- **Last-side memory.** The robot only remembers a side while it is off-center. Once it re-centres, the memory clears, so a gap in the line does not cause a spin.
- **Motor trim and stall guard.** `drive()` compensates for the weaker right side and lifts any non-zero PWM above the stall threshold.

---

## 📁 Project structure

```
.
├── assets/
│   └── lfr.jpeg
├── code.ino
└── README.md
```

---

## 📚 Lessons learned

1. **Test on the real hardware.** Two of the worst bugs were not in the code: a motor side that would not run because of low supply voltage, and a robot that stopped when picked up because the sensors read the empty air as black.
2. **Simple logic can win.** An if/else on two sensors could not take a curve. Reading three sensors as a pattern did.
3. **Change one thing at a time.** Several changes at once made it impossible to tell what had helped and what had broken things.
4. **Sensor placement matters as much as code.** Distance ahead of the axle, spacing, and height all change how early the robot sees a turn.

---

## 🗺️ Roadmap

- [ ] Analog sensor array with PID steering for higher speed
- [ ] Wheel encoders for speed control
- [ ] Better junction decisions (left-hand or right-hand rule)
- [ ] Custom PCB to replace the jumper wiring

---

## 👥 Team

- **[Zain Ul Abdin Khoso](https://github.com/zain-khoso/lfr)**, BS Electrical Engineering, NUTECH
- **[Haiqa Malik](https://github.com/haiqa-malik/lfr)**, BS Electrical Engineering, NUTECH

---

## 📄 License

Released under the [MIT License](LICENSE).
