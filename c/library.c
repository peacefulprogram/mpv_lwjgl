#include "library.h"

void *player_gl_get_proc_address(void *ctx, const char *name) {
    player_wrapper *wrapper = ctx;
    JNIEnv *env;
    bool detach = false;
    if ((*wrapper->jvm)->GetEnv(wrapper->jvm, (void **) &env, JNI_VERSION_1_6) != JNI_OK) {
        (*wrapper->jvm)->AttachCurrentThread(wrapper->jvm, (void **) &env, NULL);
        detach = true;
    }
    jstring jname = (*env)->NewStringUTF(env, name);
    jlong addr = (*env)->CallStaticLongMethod(env, wrapper->player_class, wrapper->get_proc_method, jname);
    (*env)->DeleteLocalRef(env, jname);
    if (detach) {
        (*wrapper->jvm)->DetachCurrentThread(wrapper->jvm);
    }
    return (void *) addr;
}

void player_update_callback(void *opaque) {
    player_wrapper *wrapper = opaque;

    uint64_t flags = mpv_render_context_update(wrapper->context);
    if (flags & MPV_RENDER_UPDATE_FRAME) {
        JNIEnv *env;
        if ((*wrapper->jvm)->GetEnv(wrapper->jvm, (void **) &env, JNI_VERSION_1_6) != JNI_OK) {
            (*wrapper->jvm)->AttachCurrentThread(wrapper->jvm, (void **) &env, NULL);
        }

        (*env)->CallVoidMethod(env, wrapper->player_obj, wrapper->update_method);
    }
}

jlong Java_MpvPlayer_initPlayer(JNIEnv *env, jobject this) {
    mpv_handle *handle = mpv_create();
    if (handle == NULL) {
        throw_mpv_exception(env, "Failed to create MPV handle");
        return 0;
    }
    if (!check_mpv_result(mpv_initialize(handle), env, "Failed to initialize MPV handle")) {
        mpv_destroy(handle);
        return 0;
    }
    if (!check_mpv_result(mpv_set_option_string(handle, "vo", "libmpv"), env, "Failed to set vo option")) {
        mpv_destroy(handle);
        return 0;
    }
    player_wrapper *wrapper = malloc(sizeof(player_wrapper));
    JavaVM *jvm;
    (*env)->GetJavaVM(env, &jvm);
    wrapper->handle = handle;
    wrapper->jvm = jvm;
    wrapper->player_class = (*env)->NewGlobalRef(env, (*env)->GetObjectClass(env, this));
    wrapper->update_method = (*env)->GetMethodID(env, wrapper->player_class, "needUpdate", "()V");
    wrapper->get_proc_method = (*env)->GetStaticMethodID(env, wrapper->player_class, "getProcAddress",
                                                         "(Ljava/lang/String;)J");
    mpv_render_context *context;
    mpv_opengl_init_params gl_params = {
        .get_proc_address_ctx = wrapper,
        .get_proc_address = player_gl_get_proc_address
    };
    mpv_render_param params[] = {
        {.type = MPV_RENDER_PARAM_API_TYPE, .data = MPV_RENDER_API_TYPE_OPENGL},
        {.type = MPV_RENDER_PARAM_OPENGL_INIT_PARAMS, .data = &gl_params},
        {.type = MPV_RENDER_PARAM_INVALID, .data = NULL}
    };
    if (!check_mpv_result(mpv_render_context_create(&context, handle, params), env,
                          "Failed to create render context")) {
        free_player_wrapper(env, wrapper);
        return 0;
    }
    wrapper->player_obj = (*env)->NewGlobalRef(env, this);
    wrapper->context = context;
    mpv_render_context_set_update_callback(context, player_update_callback, wrapper);
    return (jlong) wrapper;
}

void Java_MpvPlayer_dispose(JNIEnv *env, jobject this, jlong ptr) {
    free_player_wrapper(env, (player_wrapper *) ptr);
}

void Java_MpvPlayer_paintGL0(JNIEnv *env, jobject this, jlong ptr, jint width, jint height) {
    player_wrapper *wrapper = (player_wrapper *) ptr;
    int flipy = 1;
    mpv_opengl_fbo fbo = {
        .w = width,
        .h = height,
        .fbo = 0,
        .internal_format = 0
    };
    mpv_render_param params[] = {
        {.type = MPV_RENDER_PARAM_OPENGL_FBO, .data = &fbo},
        {.type = MPV_RENDER_PARAM_FLIP_Y, .data = &flipy},
        {.type = MPV_RENDER_PARAM_INVALID, .data = NULL}
    };
    mpv_render_context_render(wrapper->context, params);
}

