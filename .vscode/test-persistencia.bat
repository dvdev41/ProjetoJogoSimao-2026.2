@echo off
setlocal EnableExtensions

set "ROOT=%~dp0.."
for %%I in ("%ROOT%") do set "ROOT=%%~fI"
set "TEST_DIR=%TEMP%\ProjetoJogoSimaoPersistTest"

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

call "%VSINSTALL%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist "%TEST_DIR%" mkdir "%TEST_DIR%"

pushd "%TEST_DIR%"
cl /nologo /EHsc /std:c++14 /I"%ROOT%\headers" "%ROOT%\tests\persistencia.cpp" "%ROOT%\src\Gerenciadores\Gerenciador_Persistencia.cpp" "%ROOT%\src\Entidades\Animacao.cpp" /Fe:persistencia.exe
if errorlevel 1 (
    popd
    exit /b 1
)
persistencia.exe
set "RESULTADO=%ERRORLEVEL%"
popd
exit /b %RESULTADO%
