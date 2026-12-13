@echo off
setlocal
set "BUNDLED=%USERPROFILE%\.cache\codex-runtimes\codex-primary-runtime\dependencies\python\python.exe"
if defined AHC_PYTHON (
  "%AHC_PYTHON%" -X utf8 "%~dp0tools\bundle.py" %*
) else if exist "%BUNDLED%" (
  "%BUNDLED%" -X utf8 "%~dp0tools\bundle.py" %*
) else (
  where py.exe >nul 2>&1
  if errorlevel 1 (
    python -X utf8 "%~dp0tools\bundle.py" %*
  ) else (
    py -3 -X utf8 "%~dp0tools\bundle.py" %*
  )
)
exit /b %errorlevel%
