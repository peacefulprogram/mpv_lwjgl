//
// Created by pc on 2026/3/27.
//

#ifndef LWJGL_MPV_UTILS_H
#define LWJGL_MPV_UTILS_H
#include <stdbool.h>
#include <mpv/client.h>
#include <jni.h>
#include <stdlib.h>
#include <string.h>

#define MPV_EXCEPTION_CLASS_FQN "MpvError"
#define MPV_PLAYER_CLASS_FQN "MpvPlayer"

bool check_mpv_result(mpv_error code, JNIEnv *env, const char *msg);

void throw_mpv_exception(JNIEnv *env, const char *msg);

#endif //LWJGL_MPV_UTILS_H
