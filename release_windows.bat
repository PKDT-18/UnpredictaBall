
@echo off
setlocal

REM UnpredictaBall - Windows Release Build

set PROJECT_NAME=UnpredictaBall
set PROJECT_DIR=%~dp0
set BUILD_DIR=%PROJECT_DIR%build\%PROJECT_NAME%_win

set PATH=C:\raylib\w64devkit\bin;%PATH%

cd /d "%PROJECT_DIR%"

REM Clean previous build files using Windows commands
del /Q src\*.o 2>nul
del /Q src\screens\*.o 2>nul
del /Q *.o 2>nul

REM Build project in RELEASE mode
mingw32-make.exe PLATFORM=PLATFORM_DESKTOP BUILD_MODE=RELEASE

if errorlevel 1 goto error

REM Recreate release directory
if exist "%BUILD_DIR%" rd /s /q "%BUILD_DIR%"
mkdir "%BUILD_DIR%"

REM Copy executable and resources
copy /Y "%PROJECT_DIR%%PROJECT_NAME%.exe" "%BUILD_DIR%\"

if errorlevel 1 goto error

xcopy /E /I /Y "%PROJECT_DIR%resources" "%BUILD_DIR%\resources"

if errorlevel 2 goto error

echo.
echo Release build completed successfully!
echo Output: %BUILD_DIR%
goto end

:error
echo.
echo Release build failed. Check the errors above.
exit /b 1

:end
endlocal
