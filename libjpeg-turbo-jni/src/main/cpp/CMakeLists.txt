cmake_minimum_required(VERSION 3.22.1)

project("jpeg-turbo-jni")

add_library(jpeg SHARED IMPORTED)
set_target_properties(jpeg PROPERTIES
        IMPORTED_LOCATION
        ${CMAKE_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}/libjpeg.so
)

add_library(turbojpeg SHARED IMPORTED)
set_target_properties(turbojpeg PROPERTIES
        IMPORTED_LOCATION
        ${CMAKE_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}/libturbojpeg.so
)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../../../libjpeg-turbo/src)

add_library(${CMAKE_PROJECT_NAME} SHARED
        libjpeg_turbo.cpp)

target_link_libraries(${CMAKE_PROJECT_NAME}
        android
        jnigraphics
        jpeg
        turbojpeg
        log)