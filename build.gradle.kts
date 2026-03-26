plugins {
    kotlin("jvm") version "2.3.10"
}

group = "org.example"
version = "1.0-SNAPSHOT"

repositories {
    mavenCentral()
}

dependencies {
    testImplementation(kotlin("test"))
    implementation("org.lwjgl:lwjgl:3.4.1")
    implementation("org.jmonkeyengine:lwjgl3-awt:0.2.4")
    implementation("org.lwjgl:lwjgl-jawt:3.4.1")
    implementation("org.lwjgl:lwjgl-opengl:3.4.1")
}

kotlin {
    jvmToolchain(21)
}

tasks.register<Exec>("configureJni") {
    workingDir(project.rootDir.resolve("c"))
    commandLine = listOf("cmake", "-B", "build", "-S", ".", "-G", "MinGW Makefiles", "-DCMAKE_BUILD_TYPE=Release")
}

tasks.register<Exec>("buildJni") {
    dependsOn("configureJni")
    workingDir(project.rootDir.resolve("c"))
    commandLine = listOf("cmake", "--build", "build")
}

tasks.compileKotlin {
    dependsOn(tasks.getByName("buildJni"))
}

tasks.jar {
    from(configurations.runtimeClasspath.get().map { if (it.isDirectory) it else zipTree(it) })
    from("lib") {
        include("*.dll")
        into(".")
    }
    exclude("META-INF/*.SF")
    exclude("META-INF/INDEX.LIST")
    exclude("**/module-info.class")
    manifest {
        attributes["Main-Class"] = "MainKt"
    }
}

tasks.test {
    useJUnitPlatform()
}

