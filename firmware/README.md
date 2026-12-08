# Firmware Marlin CNC — Creality Ender-3 V3 SE (Placa C13)

Este documento detalla la base y mejoras de firmware compatibles con **Ender 3 V3 SE — Camilabs.io** para la placa base **Creality C13** (`GD32F303RET6` / `STM32F103RET6_creality`, controlador USB **CH340**, drivers **TMC2208 UART**).

> **Compatibilidad:** El programa PC funciona tanto con el **firmware oficial stock de Creality (`V1.0.6+`)** como con las compilaciones comunitarias **Marlin `V1.1.0C_IA3` / `V1.1.0C_IA4`**. Solo la lectura en vivo de la celda de carga HX711 (`M8016`) requiere la compilación comunitaria.

---

## Base Upstream y Prerrequisito de Pantalla (microSD LCD)
- Basado en el firmware comunitario [`navaismo/Ender-3V3-SE`](https://github.com/navaismo/Ender-3V3-SE) (`V1.1.0C`, grilla 6×6) y el repositorio oficial [`CrealityOfficial/Ender-3V3-SE`](https://github.com/CrealityOfficial/Ender-3V3-SE) (`STM32F103RET6_creality`, Marlin `2.0.8.x`).
- **Importante — Firmware de la Pantalla (microSD trasera):** Requiere tener previamente instalado el firmware oficial de pantalla de Creality **`V1.0.6` o superior** (carpeta `TJC_SET` flasheada mediante una tarjeta **microSD** en la ranura trasera de la pantalla LCD). Si tu impresora ya está en `1.0.6` o superior, no hace falta volver a flashear la pantalla.
- Incluimos el paquete oficial de pantalla de Creality `V1.1.0` listo para descomprimir en [`TJC_SET_Screen_V1.1.0.zip`](TJC_SET_Screen_V1.1.0.zip) (contiene `TJC_SET/tjc.tft`).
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
1. **Pantalla LCD (solo si tu impresora es anterior a `V1.0.6`):** descomprime [`TJC_SET_Screen_V1.1.0.zip`](TJC_SET_Screen_V1.1.0.zip) y copia la carpeta `TJC_SET` completa (con `tjc.tft` adentro) en la raíz de una tarjeta **microSD** (FAT32, `4096 bytes`). Con la impresora apagada, insértala en la **ranura trasera de la pantalla**, enciéndela hasta que termine la actualización, apágala y retira la microSD.
2. **Placa base C13:** formatea una tarjeta **SD estándar** (recomendado **≤ 8 GB**) en **FAT32** con **tamaño de unidad de asignación de `4096 bytes`**.
3. Copia únicamente el archivo `.bin` en la raíz con un **nombre corto nuevo** (ej. `ia4fix.bin`, distinto al último flasheado).
4. Con la impresora apagada, inserta la SD en la **ranura principal de la impresora (no en la pantalla)** y enciéndela. Espera ~15–20 segundos hasta que arranque el menú.
5. Verifica en el programa (pestaña **Sensores**) que `M115` muestre la versión instalada (`Marlin V1.1.0C_IA4`) y ejecuta una nivelación nueva.
