@echo off
setlocal enabledelayedexpansion

echo Running script to start DevAuthTool. (This just works with you have the environment variables setup with setup-env.bat)

:: Player token
:: set DEV_TOKEN=player1

:: Path to DevAuthTool (the one here is from my PC, please change to where your auth tool is on your pc)
set DEVAUTH_PATH="C:\cpp-libs\EOS-SDK-47370208-Release-v1.18.1.2\SDK\Tools\EOS_DevAuthTool-win32-x64-1.2.1\EOS_DevAuthTool.exe"

:: ==========================
:: EXECUTAR
:: ==========================

:: echo Iniciando DevAuthTool com token: %DEV_TOKEN%
%DEVAUTH_PATH% ^
-productid=%MW_APPLICATION_ID% ^
-sandboxid=%MW_SANDBOX_ID% ^
-deploymentid=%MW_DEPLOYMENT_ID% ^
-clientid=%MW_DEV_CLIENT_ID% ^
-clientsecret=%MW_DEV_CLIENT_SECRET%
:: -devauthtoken=%DEV_TOKEN%

pause