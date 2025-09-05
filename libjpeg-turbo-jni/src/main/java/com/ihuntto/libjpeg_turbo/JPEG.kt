package com.ihuntto.libjpeg_turbo

import android.graphics.Bitmap

class JPEG {
    companion object {
        init {
            System.loadLibrary("jpeg-turbo-jni")
        }

        external fun save(
            bitmap: Bitmap,
            quality: Int,
            filepath: String,
            optimizeForSize: Boolean = true
        ): Boolean
    }
}