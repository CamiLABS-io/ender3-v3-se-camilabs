# Ender 3 V3 SE — Camilabs.io

> **English version:** [README.md](README.md)  
> **Licencia:** **Freeware 100% gratuito** apoyado por la comunidad de GitHub para el desarrollo de la **Creality Ender-3 V3 SE**. **PROHIBIDA SU VENTA** — *Para la gente y por la gente.* Ver [LICENSE](LICENSE).

Centro de control nativo de escritorio (C++17 / Win32 puro, ~970 KB portable sin dependencias) pensado como un **controlador mini-CNC industrial en vivo** para la impresora 3D **Creality Ender-3 V3 SE**.

### Video Demo en YouTube

[![Ver demo en YouTube — Ender 3 V3 SE Camilabs.io](assets/youtube_thumbnail.jpg)](https://youtu.be/k0t_jYBsI0E)

Ver demostración completa en YouTube: https://youtu.be/k0t_jYBsI0E

### Descarga Directa (Windows 10/11 64-bit)
- **Programa portable en ZIP (descarga directa en 1 clic):** [Descargar Ender3_Control_Center_Win64.zip](https://github.com/CamiLABS-io/ender3-v3-se-camilabs/raw/main/assets/Ender3_Control_Center_Win64.zip) (descomprimir y ejecutar `Ender3_Control_Center.exe`)
- **Todos los archivos (programa, firmware `ia4fix.bin` y pantalla `TJC_SET`):** sección [**Releases**](https://github.com/CamiLABS-io/ender3-v3-se-camilabs/releases)

---

## 1. Hardware y Plataforma Soportada

### Impresora 3D / Hardware Compatible
| Componente | Especificación exacta |
|---|---|
| **Impresora** | Creality **Ender-3 V3 SE** |
| **Placa Base (Mainboard)** | **Creality C13** (MCU `GD32F303RET6` / compatible `STM32F103RET6_creality`) |
| **Controlador USB-Serial** | **WCH CH340** (`115200 baudios` por defecto; configurable a `57600` / `115200` / `250000`) |
| **Drivers de Motores** | **TMC2208 por UART** (soporta ajuste en vivo de corriente `M906`, StealthChop/SpreadCycle `M569` y umbral híbrido `M913`) |
| **Sensores** | Sonda inductiva/mecánica **CR-Touch** + celda de carga **HX711** + finales de carrera `X/Y` + sensor de filamento |
| **Firmware Compatible** | Marlin 2.0.8 Creality stock (`V1.0.6+`) y firmware comunitario **Marlin `V1.1.0C_IA3` / `V1.1.0C_IA4`** (ver [firmware/README.md](firmware/README.md)) |

### Plataforma de Ejecución (PC)
- **Sistema Operativo:** **Windows 10 / Windows 11 (64 bits, x64)** *(Win32 nativo; no corre de forma nativa en macOS/Linux)*.
- **RAM / CPU:** Ultra ligero (< 15 MB de RAM en reposo, sin Electron, sin navegador embebido, sin .NET ni Python).
- **Dependencias en otro PC:**
  - **NO requiere instalar Visual C++ Redistributable (`vc_redist.x64.exe`)** porque el ejecutable se compila con enlace estático **`/MT`** (todo va dentro de un único `Ender3_Control_Center.exe` portable).
  - **SÍ requiere el driver USB-Serial CH340** para que Windows reconozca la placa **C13** como puerto `COM` (ejemplo: `COM3`, `COM6`).
    - Descarga oficial WCH CH340: `https://www.wch-ic.com/downloads/CH341SER_EXE.html`
    - *Importante:* usa un **cable USB-C de datos** (los cables solo de carga de celular no conectan el puerto serial).

---

## 2. ¿Es necesario instalar el firmware `ia4fix.bin` (`V1.1.0C_IA4`)?

> **IMPORTANTE — RECOMENDADO INSTALAR EL FIRMWARE COMUNITARIO (`ia4fix.bin`):**  
> Aunque el programa conecta y funciona de forma básica con el firmware de fábrica de Creality, **para desbloquear el 100% de las funciones del programa es necesario instalar el firmware modificado `V1.1.0C_IA4` (`ia4fix.bin`)** (disponible en la sección **Releases** de este repositorio y documentado en [firmware/README.md](firmware/README.md)).

| Función del Programa | Firmware Stock Creality | Firmware Comunitario `V1.1.0C_IA4` (`ia4fix.bin`) |
|---|---|---|
| Control manual (Jog), temperaturas, imprimir desde SD, planos 2D, malla 6×6 en vivo (`G30`) | ✅ Sí | ✅ Sí |
| **Monitor en vivo del sensor de presión HX711 (`M8016`) + bloqueo automático de seguridad Auto Z-Offset** | ❌ No disponible | ✅ **Sí (requiere `ia4fix.bin`)** |
| **Nombres largos reales de archivos SD (`M33`) y parada rápida (`EMERGENCY_PARSER`)** | ⚠️ Limitado según versión | ✅ **Sí (incluido)** |
| **Precisión CR-Touch mejorada (`EXTRA_PROBING 1`), `JUNCTION_DEVIATION_MM 0.04` y correcciones de `AutoOffset`** | ❌ No | ✅ **Sí (incluido)** |
| **Todos los ajustes CNC en vivo (TMC2208 `M906/M569/M913`, Input Shaping `M593`, Linear Advance `M900`, Skew `M852`, `M48`)** | ⚠️ Parcial según versión | ✅ **100% verificado** |

### Cómo instalar el firmware `ia4fix.bin` (Solo Placa C13 — Ender-3 V3 SE)
> **Requisito previo de pantalla (microSD trasera del LCD):**  
> Antes de instalar `ia4fix.bin`, la pantalla de tu Ender-3 V3 SE debe estar en el **firmware oficial de Creality `V1.0.6` o superior** (carpeta `TJC_SET` instalada mediante una tarjeta **microSD** en la ranura trasera de la pantalla). Si tu impresora **ya tiene `1.0.6` o superior**, no necesitas tocar la pantalla y puedes pasar directo al paso 3.  
> El archivo de pantalla oficial de Creality (`V1.1.0`, `TJC_SET/tjc.tft`) viene incluido en **Releases** y en [`firmware/TJC_SET_Screen_V1.1.0.zip`](firmware/TJC_SET_Screen_V1.1.0.zip).

1. Verifica que tu impresora sea **Creality Ender-3 V3 SE con placa base C13** (`GD32F303RET6` / `STM32F103RET6`).
2. **Solo si tu pantalla es anterior a `1.0.6`:** descomprime **`TJC_SET_Screen_V1.1.0.zip`** y copia la carpeta **`TJC_SET`** completa (con `tjc.tft` adentro) en la raíz de una **microSD** (FAT32, `4096 bytes`). Apaga la impresora, inserta la microSD en la **ranura trasera de la pantalla**, enciéndela hasta que termine de actualizar, apágala y retira la microSD.
3. Formatea una tarjeta **SD estándar** (**≤ 8 GB**) en **FAT32** con **tamaño de unidad de asignación `4096 bytes`**.
4. Copia **`ia4fix.bin`** (descargado desde **Releases**) en la raíz de la tarjeta SD.
5. Con la impresora **apagada**, inserta la SD en la **ranura principal de la impresora (NO en la pantalla)** y enciéndela. Espera **15–20 segundos** hasta que cargue el menú.
6. Conecta por USB-C, abre la pestaña **Sensores** y verifica que aparezca **`Marlin V1.1.0C_IA4`** y la lectura en vivo del **HX711**.

*(Basado en el firmware comunitario `navaismo/Ender-3V3-SE` `V1.1.0C` y `CrealityOfficial/Ender-3V3-SE`.)*

---

## 3. Características Principales

### Panel Principal (5 Secciones + Barra Superior)
1. **Preparar:** Control manual de ejes (Jog XY/Z/Home), 4 botones de precalentamiento **100% editables** (nombre, boquilla, cama, ventilador), extrusión/retracción con protección contra extrusión en frío y botón **Cambio / Limpieza** (posición de servicio).
2. **Control:** Velocidad (`M220`), Flujo (`M221`), Babystep / Z-Offset (`M290`/`M851`) con **2 perfiles guardados** (ej. PLA 60°C y ABS 95°C), Linear Advance (`M900`), Input Shaping (`M593`), PID Autotune (`M303`) y gestión EEPROM (`M500`/`M501`/`M502`).
3. **Nivelación 6×6 Interactiva:**
   - **Nivelación en vivo punto por punto (`G30` + `M421`):** pinta cada cuadro al instante con la **paleta oficial de Creality** (Verde `≤0.50`, Azul `≤1.00`, Amarillo `≤2.00`, Rojo `>2.00 mm`) y permite **detener en 1 clic sin cuelgues `echo:busy: processing`** conservando la malla anterior.
   - **Ajuste manual seguro por clic:** toca cualquier cuadro para mover la boquilla ahí y ajustar solo con botones de paso acotados (`±0.01 / ±0.05 mm`).
   - **Guardia de seguridad HX711:** bloquea automáticamente *Auto Z-Offset* si la celda de carga está saturada (`8388607`) para evitar colisiones de boquilla.
4. **Sensores:** Lectura en vivo de posición XYZ/E, contadores de pasos, finales de carrera (`M119`), celda de carga **HX711** (`M8016` en firmware comunitario) y versión de firmware (`M115`).
5. **Imprimir y Planos 2D en Vivo:**
   - Lista de archivos SD con **nombres largos reales (`M33`)**, subida USB acelerada por ventana deslizante (`M28` pipelined) sin alterar ningún comando G-code y arranque automático (`M23` + `M24`).
   - **Dos planos cartesianos 2D en tiempo real:** *Vista de Frente (X–Z)* con zoom (`5 / 10 / 15 / 22 cm`) y *Vista desde Arriba (X–Y)* sincronizados por **altura Z real + XY** con trazo azul nítido para la capa activa sobre la silueta gris de capas anteriores, más consola G-code en vivo.
   - **Bloqueo estricto de seguridad:** durante impresión o subida bloquea movimientos/consola y deja solo ajustes seguros en vivo + Pausar/Reanudar/Detener.
   - **Alertas sonoras diferenciadas** (fin de impresión, fin de subida/nivelación, pausa/detener, caída térmica o desconexión USB) + ETA con hora real de finalización.

### Ventana de Configuración Completa (Icono de Engranaje — 13 Pestañas Ordenadas)
Todo es configurable (nada queda fijo), guardado en `%LOCALAPPDATA%\Ender3ControlCenter\config.ini`:
- **Pestañas 1–5 (Programa PC):**
  1. **General, Idioma y Escalas:** **Español (por defecto) / English**, **Celsius (°C) / Fahrenheit (°F)**, **mm·cm / Pulgadas (in)**, frecuencias de polling (reposo / imprimiendo / sensores), baudrate, autoconexión, consola y topes de seguridad.
  2. **Preparar y Temperaturas:** edición total de los 4 botones de precalentamiento, velocidades Jog XY/Z/E, pasos de extrusión, coordenadas de servicio y nombres de perfiles Z-Offset.
  3. **Colores y Apariencia:** selector de color nativo para la malla 6×6 (con restauración a paleta oficial Creality), visor 2D (fondo, capas previas, capa activa, boquilla, grosor) y resaltado de botones.
  4. **Nivelación y Cama:** volumen físico `X/Y/Z`, umbrales de color, límites seguros Z, pasos fino/grueso, alturas de viaje/retiro y márgenes `G30`.
  5. **Sensores y Alertas:** diagnóstico rápido en vivo de todos los sensores, umbrales HX711, activación/prueba de sonidos y alerta térmica.
- **Pestañas 6–12 (Parámetros CNC en Vivo del Firmware Marlin — lectura real `M503` + RAM + EEPROM `M500`):**
  6. **Cinemática CNC** (`M92` pasos/mm, `M203` vel. máx, `M201` acel. máx).
  7. **Planificador** (`M204` aceleraciones, `M205` Junction Deviation, tiempo mínimo segmento, E-Jerk).
  8. **Dinámica** (`M593` Input Shaping X/Y, `M900` Linear Advance, `M200` volumétrica).
  9. **Drivers TMC2208 UART** (`M906` corriente mA, `M569` StealthChop/SpreadCycle, `M913` umbral híbrido).
  10. **Térmica y PID** (`M301` boquilla, `M304` cama, `M303` Autotune, `M145` perfiles LCD).
  11. **Sonda, Geometría y Metrología** (`M851` offset sonda, `M206` home offset, `M420` Fade Height, `M852` Skew XY/XZ/YZ, `M48` test repetibilidad CR-Touch).
  12. **Seguridad y EEPROM** (`M211` soft endstops, `M302` extrusión en frío, `M412` filamento, `M413` PLR, `M603` carga/descarga M600, `M85`, `M113`, `M500/501/502`).
- **Pestaña 13:** **Acerca de y Licencia** (`Camilabs.io`, comunidad GitHub y prohibición de venta).

---

## 4. Requerimientos para Compilar en Otro Computador (100% Replicable)

Cualquier persona puede clonar este repositorio y compilar el ejecutable portable en Windows usando **Visual Studio Code**, **Visual Studio**, **CMake** o **MinGW-w64**.

### Opción A — Recomendada (Visual Studio Code + Build Tools for Visual Studio)
1. Instalar **Git para Windows:** `https://git-scm.com/download/win`
2. Instalar **Visual Studio Code:** `https://code.visualstudio.com/`
3. Instalar el compilador oficial gratuito **Build Tools for Visual Studio** (o **Visual Studio Community 2022 / 2026**):
   - Descarga: `https://visualstudio.microsoft.com/downloads/` (sección *Tools for Visual Studio → Build Tools*).
   - En el instalador marcar la carga de trabajo: **`Desarrollo para el escritorio con C++` (`Desktop development with C++`)** (incluye `MSVC x64`, `Windows 10/11 SDK` y `rc.exe`).
4. Abrir esta carpeta en **Visual Studio Code** y presionar **`Ctrl + Shift + B`** (ejecuta automáticamente `build.bat` usando `.vscode/tasks.json`).
5. El ejecutable portable listo para usar quedará en:
   ```text
   build\Ender3_Control_Center.exe
   ```

### Opción B — Un Clic desde Windows (sin abrir IDE)
Hacer doble clic en **`build.bat`** (o ejecutarlo en PowerShell/CMD). Detecta automáticamente Visual Studio 2026 / 2022 / 2019 / Build Tools mediante `vswhere.exe` (o `g++` de MinGW-w64 si está en el `PATH`).

### Opción C — Compilar con CMake (MSVC o MinGW-w64)
```powershell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

## 5. Estructura del Repositorio

```text
ender3-v3-se-camilabs/
├── src/
│   ├── main.cpp              # Aplicación Win32 C++17 principal (Serial, 2D, Malla 6x6, M28)
│   ├── app_config.h          # Configuración persistente (config.ini), escalas, ES/EN y parser M503
│   ├── settings_dialog.h     # Ventana emergente de 13 pestañas CNC + icono vectorial engranaje
│   ├── app.rc                # Recursos Windows (icono embebido y metadatos)
│   └── control3d.ico         # Icono del ejecutable
├── firmware/
│   └── README.md             # Documentación técnica del firmware Marlin C13 (V1.1.0C_IA4)
├── .vscode/
│   ├── tasks.json            # Compilación en 1 paso con Ctrl+Shift+B en VS Code
│   ├── launch.json           # Ejecutar / depurar desde VS Code (F5)
│   ├── c_cpp_properties.json # Configuración IntelliSense C++17 Win32
│   └── extensions.json       # Extensiones recomendadas para VS Code
├── build.bat                 # Script de compilación portable en 1 clic (MSVC / MinGW)
├── CMakeLists.txt            # Proyecto CMake estándar replicable
├── LEEME.md                  # Esta documentación completa en Español
├── README.md                 # Documentación completa en Inglés
├── CONTRIBUTING.md           # Guía para contribuir en GitHub
├── LICENSE                   # Licencia comunitaria Freeware (Prohibida su venta)
└── .gitignore                # Archivos ignorados por Git
```

---

## 6. Licencia y Espíritu Comunitario

**Ender 3 V3 SE — Camilabs.io** es **Freeware 100% gratuito**, impulsado por **Camilabs.io** y apoyado por la comunidad de GitHub y el mundo, ¡Gracias Camilo Vilches Infante!.  
- **Prohibida su venta, reventa o comercialización.** 
- **Software para la gente y por la gente.** Consulta todos los términos en [LICENSE](LICENSE).
