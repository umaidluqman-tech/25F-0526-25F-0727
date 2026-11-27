@echo off
REM Build the modular DOS platformer; keep mario.asm and all .inc files in this folder.
nasm -f bin -w+all mario.asm -o MARIO.COM
if errorlevel 1 goto build_failed
echo Build successful: MARIO.COM
goto done
:build_failed
echo Build failed. Check the NASM error above.
:done
