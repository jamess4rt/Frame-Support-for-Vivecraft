package io.github.jamess4rt.framesupport.forge;

import io.github.jamess4rt.framesupport.FrameSupport;
import net.minecraftforge.fml.common.Mod;
import net.minecraftforge.fml.loading.FMLPaths;

@Mod(FrameSupport.MOD_ID)
public final class FrameSupportForge {
    public FrameSupportForge() {
        FrameSupport.init(FMLPaths.CONFIGDIR::get);
    }
}
