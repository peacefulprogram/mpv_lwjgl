#include "wid_player.h"

jlong Java_WidPlayer_initPlayer(JNIEnv *env, jclass cls) {
    mpv_handle *handle = mpv_create();
    if (handle == NULL) {
        throw_mpv_exception(env, "unable to create mpv_handle");
        return 0;
    }
    if (!check_mpv_result(mpv_initialize(handle), env, "mpv initialize failed")) {
        return 0;
    }
    return (jlong) handle;
}

void Java_WidPlayer_loadfile0(JNIEnv *env, jclass cls, jlong ptr, jstring file) {
    const char *filename = (*env)->GetStringUTFChars(env, file, NULL);
    const char *args[] = {"loadfile", filename, NULL};
    check_mpv_result(mpv_command((mpv_handle *) ptr, args), env, "mpv loadfile failed");
}

void Java_WidPlayer_attach0(JNIEnv *env, jclass cls, jlong ptr, jobject canvas) {
    JAWT awt;
    awt.version = JAWT_VERSION_1_3;
    if (JAWT_GetAWT(env, &awt) == JNI_FALSE) {
        throw_mpv_exception(env, "JAWT_GetAWT failed");
        return;
    }
    JAWT_DrawingSurface *ds = awt.GetDrawingSurface(env, canvas);
    if (ds == NULL) {
        throw_mpv_exception(env, "JAWT_GetDrawingSurface failed");
        return;
    }
    if (ds->Lock(ds) == JAWT_LOCK_ERROR) {
        throw_mpv_exception(env, "JAWT_Lock failed");
        return;
    }
    JAWT_DrawingSurfaceInfo *dsi = ds->GetDrawingSurfaceInfo(ds);
    JAWT_Win32DrawingSurfaceInfo *wdsi = dsi->platformInfo;
    int64_t wid = (uint32_t) wdsi->hwnd;
    printf("hwdn is %d\n", wid);
    mpv_handle *handle = (mpv_handle *) ptr;
    mpv_set_option(handle, "wid", MPV_FORMAT_INT64, &wid);
    ds->FreeDrawingSurfaceInfo(dsi);
    ds->Unlock(ds);
    awt.FreeDrawingSurface(ds);
}

void Java_WidPlayer_detach0(JNIEnv *env, jclass cls, jlong ptr) {
    int wid = 0;
    mpv_set_option((mpv_handle *) ptr, "wid", MPV_FORMAT_INT64, &wid);
}

void Java_WidPlayer_dispose0(JNIEnv *env, jclass cls, jlong ptr) {
    mpv_destroy((mpv_handle *) ptr);
}
