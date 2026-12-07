#include <jni.h>
#include <stdint.h>
#include <stdlib.h>

#define METHODS(CALL) \
    CALL(3, callCV, V, I, I, S) \
    CALL(0, callF, F) \
    CALL(2, callI, I, I, F) \
    CALL(2, callJI, I, I, J) \
    CALL(4, callJI, I, J, F, F, F) \
    CALL(3, callJI, I, J, F, F) \
    CALL(2, callJI, I, J, F) \
    CALL(2, callJI, I, J, I) \
    CALL(3, callJI, I, J, I, Z) \
    CALL(1, callJJ, J, J) \
    CALL(3, callJJI, I, I, J, J) \
    CALL(6, callJJI, I, J, F, F, F, F, J) \
    CALL(2, callJJI, I, J, J) \
    CALL(4, callJJPI, I, J, J, J, I) \
    CALL(3, callJJPI, I, J, J, J) \
    CALL(7, callJJPPPI, I, J, J, I, J, I, J, J) \
    CALL(5, callJPI, I, J, I, I, J, I) \
    CALL(4, callJPI, I, J, I, J, F) \
    CALL(4, callJPI, I, J, I, J, I) \
    CALL(3, callJPI, I, J, I, J) \
    CALL(5, callJPI, I, J, J, I, I, I) \
    CALL(4, callJPI, I, J, J, I, I) \
    CALL(3, callJPI, I, J, J, I) \
    CALL(2, callJPI, I, J, J) \
    CALL(6, callJPJI, I, J, I, F, J, I, J) \
    CALL(5, callJPJI, I, J, I, J, I, J) \
    CALL(4, callJPJI, I, J, J, I, J) \
    CALL(6, callJPPI, I, J, I, J, I, J, I) \
    CALL(5, callJPPI, I, J, I, J, I, J) \
    CALL(5, callJPPI, I, J, I, J, J, I) \
    CALL(4, callJPPI, I, J, I, J, J) \
    CALL(5, callJPPI, I, J, J, I, I, J) \
    CALL(4, callJPPI, I, J, J, I, J) \
    CALL(5, callJPPI, I, J, J, J, I, I) \
    CALL(4, callJPPI, I, J, J, J, I) \
    CALL(3, callJPPI, I, J, J, J) \
    CALL(9, callJPPJI, I, J, I, I, I, J, I, J, Z, J) \
    CALL(8, callJPPJI, I, J, I, I, J, I, J, Z, J) \
    CALL(6, callJPPPI, I, J, I, J, J, J, I) \
    CALL(5, callJPPPI, I, J, J, I, J, J) \
    CALL(4, callJPPPI, I, J, J, J, J) \
    CALL(9, callJPPPPPPPPI, I, J, J, J, J, J, J, J, J, J) \
    CALL(3, callJPPZ, Z, J, J, J) \
    CALL(2, callJPV, V, J, J) \
    CALL(3, callJPZ, Z, J, J, I) \
    CALL(3, callPF, F, I, I, J) \
    CALL(6, callPI, I, I, I, I, F, F, J) \
    CALL(4, callPI, I, I, J, I, I) \
    CALL(2, callPI, I, J, Z) \
    CALL(3, callPJ, J, I, I, J) \
    CALL(1, callPJ, J, J) \
    CALL(4, callPJI, I, J, I, I, J) \
    CALL(4, callPJJI, I, J, J, J, Z) \
    CALL(6, callPPI, I, I, I, I, J, I, J) \
    CALL(5, callPPI, I, I, I, I, J, J) \
    CALL(5, callPPI, I, I, I, J, I, J) \
    CALL(4, callPPI, I, I, J, J, I) \
    CALL(5, callPPI, I, J, I, I, J, I) \
    CALL(3, callPPJ, J, J, I, J) \
    CALL(8, callPPJI, I, I, I, I, J, I, J, Z, J) \
    CALL(7, callPPJI, I, I, I, J, I, J, Z, J) \
    CALL(5, callPPJPPZ, Z, J, J, J, J, J) \
    CALL(3, callPPPF, F, J, J, J) \
    CALL(5, callPPPI, I, I, I, J, J, J) \
    CALL(5, callPPPI, I, J, I, J, I, J) \
    CALL(6, callPPPPI, I, J, J, J, I, I, J) \
    CALL(5, callPPPPPZ, Z, J, J, J, J, J) \
    CALL(5, callPPPPV, V, I, J, J, J, J) \
    CALL(5, callPPPPV, V, J, J, J, I, J) \
    CALL(4, callPPPV, V, J, J, F, J) \
    CALL(4, callPPPV, V, J, J, Z, J) \
    CALL(3, callPPPZ, Z, J, J, J) \
    CALL(4, callPPV, V, J, I, F, J) \
    CALL(5, callPPZ, Z, I, I, J, I, J) \
    CALL(4, callPPZ, Z, I, J, I, J) \
    CALL(3, callPPZ, Z, J, I, J) \
    CALL(3, callPPZ, Z, J, J, I) \
    CALL(2, callPPZ, Z, J, J) \
    CALL(4, callPV, V, I, F, J, I) \
    CALL(4, callPZ, Z, I, F, F, J) \
    CALL(3, callPZ, Z, I, I, J) \
    CALL(3, callPZ, Z, I, J, I) \
    CALL(2, callPZ, Z, J, I) \
    CALL(2, callPZ, Z, Z, J) \
    CALL(6, callV, V, F, F, F, F, F, Z) \
    CALL(3, callV, V, I, I, S) \
    CALL(0, callZ, Z) \
    CALL(1, callZ, Z, Z) \
    CALL(0, invokeZ, Z)

