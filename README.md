# stm32-bare-metal_LED_blink

Bare-metal STM32F411CE LED blink using direct register manipulation (no HAL, no CMSIS).

## Target Hardware
- **MCU / Board**: `STM32F411CE` ("Black Pill")
- **Pin used by `Src/main.c`**:
  - `PC13`: configured as general-purpose digital output. Note: `Src/main.c` comments indicate `PC13` is active-low (`PC13 HIGH (LED off)`, `PC13 LOW (LED on)`), which matches the onboard LED wiring on the common Black Pill board (check your own board's schematic).

## Register Configuration (`Src/main.c`)
| Register | Address | What `main.c` Does |
| :--- | :--- | :--- |
| `RCC_AHB1ENR` | `0x40023800 + 0x30` | Sets bit `2` (`GPIOCEN`) to enable the `GPIOC` peripheral clock. |
| `GPIOC_MODER` | `0x40020800 + 0x00` | Clears bits `[27:26]` and sets bit `26` (`01`) to configure `PC13` as a general-purpose output. |
| `GPIOC_ODR` | `0x40020800 + 0x14` | Sets bit `13` (`ODR13 = 1`) and clears bit `13` (`ODR13 = 0`) alternately in `while (1)` with a busy-wait `delay(500000)` between transitions. |

## Expected Behavior
- After enabling the `GPIOC` clock and configuring `PC13` as an output, `main.c` loops indefinitely, driving `PC13` HIGH (`LED off` per source comments), waiting `500000` loop iterations, then driving `PC13` LOW (`LED on` per source comments) and waiting `500000` loop iterations.
- On the common Black Pill board (check your own board's schematic), this blinks the onboard `PC13` LED continuously.

## Build & Flash with STM32CubeIDE
1. Open **STM32CubeIDE**.
2. Go to **File → Open Projects from File System...** (or **Import → Existing Projects into Workspace**), select this repository directory, and click **Finish**.
3. Click **Project → Build Project** (builds the `Debug` configuration).
4. Connect your ST-Link programmer to the board and click **Run → Debug** (or **Run → Run**) to flash `Debug/blink_led.elf`.
