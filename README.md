# 🎵💡 Acoustic Mood Lamp — Tinkercad Simulation

A **simulation-friendly** version of the Acoustic Mood Lamp project.  
In this version, a **potentiometer** is used to simulate ambient sound level, and a **common cathode RGB LED** displays colors based on “mood” modes.

---

## 📌 Features
- **3 Modes** (toggle via button):
  1. **Calm Mode** — Warm amber/yellow tones that brighten with “loudness”.
  2. **Party Mode** — Vibrant RGB colors that react to low/mid/high sound “bands”.
  3. **Reading Mode** — Soft white light with slight brightness modulation.
- **Master Brightness Control** via second potentiometer.
- Fully functional in **Tinkercad’s online Arduino simulator**.

---

## 🛠 Components in Tinkercad
- Arduino Uno  
- Potentiometer (10kΩ) — simulates sound input  
- Common cathode RGB LED  
- 3 × 220Ω resistors (one for each R/G/B pin)  
- Push button (optional for mode switching)  
- Second potentiometer (optional for brightness control)  
- Breadboard & jumper wires

---

## 🔌 Circuit Connections

### 1️⃣ Potentiometer (Sound Simulation)
- **Middle pin (wiper)** → `A0`  
- **One side** → `5V`  
- **Other side** → `GND`

### 2️⃣ RGB LED (Common Cathode)
- **Common cathode** → `GND`  
- **Red pin** → `D9` via 220Ω  
- **Green pin** → `D10` via 220Ω  
- **Blue pin** → `D11` via 220Ω  

### 3️⃣ Mode Button (Optional)
- One leg → `D2`  
- Other leg → `GND`  
- Uses `INPUT_PULLUP` in code (no resistor needed)

### 4️⃣ Brightness Pot (Optional)
- **Middle pin** → `A1`  
- **One side** → `5V`  
- **Other side** → `GND`

---

## 💻 Code
Paste the simulation code from [`tinkercad_mood_lamp_RGB.ino`](./tinkercad_mood_lamp_RGB.ino) into Tinkercad’s **Code → Text** editor.

---

## ▶ Running the Simulation
1. Open Tinkercad and create a new **Circuits** project.
2. Add all components and wire as per diagram above.
3. Switch to **Code → Text** view and paste the `.ino` code.
4. Press **Start Simulation**.
5. Turn the potentiometer on `A0` to see LED color changes.
6. Press the mode button to cycle between modes.

---

## 🎨 Mode Behavior
| Mode        | Color Scheme | Reaction to "Sound" |
|-------------|--------------|---------------------|
| Calm        | Warm amber   | Brighter & warmer with higher input |
| Party       | Vibrant RGB  | RGB mapped to low/mid/high pseudo-bands |
| Reading     | Soft white   | Subtle brightness modulation |

---

## 📷 Screenshots
_Add screenshots of your Tinkercad circuit and running simulation here._

---

## 📜 License
This project is open-source under the MIT License.  
Feel free to use, modify, and share.

