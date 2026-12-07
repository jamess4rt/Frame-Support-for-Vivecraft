package io.github.jamess4rt.framesupport.fabric;

import io.github.jamess4rt.framesupport.FrameSupport;
import net.fabricmc.loader.api.FabricLoader;
import net.fabricmc.loader.api.entrypoint.PreLaunchEntrypoint;

public final class FrameSupportFabric implements PreLaunchEntrypoint {
    @Override
    public void onPreLaunch() {
        FrameSupport.init(() -> FabricLoader.getInstance().getConfigDir());
    }
}
