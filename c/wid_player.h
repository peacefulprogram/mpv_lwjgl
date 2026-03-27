#ifndef LWJGL_MPV_WID_PLAYER_H
#define LWJGL_MPV_WID_PLAYER_H
#include <jni.h>
#include <jawt.h>
#include <jawt_md.h>
#include <mpv/client.h>
#include "utils.h"

JNIEXPORT jlong Java_WidPlayer_initPlayer(JNIEnv *env, jclass cls);

JNIEXPORT void Java_WidPlayer_loadfile0(JNIEnv *env, jclass cls, jlong ptr, jstring file);

JNIEXPORT void Java_WidPlayer_attach0(JNIEnv *env, jclass cls, jlong ptr, jobject canvas);

JNIEXPORT void Java_WidPlayer_detach0(JNIEnv *env, jclass cls, jlong ptr);

JNIEXPORT void Java_WidPlayer_dispose0(JNIEnv *env, jclass cls, jlong ptr);

#endif //LWJGL_MPV_WID_PLAYER_H
