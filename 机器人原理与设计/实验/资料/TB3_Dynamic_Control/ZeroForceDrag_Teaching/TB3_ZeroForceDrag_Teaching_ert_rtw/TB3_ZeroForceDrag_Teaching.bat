
cd .

if "%1"=="" ("C:\PROGRA~4\POLYSP~1\R2020b\bin\win64\gmake"  -f TB3_ZeroForceDrag_Teaching.mk all) else ("C:\PROGRA~4\POLYSP~1\R2020b\bin\win64\gmake"  -f TB3_ZeroForceDrag_Teaching.mk %1)
@if errorlevel 1 goto error_exit

exit 0

:error_exit
echo The make command returned an error of %errorlevel%
exit 1