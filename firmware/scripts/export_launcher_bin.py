# PlatformIO post-script: copies the built app binary to firmware/dist/ with a
# descriptive name ready to drop onto an SD card for M5Launcher (bmorcelli/Launcher).
Import("env")  # noqa: F821 (provided by SCons)

import shutil
from pathlib import Path


def export_bin(source, target, env):  # noqa: ARG001
    src = Path(str(target[0]))
    if not src.exists():
        return
    pioenv = env.subst("$PIOENV")
    suffix = "-ptbr" if pioenv == "cores3-ptbr" else ""
    dist_dir = Path(env.subst("$PROJECT_DIR")) / "dist"
    dist_dir.mkdir(exist_ok=True)
    dst = dist_dir / f"M5Stack-CoreS3-NES-GB-Emulator{suffix}.bin"
    shutil.copy2(src, dst)
    print(f"export_launcher_bin: copied to {dst} ({dst.stat().st_size // 1024} KB)")


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", export_bin)  # noqa: F821
