@echo off
setlocal
cd /d "%~dp0"

set "LLVM_CONFIG=C:\msys64\ucrt64\bin\llvm-config.exe"

"%LLVM_CONFIG%" --cxxflags > cxxflags.txt
"%LLVM_CONFIG%" --ldflags --libs core support nativecodegen --system-libs > ldflags.txt

mkdir obj 2>nul

for %%f in (Alicec\Source\*.c Alicec\Compiler\Native\*.c) do (
    gcc -IAlicec -c "%%f" -o "obj\%%~nf.o"
    if errorlevel 1 goto :error
)

g++ -IAlicec @cxxflags.txt -c "Alicec\Compiler\Native\LLVMBackend.cpp" -o "obj\LLVMBackend.o"
if errorlevel 1 goto :error

g++ obj\*.o @ldflags.txt -o "Executables\Alice.exe"
if errorlevel 1 goto :error

rmdir /s /q obj 2>nul
del cxxflags.txt ldflags.txt 2>nul
"%~dp0Executables\Alice.exe" %*
exit /b 0

:error
rmdir /s /q obj 2>nul
del cxxflags.txt ldflags.txt 2>nul
echo Failed to compile Alice lang!
exit /b 1
