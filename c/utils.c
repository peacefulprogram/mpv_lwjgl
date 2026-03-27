#include "utils.h"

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