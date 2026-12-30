# Mi — Android Native Test 1

Rama experimental: `android/test1-kotlin-cpp-jni`

Primera base Android verificable con Kotlin + C++17 + JNI. Esta rama todavía no integra código ni recursos de BT3.

## Requisitos
- Android Studio
- JDK 17
- Android SDK Platform 35
- Android NDK 27.0.12077973
- CMake 3.22.1

## Compilar
Abrir el repositorio en Android Studio, sincronizar Gradle y ejecutar la configuración `app`.
Desde terminal con el SDK configurado: `gradle :app:assembleDebug`.

## Prueba C++ independiente
Ejecutar `./verify_native.sh` en Linux/macOS con un compilador C++17.

## Alcance de esta prueba
- Núcleo C++17 y pruebas de suma/desbordamiento.
- Puente JNI con dos métodos.
- Actividad Android que presenta el resultado nativo.
- ABI declaradas: arm64-v8a, armeabi-v7a y x86_64.

## Pendiente de verificación
La compilación APK y la ejecución en un dispositivo deben probarse en un entorno Android SDK real. Vulkan, OpenGL ES y el motor BT3 no están implementados en esta prueba.
