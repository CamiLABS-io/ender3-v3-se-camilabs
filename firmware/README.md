# Firmware Marlin CNC — Creality Ender-3 V3 SE (Placa C13)

Este documento detalla la base y mejoras de firmware compatibles con **Ender 3 V3 SE — Camilabs.io** para la placa base **Creality C13** (`GD32F303RET6` / `STM32F103RET6_creality`, controlador USB **CH340**, drivers **TMC2208 UART**).

> **Compatibilidad:** El programa PC funciona tanto con el **firmware oficial stock de Creality (`V1.0.6+`)** como con las compilaciones comunitarias **Marlin `V1.1.0C_IA3` / `V1.1.0C_IA4`**. Solo la lectura en vivo de la celda de carga HX711 (`M8016`) requiere la compilación comunitaria.

---

## Base Upstream
- Repositorio oficial Creality Marlin Ender-3 V3 SE: `CrealityOfficial/Ender-3V3-SE` (`STM32F103RET6_creality`, Marlin `2.0.8.x`).
- Compilación mediante **PlatformIO** (extensión de Visual Studio Code) con entorno `STM32F103RET6_creality`.

---

## Modificaciones del Firmware Comunitario (`V1.1.0C_IA4`)

| Área | Archivo Marlin | Cambio aplicado | Propósito |
|---|---|---|---|
| **Lectura HX711** | `Marlin/src/gcode/gcode.cpp` + `HX711` | Comando personalizado **`M8016`** | Devuelve lectura cruda del sensor de carga (`HX711: <raw>`) para monitoreo en vivo y detección de saturación (`8388607`). |
| **Precisión Sonda** | `Marlin/Configuration.h` | `#define EXTRA_PROBING 1` | Realiza toque adicional CR-Touch descartando valores atípicos. |
| **Planificador** | `Marlin/Configuration.h` | `#define JUNCTION_DEVIATION_MM 0.04` y `S_CURVE_ACCELERATION` desactivado | Esquinas más limpias, menor vibración y compatibilidad estable con Linear Advance. |
| **Auto Z-Offset** | `Marlin/src/feature/AutoOffset.cpp` | Correcciones de estabilidad y lectura segura | Evita fallos en rutina automática cuando el HX711 opera normalmente. |
| **Comandos de Host** | `Marlin/Configuration_adv.h` | `EMERGENCY_PARSER`, `LONG_FILENAME_HOST_SUPPORT` (`M33`), `M114_REALTIME` | Parada de emergencia rápida y lectura de nombres largos reales en la SD. |
| **Versión** | `Marlin/src/inc/Version.h` | `SHORT_BUILD_VERSION "V1.1.0C_IA4"` | Identificación clara en `M115`. |

> **Nota técnica importante sobre `M114 R` + Input Shaping:**  
> En el port de Marlin 2.0.8 de Creality con `INPUT_SHAPING_X` / `INPUT_SHAPING_Y` activos, los contadores `Stepper::count_position` acumulan deriva en XY durante impresiones largas. Por ello, **Ender 3 V3 SE — Camilabs.io** utiliza siempre `M114` estándar (posición lógica exacta sin deriva) para el visor 2D en vivo.

---

## M-Codes CNC Soportados en Vivo (Pestañas 6–12 de Ajustes)
- **Cinemática:** `M92` (pasos/mm), `M203` (vel. máx), `M201` (acel. máx)
- **Planificador:** `M204` (acel. impresión/retracción/travel), `M205` (Junction Deviation `J`, `B`, `S`, `T`, `E`)
- **Dinámica:** `M593` (Input Shaping X/Y), `M900` (Linear Advance K), `M200` (volumétrica)
- **TMC2208 UART:** `M906` (corriente RMS mA), `M569` (StealthChop/SpreadCycle), `M913` (umbral híbrido)
- **Térmica:** `M301` (PID boquilla), `M304` (PID cama), `M303` (Autotune), `M145` (perfiles LCD)
- **Geometría / Metrología:** `M851` (offset CR-Touch), `M206` (home offset), `M420` (malla/fade), `M421` (edición malla), `G30` (sondeo puntual), `M852` (Skew XY/XZ/YZ), `M48` (repetibilidad CR-Touch)
- **Seguridad / EEPROM:** `M211`, `M302`, `M412`, `M413`, `M603`, `M85`, `M113`, `M500`, `M501`, `M502`, `M503`

---

## Cómo Flashear un `.bin` en la Ender-3 V3 SE (Placa C13)
1. Formatea una tarjeta SD (recomendado **≤ 8 GB**) en **FAT32** con **tamaño de unidad de asignación de `4096 bytes`**.
2. Copia únicamente el archivo `.bin` en la raíz con un **nombre corto nuevo** (ej. `ia4fix.bin`, distinto al último flasheado).
3. Con la impresora apagada, inserta la SD y enciéndela. Espera ~15–20 segundos hasta que arranque el menú.
4. Verifica en el programa (pestaña **Sensores**) que `M115` muestre la versión instalada y ejecuta **`M502`** + **`M500`** si cambiaste de rama de firmware.
