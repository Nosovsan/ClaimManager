@echo off
setlocal enabledelayedexpansion

echo === Full Deployment Script ===
echo.

set QT_PATH=C:\Qt\6.10.2\mingw_64
set MINGW_PATH=C:\Program Files\JetBrains\CLion 2025.3.2\bin\mingw\bin
set BUILD_DIR=cmake-build-release
set TARGET_DIR=%BUILD_DIR%\dist

REM 1. Сборка проекта
echo Building project...
cd %BUILD_DIR%
cmake --build . --config Release
cd ..

if %errorlevel% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)

REM 2. Создаем структуру
echo Creating directory structure...
mkdir %TARGET_DIR% 2>nul
mkdir %TARGET_DIR%\plugins 2>nul
mkdir %TARGET_DIR%\plugins\platforms 2>nul
mkdir %TARGET_DIR%\plugins\sqldrivers 2>nul
mkdir %TARGET_DIR%\templates 2>nul
mkdir %TARGET_DIR%\data 2>nul

REM 3. Копируем exe
echo Copying executable...
copy %BUILD_DIR%\ClaimsManager.exe %TARGET_DIR%\ >nul

REM 4. Копируем Qt DLL
echo Copying Qt libraries...
copy %QT_PATH%\bin\Qt6Core.dll %TARGET_DIR%\ >nul
copy %QT_PATH%\bin\Qt6Widgets.dll %TARGET_DIR%\ >nul
copy %QT_PATH%\bin\Qt6Gui.dll %TARGET_DIR%\ >nul
copy %QT_PATH%\bin\Qt6Sql.dll %TARGET_DIR%\ >nul

REM 5. Копируем MinGW runtime
echo Copying MinGW runtime...
copy "%MINGW_PATH%\libgcc_s_seh-1.dll" %TARGET_DIR%\ >nul
copy "%MINGW_PATH%\libstdc++-6.dll" %TARGET_DIR%\ >nul
copy "%MINGW_PATH%\libwinpthread-1.dll" %TARGET_DIR%\ >nul

REM 6. Копируем Qt plugins
echo Copying Qt plugins...
copy %QT_PATH%\plugins\platforms\qwindows.dll %TARGET_DIR%\plugins\platforms\ >nul
copy %QT_PATH%\plugins\sqldrivers\qsqlite.dll %TARGET_DIR%\plugins\sqldrivers\ >nul

REM 7. Копируем шаблоны
echo Copying templates...
xcopy templates\* %TARGET_DIR%\templates\ /E /I /Y >nul

REM 8. Создаем run.bat
echo Creating launcher...
(
echo @echo off
echo set PATH=%%~dp0;%%PATH%%
echo start "" "%%~dp0ClaimsManager.exe"
) > %TARGET_DIR%\run.bat

REM 9. Проверка
echo.
echo === Deployment Complete ===
echo Files in %TARGET_DIR%:
dir /b %TARGET_DIR%

echo.
echo To run: %TARGET_DIR%\run.bat
pause