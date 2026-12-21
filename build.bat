@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86
msbuild SimpleBounceGame.sln /p:Configuration=Debug /p:Platform=x86 /nologo /v:m