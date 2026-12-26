@echo off
setlocal
if "%UE5_ROOT%"=="" (
  echo Define UE5_ROOT con la ruta de Unreal Engine 5.
  echo Ejemplo: set UE5_ROOT=C:\Program Files\Epic Games\UE_5.5
  exit /b 1
)
set PROYECTO=%~dp0..\NexoCiudad\NexoCiudad.uproject
call "%UE5_ROOT%\Engine\Build\BatchFiles\Build.bat" NexoCiudadEditor Win64 Development -Project="%PROYECTO%" -WaitMutex
echo Compilacion de editor terminada.
