#include <jni.h>
#include <string>
#include <android/bitmap.h>
#include <turbojpeg.h>
#include <android/log.h>

#define LOG_TAG "JPEG"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

struct JpegConfig {
    int quality;
    TJPF pixel_format;
    TJSAMP subsampling;
    int flags;
};

JpegConfig GetOptimizedConfig(int quality, bool optimize_for_size) {
    JpegConfig config;
    config.quality = quality;
    config.pixel_format = TJPF_RGBA;

    if (optimize_for_size) {
        config.subsampling = TJSAMP_420;
        config.flags = TJFLAG_FASTDCT | TJFLAG_ACCURATEDCT;
    } else {
        config.subsampling = TJSAMP_444;
        config.flags = TJFLAG_ACCURATEDCT;
    }
    return config;
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_ihuntto_libjpeg_1turbo_JPEG_00024Companion_save(JNIEnv *env,
                                                         jobject thiz,
                                                         jobject bitmap,
                                                         jint quality,
                                                         jstring jfilepath,
                                                         jboolean optimize_for_size) {

    const char *filepath = env->GetStringUTFChars(jfilepath, nullptr);
    if (filepath == nullptr) {
        LOGE("Invalid filepath");
        return JNI_FALSE;
    }

    AndroidBitmapInfo bitmap_info;
    if (AndroidBitmap_getInfo(env, bitmap, &bitmap_info) != ANDROID_BITMAP_RESULT_SUCCESS) {
        env->ReleaseStringUTFChars(jfilepath, filepath);
        LOGE("Failed to get bitmap info");
        return JNI_FALSE;
    }

    if (bitmap_info.format != ANDROID_BITMAP_FORMAT_RGBA_8888) {
        env->ReleaseStringUTFChars(jfilepath, filepath);
        return JNI_FALSE;
    }
    TJPF pixel_format = TJPF_RGBA;

    void *pixels;
    if (AndroidBitmap_lockPixels(env, bitmap, &pixels) != ANDROID_BITMAP_RESULT_SUCCESS) {
        env->ReleaseStringUTFChars(jfilepath, filepath);
        LOGE("Failed to lock bitmap pixels");
        return JNI_FALSE;
    }

    tjhandle jpeg_compressor = tjInitCompress();
    if (!jpeg_compressor) {
        AndroidBitmap_unlockPixels(env, bitmap);
        env->ReleaseStringUTFChars(jfilepath, filepath);
        LOGE("Failed to initialize JPEG compressor");
        return JNI_FALSE;
    }

    unsigned char *jpeg_buf = nullptr;
    unsigned long jpeg_size = 0;
    TJSAMP subsampling = TJSAMP_444;
    int flags = TJFLAG_ACCURATEDCT | TJFLAG_NOREALLOC;
    if (optimize_for_size) {
        subsampling = TJSAMP_420;
        flags = TJFLAG_FASTDCT | TJFLAG_NOREALLOC;
    }
    int result = tjCompress2(jpeg_compressor,
                             (unsigned char *) pixels,
                             bitmap_info.width,
                             0,
                             bitmap_info.height,
                             pixel_format,
                             &jpeg_buf,
                             &jpeg_size,
                             subsampling,
                             quality,
                             flags);

    AndroidBitmap_unlockPixels(env, bitmap);

    if (result != 0) {
        tjDestroy(jpeg_compressor);
        env->ReleaseStringUTFChars(jfilepath, filepath);
        return JNI_FALSE;
    }

    FILE *file = fopen(filepath, "wb");
    if (file) {
        fwrite(jpeg_buf, 1, jpeg_size, file);
        fclose(file);
    }

    tjFree(jpeg_buf);
    tjDestroy(jpeg_compressor);
    env->ReleaseStringUTFChars(jfilepath, filepath);
    return JNI_TRUE;
}