**Using the Image**

- Build it (already done, but repeatable): `docker build -f ffmpeg-build/DockerFile -t ffmpeg-libs .`
- Grab artifacts: 
1. `id=$(docker create ffmpeg-libs)` 
2. `docker cp $id:/artifacts ./ffmpeg-lirary` 
3. `docker rm $id`
- You now have shared libs under `./ffmpeg-lirary/linux-x86_64`, `./ffmpeg-lirary/windows-x86_64`, `./ffmpeg-lirary/android-arm64`.

**Optional Targets**

- Need only one platform? Add `--target linux-builder|windows-builder|android-builder` and use `/opt/ffmpeg/<platform>` inside that image.
