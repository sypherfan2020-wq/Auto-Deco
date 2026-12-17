# AutoDecorator — Geode mod project

This is a **source project**, not a precompiled `.geode` installer. It adds an `AUTO` button to the Geometry Dash editor. The button asks for a style and density, confirms the operation, and then places a bounded pattern of decorative objects.

## Included styles
- Glow
- Tech
- Nine Circles
- Mechanical

## Android build

You need a computer with the Geode CLI and Android NDK. A phone alone cannot compile this C++ project.

1. Install the Geode CLI and the Android NDK.
2. Open a terminal in this project folder.
3. Install the Android Geode SDK binaries:
   `geode sdk install-binaries -p android64`
   (use `android32` only if your Geometry Dash/Geode setup is 32-bit).
4. Build:
   `geode build -p android64`
5. The compiled `.geode` package should be in `build-android64/`.
6. Copy that compiled `.geode` file to your Geode mods folder or use Geode's Install From File option.

## Important compatibility notes

- `mod.json` targets Geode `v5.0.0` and Geometry Dash `2.2074`. If your installed Geode SDK targets a different version, update those fields to match it before building.
- This is an initial implementation. The exact object palette and placement should be tested in your installed GD version before using it on an important level.
- Save a copy of your level before testing any auto-decoration mod. The generated objects are added directly to the editor.
- This project has not been compiled or runtime-tested in this environment, so do not treat it as a verified installable `.geode` binary.

Official build guide: https://docs.geode-sdk.org/getting-started/create-mod/

## Optional automated Android build with GitHub Actions

The `.github/workflows/android-build.yml` workflow asks GitHub's build runner to compile an Android64 package and upload the `.geode` output as an artifact.

1. Create a GitHub repository and upload the contents of this project (including the hidden `.github` folder).
2. Open the repository's **Actions** tab.
3. Run **Build AutoDecorator for Android** (or push to `main`).
4. If the build succeeds, open the workflow run and download the `AutoDecorator-Android64` artifact.
5. Extract the downloaded artifact ZIP; it should contain the `.geode` file.

This workflow automates compilation; it does not guarantee the current source compiles. The mod source still needs testing and may need API fixes. The Android64 target is intended for 64-bit Android devices.
