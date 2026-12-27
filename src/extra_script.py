from pathlib import Path
import shutil

Import("env")


def sync_web_assets(*args, **kwargs):
    project_dir = Path(env.subst("$PROJECT_DIR"))
    web_src = project_dir / "web"
    data_web = project_dir / "data" / "web"

    if not web_src.exists():
        print("[extra_script] web/ source folder not found; skipping web asset sync")
        return

    if data_web.exists():
        shutil.rmtree(data_web)

    data_web.parent.mkdir(parents=True, exist_ok=True)
    shutil.copytree(web_src, data_web)
    print(f"[extra_script] synced web assets: {web_src} -> {data_web}")


# Ensure data/web is up to date before any PlatformIO target executes.
sync_web_assets()

# Also trigger before uploadfs in case data changes after startup.
env.AddPreAction("uploadfs", sync_web_assets)