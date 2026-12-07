package io.github.jamess4rt.framesupport;

import java.io.IOException;
import java.io.Reader;
import java.io.Writer;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.Properties;
import java.util.function.Supplier;

import org.lwjgl.Version;

final class SoundFix {
    private static final List<String> AFFECTED_LWJGL = List.of("3.2.", "3.3.1");
    private static final String DRIVERS = "ALSOFT_DRIVERS";
    private static final String DRIVERS_VALUE = "pulse";
    private static final String CONFIG_FILE = FrameSupport.MOD_ID + ".properties";
    private static final String OPTION = "fix_sound_crash";
    private static final String CONFIG_COMMENT = "Frame Support for Vivecraft\n" + OPTION
        + " (true/false): on MC 1.18.2-1.20.1, set " + DRIVERS + "=" + DRIVERS_VALUE
        + " so OpenAL avoids the JACK backend that crashes on the Steam Frame";

    private SoundFix() {
    }

    static String apply(Supplier<Path> configDir) {
        if (AFFECTED_LWJGL.stream().noneMatch(Version.getVersion()::startsWith)) {
            return "";
        }
        try {
            if (!enabled(configDir.get().resolve(CONFIG_FILE))) {
                return ", sound: " + OPTION + "=false";
            }
            return switch (JniShim.setenvIfUnset(DRIVERS, DRIVERS_VALUE)) {
                case 1 -> ", sound: " + DRIVERS + "=" + DRIVERS_VALUE;
                case 0 -> ", sound: " + DRIVERS + " already set, left alone";
                default -> ", sound: setenv failed";
            };
        } catch (IOException | RuntimeException | LinkageError e) {
            FrameSupport.LOG.warn("[FrameSupport] sound crash workaround skipped", e);
            return ", sound: skipped (" + e + ")";
        }
    }

    private static boolean enabled(Path file) throws IOException {
        Properties options = new Properties();
        if (Files.isRegularFile(file)) {
            try (Reader in = Files.newBufferedReader(file)) {
                options.load(in);
            }
        }
        if (!options.containsKey(OPTION)) {
            options.setProperty(OPTION, "true");
            Files.createDirectories(file.getParent());
            try (Writer out = Files.newBufferedWriter(file)) {
                options.store(out, CONFIG_COMMENT);
            }
        }
        return Boolean.parseBoolean(options.getProperty(OPTION).trim());
    }
}
