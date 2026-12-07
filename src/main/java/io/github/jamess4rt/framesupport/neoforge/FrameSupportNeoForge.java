package io.github.jamess4rt.framesupport.neoforge;

import io.github.jamess4rt.framesupport.FrameSupport;
import net.neoforged.fml.common.Mod;
import net.neoforged.fml.loading.FMLPaths;

@Mod(FrameSupport.MOD_ID)
public final class FrameSupportNeoForge {
    public FrameSupportNeoForge() {
        FrameSupport.init(FMLPaths.CONFIGDIR::get);
    }
}
