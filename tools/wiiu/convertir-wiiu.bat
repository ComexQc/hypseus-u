@echo off
rem Glisse ce fichier dans ton dossier Hypseus Singe (Singe1 ou Singe2), puis :
rem   convertir-wiiu.bat Maddog_HD CP_HD
powershell -ExecutionPolicy Bypass -File "%~dp0convertir-wiiu.ps1" %*
pause
