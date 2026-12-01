@echo off
setlocal EnableExtensions

set "ROOT=%~dp0.."
for %%I in ("%ROOT%") do set "ROOT=%%~fI"
set "TEST_DIR=%TEMP%\ProjetoJogoSimaoPersistTest"
if not defined SFML_LIB_DIR set "SFML_LIB_DIR=%ROOT%\sfml\bin"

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
if not "%RESULTADO%"=="0" (
    popd
    exit /b %RESULTADO%
)
cl /nologo /EHsc /std:c++14 /I"%ROOT%\headers" /I"%ROOT%\third_party\SFML\include" "%ROOT%\tests\inimigos.cpp" "%ROOT%\src\Entidades\Ente.cpp" "%ROOT%\src\Entidades\Entidade.cpp" "%ROOT%\src\Entidades\Personagens\Personagem.cpp" "%ROOT%\src\Entidades\Personagens\Jogador.cpp" "%ROOT%\src\Entidades\Personagens\Inimigo.cpp" "%ROOT%\src\Entidades\Animacao.cpp" "%ROOT%\src\Gerenciadores\Gerenciador_Grafico.cpp" /Fe:inimigos.exe /link /LIBPATH:"%SFML_LIB_DIR%" sfml-graphics.lib sfml-window.lib sfml-system.lib opengl32.lib winmm.lib gdi32.lib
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
    copy /y "%ROOT%\third_party\SFML\%%D" "%TEST_DIR%\%%D" >nul
)
inimigos.exe
set "RESULTADO=%ERRORLEVEL%"
if not "%RESULTADO%"=="0" (
    popd
    exit /b %RESULTADO%
)
cl /nologo /EHsc /std:c++14 /I"%ROOT%\headers" /I"%ROOT%\src\Fases" /I"%ROOT%\third_party\SFML\include" "%ROOT%\tests\randomizacao.cpp" /Fe:randomizacao.exe
if errorlevel 1 (
    popd
    exit /b 1
)
randomizacao.exe
set "RESULTADO=%ERRORLEVEL%"
popd
exit /b %RESULTADO%
