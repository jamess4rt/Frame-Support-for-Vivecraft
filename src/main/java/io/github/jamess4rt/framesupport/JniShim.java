package io.github.jamess4rt.framesupport;

import java.nio.file.Path;

import org.lwjgl.system.JNI;

final class JniShim {
    private JniShim() {
    }

    static int install(Path library) {
        System.load(library.toAbsolutePath().toString());
        int bound = register(JNI.class);
        if (bound == 0) {
            throw new IllegalStateException("no method could be registered on org.lwjgl.system.JNI");
        }
        return bound;
    }

    private static native int register(Class<?> jni);

    static native int setenvIfUnset(String name, String value);
}
