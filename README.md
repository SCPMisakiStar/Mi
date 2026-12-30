# Mi — BT3 Android Native Prototype

Rama experimental: `android/test1-kotlin-cpp-jni`.

Prototipo independiente Android con Kotlin, JNI y C++17. No contiene código fuente, modelos ni recursos extraídos de BT3.

## Implementado
- Núcleo C++ con suma entera comprobada contra desbordamiento.
- SceneGraph jerárquico con nodos y traslación local/mundial.
- ResourceCatalog con identificadores estables y validación de rutas relativas (rechaza rutas absolutas, traversal y duplicados).
- Puente JNI para estado, operación de prueba y diagnóstico del runtime.
- Pantalla Android que muestra el resultado de las llamadas nativas.
- ABI configuradas en Gradle: arm64-v8a, armeabi-v7a y x86_64.

## Pruebas nativas
Ejecutar `sh verify_native.sh` con un compilador C++17. El script compila y ejecuta las pruebas del núcleo y del runtime.

## Compilación Android
Requisitos: JDK 17, Android SDK Platform 35, NDK 27.0.12077973 y CMake 3.22.1. Abrir en Android Studio o ejecutar `gradle :app:assembleDebug` con SDK configurado.

## Límites actuales
Este prototipo todavía no implementa renderizador Vulkan/OpenGL ES, importadores de formatos BT3, sistema de animación, física ni emulación del motor original. La suma de posiciones de SceneGraph es una jerarquía de traslación; no es todavía una transformación matricial completa (rotación/escala). La compilación APK y la ejecución en dispositivo requieren CI o un entorno Android SDK.

## PS2 ISO metadata inspection (PAL-oriented)

The repository includes a bounded ISO-9660 metadata reader and a host-side CLI:
```sh
c++ -std=c++17 -Wall -Wextra -Werror -pedantic -Iengine/include \
  engine/src/iso9660_reader.cpp tools/iso_inspector.cpp -o bt3_iso_inspector
./bt3_iso_inspector /path/to/your-own-BT3-PAL.iso
```
It reports the volume identifier, sector count, root-directory entries and a **serial-prefix hint** (SLES/SCES is consistent with PAL; it is not definitive proof of video mode). It does not extract, redistribute, patch or upload game data. Keep your disc image local and use a legally obtained image.

The parser currently supports standard 2048-byte-sector ISO-9660 primary volume descriptors and root directory records. It does not yet parse UDF, Joliet names, multi-extent files, subdirectories recursively, or PlayStation 2-specific partition/container variants. A real image has not been inspected in this repository because no ISO bytes are available to this workspace.
