Requirements:
    - Windows 11
    - mingw (simplest way is installing git on windows: https://git-scm.com/install/windows)
    - another option is to have below extensions on vscode:
        - C/ C++
        - C/ C++ DevTools
        - C/ C++ Extension Pack
        - CMake Tools

for using cmdline:
    - go to code/CPU folder and run this command:
        - cmake -B build -G "MinGW Makefiles" -DCMAKE_CXX_STANDARD=17
        - cmake --build build --config Release


for using vscode prompt:
    - go to code/CPU folder and run this command:
        - cmake -B build -DCMAKE_CXX_STANDARD=17
        - cmake --build build --config Release

For running the code, go to the /code/CPU/build folder and run the InOneWeekend.exe to get the output