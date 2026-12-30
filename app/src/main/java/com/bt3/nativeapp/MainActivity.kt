package com.bt3.nativeapp

import android.app.Activity
import android.os.Bundle
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout
import android.widget.TextView

class MainActivity : Activity() {
    private lateinit var status: TextView
    private lateinit var result: TextView
    private lateinit var diagnostics: TextView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val title = TextView(this).apply {
            text = "BT3 Android Native"
            textSize = 24f
            gravity = Gravity.CENTER
        }
        status = TextView(this).apply { textSize = 16f; gravity = Gravity.CENTER }
        result = TextView(this).apply { textSize = 18f; gravity = Gravity.CENTER }
        diagnostics = TextView(this).apply {
            textSize = 14f
            gravity = Gravity.CENTER
        }
        val retry = Button(this).apply {
            text = "Verificar motor nativo"
            setOnClickListener { verifyNative() }
        }
        val layout = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setPadding(28, 32, 28, 32)
            addView(title)
            addView(status)
            addView(result)
            addView(diagnostics)
            addView(retry)
        }
        setContentView(layout)
        verifyNative()
    }

    private fun verifyNative() {
        try {
            status.text = NativeBridge.nativeStatus()
            val sum = NativeBridge.nativeAdd(21, 21)
            result.text = if (sum == 42) "JNI OK · 21 + 21 = 42" else "Resultado inesperado: $sum"
            diagnostics.text = NativeBridge.nativeDiagnostics()
        } catch (error: UnsatisfiedLinkError) {
            status.text = "No se pudo cargar libbt3core.so"
            result.text = error.message ?: "Error JNI"
            diagnostics.text = ""
        } catch (error: RuntimeException) {
            status.text = "Error al ejecutar el motor nativo"
            result.text = error.message ?: "Error nativo"
            diagnostics.text = ""
        }
    }
}
