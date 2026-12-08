# Contribuir / Contributing — Camilabs.io

¡Gracias por ayudar a la comunidad de la **Creality Ender-3 V3 SE**!  
Thank you for supporting the **Creality Ender-3 V3 SE** open community!

## Reglas del Proyecto / Project Rules
1. **Freeware 100% gratuito (No comercial):** Toda contribución se publica bajo la [LICENSE](LICENSE) comunitaria (*prohibida su venta — para la gente y por la gente*).
2. **Cero dependencias pesadas:** Mantener la aplicación en **C++17 Win32 nativo** compilable en un solo `.exe` portable (`/MT` en MSVC o `-static` en MinGW-w64).
3. **Seguridad CNC primero:** Nunca exponer movimientos peligrosos sin confirmación o acotamiento durante impresiones activas o cuando el sensor HX711 esté saturado.
4. **Bilingüe ES / EN:** Todo nuevo texto visible debe incluir traducción Español (defecto) e Inglés mediante `tr(L"...", L"...")` o el diccionario en `translateWindowChildren`.

## Flujo de Trabajo / Workflow
```bash
git clone https://github.com/CamiLABS-io/ender3-v3-se-camilabs.git
cd ender3-v3-se-camilabs
build.bat
```
1. Crea una rama descriptiva: `git checkout -b feat/mi-mejora`
2. Compila sin advertencias con `build.bat` (`/W3`) y prueba en hardware real cuando involucre G-code/Marlin.
3. Abre un **Pull Request** describiendo claramente qué resuelve o mejora tu cambio.
