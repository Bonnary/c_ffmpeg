# C ffmpeg

this project is the example of use ffmpeg as a libary in c. the ffmpeg-library contain the ready build library for windows, linux and android of ffmpeg. **please read ffmpeg-build.md for guild to build your own**. if you on windows you have to have WSL and docker install because the command is ``bash`` command

## Build and run

### Windows

1. ``cmake -S . -B build -G "Visual Studio 17 2022"``
2. ``cmake --build build --config Release``
3. ``.\build\Debug\ffmpeg_app.exe``