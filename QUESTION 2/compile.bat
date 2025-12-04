@echo off
REM Compilation script for JSON Parser programs

echo ================================================
echo JSON Parser - Compilation Script
echo ================================================
echo.

REM Check for GCC
where gcc >nul 2>&1
if %errorlevel% == 0 (
    echo Using GCC compiler...
    echo.
    echo Compiling main_simple.c...
    gcc -o program1.exe main_simple.c
    if %errorlevel% == 0 (
        echo Success: program1.exe created
    ) else (
        echo Error compiling main_simple.c
    )
    echo.
    echo Compiling main_advanced.c...
    gcc -o program2.exe main_advanced.c
    if %errorlevel% == 0 (
        echo Success: program2.exe created
    ) else (
        echo Error compiling main_advanced.c
    )
    goto :test
)

REM Check for MSVC
where cl >nul 2>&1
if %errorlevel% == 0 (
    echo Using Microsoft Visual C++ compiler...
    echo.
    echo Compiling main_simple.c...
    cl main_simple.c /Fe:program1.exe
    if %errorlevel% == 0 (
        echo Success: program1.exe created
    ) else (
        echo Error compiling main_simple.c
    )
    echo.
    echo Compiling main_advanced.c...
    cl main_advanced.c /Fe:program2.exe
    if %errorlevel% == 0 (
        echo Success: program2.exe created
    ) else (
        echo Error compiling main_advanced.c
    )
    goto :test
)

echo ERROR: No C compiler found!
echo.
echo Please install one of the following:
echo   - GCC (MinGW for Windows)
echo   - Microsoft Visual C++ (MSVC)
echo.
echo Or compile manually with your compiler
goto :end

:test
echo.
echo ================================================
echo Running Tests
echo ================================================
echo.
if exist program1.exe (
    echo Testing program1.exe:
    echo ----------------------------
    program1.exe
    echo.
)
if exist program2.exe (
    echo Testing program2.exe:
    echo ----------------------------
    program2.exe
    echo.
)

:end
echo.
echo ================================================
echo Compilation complete!
echo ================================================
pause
