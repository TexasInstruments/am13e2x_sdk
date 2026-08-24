@echo off

set SYSCFG_PATH="C:/ti/sysconfig_1.28.0/sysconfig_cli.bat"
set SDK_ROOT="C:/ti/am13e230x_sdk_26_02_00_04_INT"
set SYSCFG_DIR="syscfg_generated_files"

if not exist "%SYSCFG_PATH%" (
    echo.
    echo Couldn't find Sysconfig Tool %SYSCFG_PATH%
    echo "Update the file located at <sdk path>/tools/keil/sysconfig_<device>.bat"
    echo.
    exit
)

if not exist "%SDK_ROOT%" (
    echo.
    echo Couldn't find SDK %SDK_ROOT%
    echo "Update the file located at <sdk path>/tools/keil/sysconfig_<device>.bat"
    echo.
    exit
)

echo Using Sysconfig Tool from %SYSCFG_PATH%
echo "Update the file located at <sdk path>/tools/keil/syscfg.bat to use a different version"

%SYSCFG_PATH% -o "%SYSCFG_DIR%" -s "%SDK_ROOT%\.metadata\product.json" --compiler keil "%1"