void Java_MpvPlayer_playFile(JNIEnv *env, jobject this, jlong ptr, jstring file) {
    player_wrapper *wrapper = (player_wrapper *) ptr;
    const char *file_str = (*env)->GetStringUTFChars(env, file, NULL);
    if (file_str == NULL) {
        throw_mpv_exception(env, "Failed to get file path");
        return;
    }
    const char *args[] = {"loadfile", file_str, NULL};
    const int result = mpv_command(wrapper->handle, args);
    (*env)->ReleaseStringUTFChars(env, file, file_str);
    check_mpv_result(result, env, "Failed to load file");
}


bool check_mpv_result(mpv_error code, JNIEnv *env, const char *msg) {
    if (code == MPV_ERROR_SUCCESS) return true;
    char *code_name = NULL;
    switch (code) {
        case MPV_ERROR_EVENT_QUEUE_FULL:
            code_name = "MPV_ERROR_EVENT_QUEUE_FULL";
            break;
        case MPV_ERROR_NOMEM:
            code_name = "MPV_ERROR_NOMEM";
            break;
        case MPV_ERROR_UNINITIALIZED:
            code_name = "MPV_ERROR_UNINITIALIZED";
            break;
        case MPV_ERROR_INVALID_PARAMETER:
            code_name = "MPV_ERROR_INVALID_PARAMETER";
            break;
        case MPV_ERROR_OPTION_NOT_FOUND:
            code_name = "MPV_ERROR_OPTION_NOT_FOUND";
            break;
        case MPV_ERROR_OPTION_FORMAT:
            code_name = "MPV_ERROR_OPTION_FORMAT";
            break;
        case MPV_ERROR_OPTION_ERROR:
            code_name = "MPV_ERROR_OPTION_ERROR";
            break;
        case MPV_ERROR_PROPERTY_NOT_FOUND:
            code_name = "MPV_ERROR_PROPERTY_NOT_FOUND";
            break;
        case MPV_ERROR_PROPERTY_FORMAT:
            code_name = "MPV_ERROR_PROPERTY_FORMAT";
            break;
        case MPV_ERROR_PROPERTY_UNAVAILABLE:
            code_name = "MPV_ERROR_PROPERTY_UNAVAILABLE";
            break;
        case MPV_ERROR_PROPERTY_ERROR:
            code_name = "MPV_ERROR_PROPERTY_ERROR";
            break;
        case MPV_ERROR_COMMAND:
            code_name = "MPV_ERROR_COMMAND";
            break;
        case MPV_ERROR_LOADING_FAILED:
            code_name = "MPV_ERROR_LOADING_FAILED";
            break;
        case MPV_ERROR_AO_INIT_FAILED:
            code_name = "MPV_ERROR_AO_INIT_FAILED";
            break;
        case MPV_ERROR_VO_INIT_FAILED:
            code_name = "MPV_ERROR_VO_INIT_FAILED";
            break;
        case MPV_ERROR_NOTHING_TO_PLAY:
            code_name = "MPV_ERROR_NOTHING_TO_PLAY";
            break;
        case MPV_ERROR_UNKNOWN_FORMAT:
            code_name = "MPV_ERROR_UNKNOWN_FORMAT";
            break;
        case MPV_ERROR_UNSUPPORTED:
            code_name = "MPV_ERROR_UNSUPPORTED";
            break;
        case MPV_ERROR_NOT_IMPLEMENTED:
            code_name = "MPV_ERROR_NOT_IMPLEMENTED";
            break;
        case MPV_ERROR_GENERIC:
            code_name = "MPV_ERROR_GENERIC";
            break;
        default:
            code_name = "MPV_ERROR_UNKNOWN";
    }
    if (msg == NULL) {
        throw_mpv_exception(env, msg);
    } else {
        const char *sep = ", reason: ";
        char *ex_msg = malloc(strlen(msg) + strlen(sep) + strlen(code_name) + 1);
        strcpy(ex_msg, msg);
        strcat(ex_msg, sep);
        strcat(ex_msg, code_name);
        throw_mpv_exception(env, ex_msg);
        free(ex_msg);
    }
    return false;
}


void throw_mpv_exception(JNIEnv *env, const char *msg) {
    jclass exception = (*env)->FindClass(env, MPV_EXCEPTION_CLASS_FQN);
    (*env)->ThrowNew(env, exception, msg);
}

void free_player_wrapper(JNIEnv *env, player_wrapper *wrapper) {
    if (wrapper->context != NULL) {
        mpv_render_context_free(wrapper->context);
    }
    if (wrapper->handle != NULL) {
        mpv_destroy(wrapper->handle);
    }
    if (wrapper->player_obj != NULL) {
        (*env)->DeleteGlobalRef(env, wrapper->player_obj);
    }
    if (wrapper->player_class != NULL) {
        (*env)->DeleteGlobalRef(env, wrapper->player_class);
    }
    free(wrapper);
}
