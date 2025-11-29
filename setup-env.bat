@echo off
setlocal

echo Setup for MagicWorlds environment variables. Check the data that is on the Epic Games Developer Portal.

echo.

set /p appId=Application ID:
set /p clientId=Prod Client ID:
set /p clientSecret=Prod Client Secret:
set /p devClientId=Dev Client ID (DevAuthTool):
set /p devClientSecret=Dev Client Secret (DevAuthTool):
set /p deploymentId=Deployment ID:
set /p sandboxId=Sandbox ID:

echo Check if everything is right:

echo.

echo Application ID: %appId%
echo Prod Client ID: %clientId%
echo Prod Client Secret: %clientSecret%
echo Dev Client ID (DevAuthTool): %devClientId%
echo Dev Client Secret (DevAuthTool): %devClientSecret%
echo Deployment ID: %deploymentId%
echo Sandbox ID: %sandboxId%
echo.
echo If something is not right, please close the terminal and open the script again. Otherwise, press any key to finish the setup and register the env variables. 

pause

echo.
echo Setting up environment variables...
echo.

setx MW_APPLICATION_ID "%appId%"
setx MW_CLIENT_ID "%clientId%"
setx MW_CLIENT_SECRET "%clientSecret%"
setx MW_DEV_CLIENT_ID "%devClientId%"
setx MW_DEV_CLIENT_SECRET "%devClientSecret%"
setx MW_DEPLOYMENT_ID "%deploymentId%"
setx MW_SANDBOX_ID "%sandboxId%"

echo.
echo Variables set up. Please open another terminal to use the variables.
pause