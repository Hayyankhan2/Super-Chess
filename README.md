# Super-Chess
OOP project made in C++, an advanced implementation of chess with additional features.

## 🕹️ Core Mechanics

### The Big Swap
* **Rooks** move exactly like Knights (L-shapes).
* **Knights** move exactly like Rooks (straight lines along ranks and files).

### 3x3 Explosions
* Whenever a piece captures an enemy piece, a massive explosion is triggered at the capture square.
* The captured piece **and** ALL pieces within a 3x3 grid centered around the capture zone are instantly destroyed.

## 🛡️ Immunities

* **Blast Immunity:** Pawns and Kings are **IMMUNE** to explosion.

