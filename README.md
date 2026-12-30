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
