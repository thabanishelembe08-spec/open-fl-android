#include "AudioEngine.h"
#include <jni.h>
#include <memory>

namespace { std::unique_ptr<AudioEngine> engine; }

extern "C" JNIEXPORT jboolean JNICALL
Java_dev_openfl_daw_MainActivity_nativeStart(JNIEnv*, jobject) {
    if (!engine) engine = std::make_unique<AudioEngine>();
    return engine->start() ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_dev_openfl_daw_MainActivity_nativeStop(JNIEnv*, jobject) {
    if (engine) engine->shutdown();
}
