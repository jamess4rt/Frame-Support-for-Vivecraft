package io.github.jamess4rt.framesupport;

import java.nio.file.Path;
import java.util.List;
import java.util.Locale;
import java.util.function.Supplier;

import org.lwjgl.Version;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

public final class FrameSupport {
    public static final String MOD_ID = "frame_support_vivecraft";

    static final Logger LOG = LoggerFactory.getLogger("FrameSupport");

    private static final List<String> SUPPORTED_LWJGL = List.of("3.2.2", "3.3.1", "3.3.2", "3.3.3");
    private static final String ARM64_OPENVR = "linux/arm64/org/lwjgl/openvr/liblwjgl_openvr.so";

    private FrameSupport() {
    }

    public static String init(Supplier<Path> configDir) {
        String skip = skipReason();
        if (skip != null) {
            return log("[FrameSupport] inactive: " + skip);
        }
        String installed;
        try {
            installed = Natives.install();
        } catch (Throwable t) {
            LOG.error("[FrameSupport] setup failed, VR will not work", t);
            return "[FrameSupport] failed: " + t;
        }
        return log("[FrameSupport] active: " + installed + SoundFix.apply(configDir));
    }

    private static String skipReason() {
        String os = System.getProperty("os.name", "");
        String arch = System.getProperty("os.arch", "");
        if (!os.toLowerCase(Locale.ROOT).startsWith("linux") || !arch.equals("aarch64")) {
            return "not needed on " + os + "/" + arch;
        }
        String lwjgl;
        try {
            lwjgl = Version.getVersion();
        } catch (NoClassDefFoundError e) {
            return "LWJGL is not present (dedicated server?)";
        }
        if (SUPPORTED_LWJGL.stream().noneMatch(lwjgl::startsWith)) {
            return "LWJGL " + lwjgl + " is not one of " + SUPPORTED_LWJGL;
        }
        if (FrameSupport.class.getClassLoader().getResource(ARM64_OPENVR) != null) {
            return "arm64 OpenVR natives are already on the class path";
        }
        return null;
    }

    private static String log(String message) {
        LOG.info(message);
        return message;
    }
}
