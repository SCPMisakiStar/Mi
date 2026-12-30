#include <jni.h>
#include <string>
#include "engine_core.hpp"
#include "engine_runtime.hpp"

extern "C" JNIEXPORT jstring JNICALL
Java_com_bt3_nativeapp_NativeBridge_nativeStatus(JNIEnv* env, jobject) {
    const std::string status = bt3::build_status();
    return env->NewStringUTF(status.c_str());
}

extern "C" JNIEXPORT jint JNICALL
Java_com_bt3_nativeapp_NativeBridge_nativeAdd(JNIEnv*, jobject, jint a, jint b) {
    return static_cast<jint>(bt3::safe_add(
        static_cast<std::int32_t>(a), static_cast<std::int32_t>(b)));
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_bt3_nativeapp_NativeBridge_nativeDiagnostics(JNIEnv* env, jobject) {
    const std::string diagnostics = bt3::runtime_diagnostics();
    return env->NewStringUTF(diagnostics.c_str());
}
