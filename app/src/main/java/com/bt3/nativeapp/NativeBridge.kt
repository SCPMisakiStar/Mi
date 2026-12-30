package com.bt3.nativeapp

object NativeBridge {
    init { System.loadLibrary("bt3core") }
    external fun nativeStatus(): String
    external fun nativeAdd(a: Int, b: Int): Int
    external fun nativeDiagnostics(): String
}