#define TYPE_F jfloat
#define TYPE_I jint
#define TYPE_J jlong
#define TYPE_S jshort
#define TYPE_V void
#define TYPE_Z jboolean

#define FUNCTION(R, NAME, PARAMETERS, TYPES, ARGUMENTS) \
    static TYPE_##R JNICALL NAME PARAMETERS { \
        (void)env; \
        (void)clazz; \
        return ((TYPE_##R (*) TYPES)(uintptr_t)fn) ARGUMENTS; \
    }
#define ENTRY(NAME, R, TYPES, FUNCTION_NAME) {#NAME, "(" TYPES "J)" #R, (void *)FUNCTION_NAME},

#define FUNCTION_0(NAME, R) \
    FUNCTION(R, NAME##__J, \
             (JNIEnv *env, jclass clazz, jlong fn), \
             (void), \
             ())
#define ENTRY_0(NAME, R) \
    ENTRY(NAME, R, "", NAME##__J)

#define FUNCTION_1(NAME, R, A) \
    FUNCTION(R, NAME##__A##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, jlong fn), \
             (TYPE_##A), \
             (a))
#define ENTRY_1(NAME, R, A) \
    ENTRY(NAME, R, #A, NAME##__A##J)

#define FUNCTION_2(NAME, R, A, B) \
    FUNCTION(R, NAME##__A##B##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, jlong fn), \
             (TYPE_##A, TYPE_##B), \
             (a, b))
#define ENTRY_2(NAME, R, A, B) \
    ENTRY(NAME, R, #A #B, NAME##__A##B##J)

#define FUNCTION_3(NAME, R, A, B, C) \
    FUNCTION(R, NAME##__A##B##C##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C), \
             (a, b, c))
#define ENTRY_3(NAME, R, A, B, C) \
    ENTRY(NAME, R, #A #B #C, NAME##__A##B##C##J)

#define FUNCTION_4(NAME, R, A, B, C, D) \
    FUNCTION(R, NAME##__A##B##C##D##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, TYPE_##D d, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C, TYPE_##D), \
             (a, b, c, d))
#define ENTRY_4(NAME, R, A, B, C, D) \
    ENTRY(NAME, R, #A #B #C #D, NAME##__A##B##C##D##J)

#define FUNCTION_5(NAME, R, A, B, C, D, E) \
    FUNCTION(R, NAME##__A##B##C##D##E##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, TYPE_##D d, TYPE_##E e, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C, TYPE_##D, TYPE_##E), \
             (a, b, c, d, e))
#define ENTRY_5(NAME, R, A, B, C, D, E) \
    ENTRY(NAME, R, #A #B #C #D #E, NAME##__A##B##C##D##E##J)

#define FUNCTION_6(NAME, R, A, B, C, D, E, F) \
    FUNCTION(R, NAME##__A##B##C##D##E##F##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, TYPE_##D d, \
              TYPE_##E e, TYPE_##F f, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C, TYPE_##D, TYPE_##E, TYPE_##F), \
             (a, b, c, d, e, f))
#define ENTRY_6(NAME, R, A, B, C, D, E, F) \
    ENTRY(NAME, R, #A #B #C #D #E #F, NAME##__A##B##C##D##E##F##J)

#define FUNCTION_7(NAME, R, A, B, C, D, E, F, G) \
    FUNCTION(R, NAME##__A##B##C##D##E##F##G##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, TYPE_##D d, \
              TYPE_##E e, TYPE_##F f, TYPE_##G g, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C, TYPE_##D, TYPE_##E, TYPE_##F, TYPE_##G), \
             (a, b, c, d, e, f, g))
#define ENTRY_7(NAME, R, A, B, C, D, E, F, G) \
    ENTRY(NAME, R, #A #B #C #D #E #F #G, NAME##__A##B##C##D##E##F##G##J)

#define FUNCTION_8(NAME, R, A, B, C, D, E, F, G, H) \
    FUNCTION(R, NAME##__A##B##C##D##E##F##G##H##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, TYPE_##D d, \
              TYPE_##E e, TYPE_##F f, TYPE_##G g, TYPE_##H h, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C, TYPE_##D, TYPE_##E, TYPE_##F, TYPE_##G, TYPE_##H), \
             (a, b, c, d, e, f, g, h))
#define ENTRY_8(NAME, R, A, B, C, D, E, F, G, H) \
    ENTRY(NAME, R, #A #B #C #D #E #F #G #H, NAME##__A##B##C##D##E##F##G##H##J)

#define FUNCTION_9(NAME, R, A, B, C, D, E, F, G, H, I) \
    FUNCTION(R, NAME##__A##B##C##D##E##F##G##H##I##J, \
             (JNIEnv *env, jclass clazz, TYPE_##A a, TYPE_##B b, TYPE_##C c, TYPE_##D d, \
              TYPE_##E e, TYPE_##F f, TYPE_##G g, TYPE_##H h, TYPE_##I i, jlong fn), \
             (TYPE_##A, TYPE_##B, TYPE_##C, TYPE_##D, TYPE_##E, TYPE_##F, TYPE_##G, TYPE_##H, TYPE_##I), \
             (a, b, c, d, e, f, g, h, i))
#define ENTRY_9(NAME, R, A, B, C, D, E, F, G, H, I) \
    ENTRY(NAME, R, #A #B #C #D #E #F #G #H #I, NAME##__A##B##C##D##E##F##G##H##I##J)

#define DEFINE_FUNCTION(COUNT, ...) FUNCTION_##COUNT(__VA_ARGS__)
#define TABLE_ENTRY(COUNT, ...) ENTRY_##COUNT(__VA_ARGS__)

METHODS(DEFINE_FUNCTION)

static JNINativeMethod METHOD_TABLE[] = {METHODS(TABLE_ENTRY)};

JNIEXPORT jint JNICALL Java_io_github_jamess4rt_framesupport_JniShim_register(JNIEnv *env, jclass clazz, jclass jni) {
    (void)clazz;
    jint bound = 0;
    for (size_t i = 0; i < sizeof(METHOD_TABLE) / sizeof(METHOD_TABLE[0]); i++) {
        if ((*env)->RegisterNatives(env, jni, &METHOD_TABLE[i], 1) == JNI_OK) {
            bound++;
        } else {
            (*env)->ExceptionClear(env);
        }
    }
    return bound;
}

JNIEXPORT jint JNICALL
Java_io_github_jamess4rt_framesupport_JniShim_setenvIfUnset(JNIEnv *env, jclass clazz, jstring name, jstring value) {
    (void)clazz;
    const char *n = (*env)->GetStringUTFChars(env, name, NULL);
    const char *v = (*env)->GetStringUTFChars(env, value, NULL);
    jint result = -1;
    if (n != NULL && v != NULL) {
        result = getenv(n) != NULL ? 0 : (setenv(n, v, 1) == 0 ? 1 : -1);
    }
    if (n != NULL) {
        (*env)->ReleaseStringUTFChars(env, name, n);
    }
    if (v != NULL) {
        (*env)->ReleaseStringUTFChars(env, value, v);
    }
    return result;
}
