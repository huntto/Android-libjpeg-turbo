package com.ihuntto.libjpeg_turbo

import android.graphics.Bitmap
import android.graphics.Color
import android.os.Bundle
import androidx.appcompat.app.AppCompatActivity
import androidx.core.graphics.createBitmap
import androidx.core.graphics.set
import com.ihuntto.libjpeg_turbo.databinding.ActivityMainBinding
import kotlinx.coroutines.DelicateCoroutinesApi
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.GlobalScope
import kotlinx.coroutines.launch
import kotlinx.coroutines.withContext
import java.io.BufferedOutputStream
import java.io.File
import java.io.FileOutputStream
import java.io.IOException
import kotlin.random.Random

class MainActivity : AppCompatActivity() {
    private lateinit var binding: ActivityMainBinding

    @OptIn(DelicateCoroutinesApi::class)
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        binding.testBtn.setOnClickListener {
            binding.testTips.setText(R.string.testing)
            binding.testBtn.isEnabled = false
            GlobalScope.launch(Dispatchers.IO) {
                var time = System.currentTimeMillis()
                val bitmap = createColorNoiseBitmap(binding.root.width, binding.root.height)
                val sb = StringBuilder()
                sb.append("create bitmap used ${System.currentTimeMillis() - time}ms\n")
                time = System.currentTimeMillis()
                externalCacheDir?.absolutePath?.let { cacheDir ->
                    try {
                        BufferedOutputStream(FileOutputStream(cacheDir + File.separatorChar + "noise_bitmap_compress.jpeg")).use {
                            bitmap.compress(Bitmap.CompressFormat.JPEG, 100, it)
                        }
                        sb.append("bitmap compress used ${System.currentTimeMillis() - time}ms\n")
                        time = System.currentTimeMillis()
                        JPEG.save(bitmap, 100, cacheDir + File.separatorChar + "noise_jpeg_turbo.jpeg", false)
                        sb.append("libjpeg-turbo save used ${System.currentTimeMillis() - time}ms\n")
                    } catch (e: IOException) {
                        e.printStackTrace()
                    }
                }
                withContext(Dispatchers.Main) {
                    binding.testTips.text = sb.toString()
                    binding.testBtn.isEnabled = true
                }
            }
        }


    }

    fun createColorNoiseBitmap(width: Int, height: Int): Bitmap {
        val bitmap = createBitmap(width, height)
        val random = Random(System.currentTimeMillis())

        for (x in 0 until width) {
            for (y in 0 until height) {
                val r = random.nextInt(256)
                val g = random.nextInt(256)
                val b = random.nextInt(256)
                val color = Color.argb(255, r, g, b)
                bitmap[x, y] = color
            }
        }

        return bitmap
    }
}