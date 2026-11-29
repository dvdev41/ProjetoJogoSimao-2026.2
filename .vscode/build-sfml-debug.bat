@echo off
setlocal EnableExtensions EnableDelayedExpansion

set "ROOT=%~dp0.."
for %%I in ("%ROOT%") do set "ROOT=%%~fI"
if not defined SFML_LIB_DIR set "SFML_LIB_DIR=%ROOT%\sfml\lib"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo ERRO: vswhere.exe nao encontrado. Instale o Visual Studio Build Tools com C++.
    exit /b 1
)

for /f "usebackq tokens=*" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%I"
if not defined VSINSTALL (
    echo ERRO: ferramentas C++ do Visual Studio nao encontradas.
    exit /b 1
)

set "VCVARS=%VSINSTALL%\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" (
    echo ERRO: ambiente de compilacao x64 do Visual Studio nao encontrado.
    exit /b 1
)
call "%VCVARS%" >nul
if errorlevel 1 exit /b 1

for %%L in (sfml-graphics.lib sfml-window.lib sfml-system.lib) do (
    if not exist "%SFML_LIB_DIR%\%%L" (
        echo ERRO: %%L nao encontrado em "%SFML_LIB_DIR%".
        echo Defina SFML_LIB_DIR para a pasta lib da distribuicao SFML 2.6 para MSVC x64.
        exit /b 1
    )
)

set "OUT=%TEMP%\ProjetoJogoSimaoBuild"
if not exist "%OUT%" mkdir "%OUT%"
set "SOURCES="
for /r "%ROOT%\src" %%F in (*.cpp) do set "SOURCES=!SOURCES! "%%~fF""

pushd "%OUT%"
cl /nologo /EHsc /std:c++14 /Zi /I"%ROOT%\headers" /I"%ROOT%\third_party\SFML\include" !SOURCES! /Fe:main.exe /link /DEBUG /LIBPATH:"%SFML_LIB_DIR%" sfml-graphics.lib sfml-window.lib sfml-system.lib opengl32.lib winmm.lib gdi32.lib
if errorlevel 1 (
    popd
    exit /b 1
)

for %%D in (sfml-graphics-2.dll sfml-window-2.dll sfml-system-2.dll) do (
    if not exist "%ROOT%\third_party\SFML\%%D" (
        echo ERRO: DLL %%D nao encontrada em third_party\SFML.
        popd
        exit /b 1
    )
    copy /y "%ROOT%\third_party\SFML\%%D" "%OUT%\%%D" >nul
)
popd
echo Build concluido: "%OUT%\main.exe"
exit /b 0
