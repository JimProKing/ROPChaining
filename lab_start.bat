@echo off
setlocal
title ROP Chaining lab
cd /d "%~dp0"

docker info >nul 2>&1
if errorlevel 1 (
  echo [!] Docker Desktop is not running.
  echo     Start Docker Desktop, wait until it is ready, then run this file again.
  pause
  exit /b 1
)

rem The lab is already open in another window: attach one more shell to it.
docker inspect -f "{{.State.Running}}" rop-lab 2>nul | findstr /c:"true" >nul
if not errorlevel 1 (
  echo [*] The lab is already running. Opening one more shell in it.
  docker exec -it rop-lab bash
  exit /b
)

docker image inspect rop-lab >nul 2>&1
if errorlevel 1 (
  echo [*] Building the lab image. First time only, about 5 minutes.
  docker build -t rop-lab env
  if errorlevel 1 (
    echo [!] Build failed. Check the internet connection and run this file again.
    pause
    exit /b 1
  )
)

rem Remove a stopped leftover container with the same name, if any.
docker rm rop-lab >nul 2>&1

echo [*] Lab shell. The "main" folder is /root/labs/rop1 inside. Type exit to leave.
docker run --rm -it --privileged --hostname rop-lab --name rop-lab -v "%~dp0main:/root/labs/rop1" rop-lab

rem Safety net: put ASLR back to its default in case the cleanup step was skipped.
docker run --rm --privileged rop-lab sh -c "echo 2 > /proc/sys/kernel/randomize_va_space" >nul 2>&1
echo [*] Lab closed. ASLR restored to 2.
pause
