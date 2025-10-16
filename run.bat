@echo off
g++ -g -o DepViz.exe *.cpp || (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    cl.exe /EHsc /Fe:DepViz.exe *.cpp
)
DepViz.exe