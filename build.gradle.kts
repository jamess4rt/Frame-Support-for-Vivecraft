plugins {
    java
}

version = "1.0.0"

repositories {
    mavenCentral()
    maven("https://maven.neoforged.net/releases")
    maven("https://maven.fabricmc.net/")
    maven("https://maven.minecraftforge.net/")
}

dependencies {
    compileOnly("org.lwjgl:lwjgl:3.3.3")
    compileOnly("org.slf4j:slf4j-api:2.0.9")
    compileOnly("net.neoforged.fancymodloader:loader:2.0.17") { isTransitive = false }
    compileOnly("net.neoforged:mergetool:2.0.0:api")
    compileOnly("net.fabricmc:fabric-loader:0.16.14") { isTransitive = false }
    compileOnly("net.minecraftforge:javafmllanguage:1.20.1-47.3.0") { isTransitive = false }
    compileOnly("net.minecraftforge:fmlloader:1.20.1-47.3.0") { isTransitive = false }
}

tasks.withType<JavaCompile>().configureEach {
    options.release = 17
    options.encoding = "UTF-8"
    options.compilerArgs.add("-Xlint:all")
}

val sourceUrl = "https://github.com/jamess4rt/Frame-Support-for-Vivecraft"
val discordUrl = "https://discord.gg/Jf5VzNHTuc"
val kofiUrl = "https://ko-fi.com/jamess4rt"

val modSummary = "Standalone Vivecraft support for Steam Frame on Linux ARM64"
val modDescription = listOf(
    modSummary,
    "Source: $sourceUrl",
    "Discord: $discordUrl",
    "Ko-fi: $kofiUrl",
).joinToString("\n")

tasks.processResources {
    val values = mapOf(
        "version" to version,
        "description" to modDescription,
        "summary" to modSummary,
        "sourceUrl" to sourceUrl,
        "discordUrl" to discordUrl,
        "kofiUrl" to kofiUrl,
    )
    inputs.properties(values)
    filesMatching(listOf("META-INF/neoforge.mods.toml", "META-INF/mods.toml", "fabric.mod.json")) {
        expand(values)
    }
    from(files("LICENSE", "NOTICE")) { into("META-INF") }
}

tasks.jar {
    isPreserveFileTimestamps = false
    isReproducibleFileOrder = true
}
