package io.github.jamess4rt.framesupport;

import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.lang.reflect.Method;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.util.Arrays;

import org.lwjgl.Version;
import org.lwjgl.system.Configuration;
import org.lwjgl.system.Library;
import org.lwjgl.system.SharedLibrary;
import org.lwjgl.system.linux.DynamicLinkLoader;

final class Natives {
    private static final String RESOURCES = "/natives/linux-arm64/";
    private static final String CACHE_FOLDER = "framesupport";
    private static final String SHIM_NAME = "framesupport";
    private static final String SHIM = "lib" + SHIM_NAME + ".so";
    private static final String OPENVR_JNI = "liblwjgl_openvr.so";
    private static final String OPENVR_API = "libopenvr_api.so";
    private static final String OPENVR_API_SYMBOL = "VR_InitInternal";
    private static final String OPENVR_API_DIR = "openvr_api";
    private static final String LEGACY_LWJGL = "3.2.";

    private Natives() {
    }

    static String install() throws IOException, ReflectiveOperationException {
        Path dir = cacheDir().resolve(CACHE_FOLDER);
        Path shim = dir.resolve(SHIM);
        Path openVrApi = dir.resolve(OPENVR_API_DIR).resolve(OPENVR_API);
        extract("/" + SHIM, shim);
        extract(RESOURCES + OPENVR_JNI, dir.resolve(OPENVR_JNI));
        extract(RESOURCES + OPENVR_API, openVrApi);

        int bound = JniShim.install(shim);
        if (Version.getVersion().startsWith(LEGACY_LWJGL)) {
            claimLegacyExtractPath();
        }
        Configuration.LIBRARY_PATH.set(prependPath(dir, Configuration.LIBRARY_PATH.get()));
        return "bound " + bound + " JNI methods, natives in " + dir + ", libopenvr_api: " + chooseOpenVrApi(openVrApi);
    }

    private static Path cacheDir() {
        String xdg = System.getenv("XDG_CACHE_HOME");
        if (xdg != null && Path.of(xdg).isAbsolute()) {
            return Path.of(xdg);
        }
        return Path.of(System.getProperty("user.home"), ".cache");
    }

    private static void extract(String resource, Path target) throws IOException {
        byte[] content;
        try (InputStream in = Natives.class.getResourceAsStream(resource)) {
            if (in == null) {
                throw new IOException("missing resource " + resource);
            }
            content = in.readAllBytes();
        }
        if (Files.isRegularFile(target) && Arrays.equals(Files.readAllBytes(target), content)) {
            return;
        }
        Files.createDirectories(target.getParent());
        Path temp = Files.createTempFile(target.getParent(), target.getFileName().toString(), ".tmp");
        try {
            Files.write(temp, content);
            Files.move(temp, target, StandardCopyOption.REPLACE_EXISTING, StandardCopyOption.ATOMIC_MOVE);
        } finally {
            Files.deleteIfExists(temp);
        }
    }

    private static String prependPath(Path dir, String existing) {
        return existing == null || existing.isEmpty() ? dir.toString() : dir + File.pathSeparator + existing;
    }

    private static void claimLegacyExtractPath() throws ReflectiveOperationException {
        Method loadNative = Library.class.getMethod("loadNative", Class.class, String.class);
        ((SharedLibrary) loadNative.invoke(null, Natives.class, SHIM_NAME)).free();
    }

    private static String chooseOpenVrApi(Path bundled) throws IOException {
        String system = systemOpenVrApi();
        String chosen = system != null ? system : bundled.toString();
        Configuration.OPENVR_LIBRARY_NAME.set(chosen);
        return (system != null ? "system " : "bundled ") + chosen;
    }

    private static String systemOpenVrApi() throws IOException {
        long handle = DynamicLinkLoader.dlopen(OPENVR_API, DynamicLinkLoader.RTLD_LAZY | DynamicLinkLoader.RTLD_LOCAL);
        if (handle == 0) {
            return null;
        }
        try {
            return mappedFile(DynamicLinkLoader.dlsym(handle, OPENVR_API_SYMBOL));
        } finally {
            DynamicLinkLoader.dlclose(handle);
        }
    }

    private static String mappedFile(long address) throws IOException {
        for (String line : Files.readAllLines(Path.of("/proc/self/maps"))) {
            String[] fields = line.trim().split("\\s+", 6);
            String[] range = fields[0].split("-");
            if (fields.length == 6
                && Long.compareUnsigned(address, Long.parseUnsignedLong(range[0], 16)) >= 0
                && Long.compareUnsigned(address, Long.parseUnsignedLong(range[1], 16)) < 0) {
                return fields[5];
            }
        }
        return null;
    }
}
