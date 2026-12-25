@echo off
g++ -std=c++11 -O2 -Wall -Wextra bst_gui.cpp -o BSTGui.exe -mwindows -lgdi32 -luser32
if errorlevel 1 (
  echo Build failed.
  exit /b 1
)
echo Build successful: BSTGui.exe
