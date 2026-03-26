#ifndef LWJGL_GL_LIBRARY_H
#define LWJGL_GL_LIBRARY_H
#include <jni.h>
#include <mpv/client.h>
#include <mpv/render.h>
#include <mpv/render_gl.h>
#include <GL/gl.h>
#include <stdbool.h>
#define MPV_EXCEPTION_CLASS_FQN "MpvError"
#define MPV_PLAYER_CLASS_FQN "MpvPlayer"

typedef struct {
    mpv_handle *handle;
    mpv_render_context *context;
    JavaVM *jvm;
    jobject player_obj;
    jclass player_class;
    jmethodID update_method;
    jmethodID get_proc_method;
} player_wrapper;

JNIEXPORT jlong Java_MpvPlayer_initPlayer(JNIEnv *env, jobject this);

JNIEXPORT void Java_MpvPlayer_dispose(JNIEnv *env, jobject this, jlong ptr);

JNIEXPORT void Java_MpvPlayer_paintGL0(JNIEnv *env, jobject this, jlong ptr, jint width, jint height);

JNIEXPORT void Java_MpvPlayer_playFile(JNIEnv *env, jobject this, jlong ptr, jstring file);

bool check_mpv_result(mpv_error code, JNIEnv *env, const char* msg);

void throw_mpv_exception(JNIEnv *env, const char *msg);

void free_player_wrapper(JNIEnv *env, player_wrapper *wrapper);


#endif //LWJGL_GL_LIBRARY_H
