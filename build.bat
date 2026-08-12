@echo off
setlocal enabledelayedexpansion

:: --- Configuration ---
set LOG_FILE=build_log.txt
set EXE_NAME=MedievalGame.exe
:: ---------------------

echo Compiling...

:: 1. Write the starting header and timestamp to the log (appending)
echo ================================================== >> %LOG_FILE%
echo Date/Time: %date% %time% >> %LOG_FILE%

:: 2. Capture the exact start time
for /f %%a in ('powershell -Command "(Get-Date).TimeOfDay.TotalSeconds"') do set START_TIME=%%a

:: ==================================================
:: 3.a. AUTO-GENERATE UMBRELLA HEADERS
:: ==================================================
:: 3.a.i. View Files
set "UMBRELLA_FILE_VIEW=include\all_view.h"

:: Write guard and header comment
echo #pragma once > "%UMBRELLA_FILE_VIEW%"
echo // AUTO-GENERATED FILE - DO NOT EDIT MANUALLY >> "%UMBRELLA_FILE_VIEW%"
echo. >> "%UMBRELLA_FILE_VIEW%"

:: Loop through all files matching view_*.h in the include folder
for %%F in (include\view_*.h) do (
    :: Exclude all_view.h itself so it doesn't self-include
    if /I not "%%~nxF"=="all_view.h" (
        echo #include "%%~nxF" >> "%UMBRELLA_FILE_VIEW%"
    )
)
:: 3.a.ii. Update Files
set "UMBRELLA_FILE_UPDATE=include\all_update.h"

:: Write guard and header comment
echo #pragma once > "%UMBRELLA_FILE_UPDATE%"
echo // AUTO-GENERATED FILE - DO NOT EDIT MANUALLY >> "%UMBRELLA_FILE_UPDATE%"
echo. >> "%UMBRELLA_FILE_UPDATE%"

:: Loop through all files matching view_*.h in the include folder
for %%F in (include\update_*.h) do (
    :: Exclude all_update.h itself so it doesn't self-include
    if /I not "%%~nxF"=="all_update.h" (
        echo #include "%%~nxF" >> "%UMBRELLA_FILE_UPDATE%"
    )
)
:: 3.a.iii. Building Files
set "UMBRELLA_FILE_BUILDING=include\all_building.h"

:: Write guard and header comment
echo #pragma once > "%UMBRELLA_FILE_BUILDING%"
echo // AUTO-GENERATED FILE - DO NOT EDIT MANUALLY >> "%UMBRELLA_FILE_BUILDING%"
echo. >> "%UMBRELLA_FILE_BUILDING%"

:: Loop through all files matching view_*.h in the include folder
for %%F in (include\building_*.h) do (
    :: Exclude all_building.h itself so it doesn't self-include
    if /I not "%%~nxF"=="all_building.h" (
        echo #include "%%~nxF" >> "%UMBRELLA_FILE_BUILDING%"
    )
)
:: ==================================================

:: 3.b. EXECUTE YOUR COMPILE COMMAND HERE
:: (Update this line with your actual source files like play.cpp src\*.cpp)
g++ play.cpp src\*.cpp -o %EXE_NAME% -I include -std=c++20 > temp_errors.log 2>&1
set BUILD_STATUS=%ERRORLEVEL%

:: 4. Capture the exact end time and calculate duration
for /f %%a in ('powershell -Command "(Get-Date).TimeOfDay.TotalSeconds"') do set END_TIME=%%a
for /f %%a in ('powershell -Command "[math]::Round(%END_TIME% - %START_TIME%, 3)"') do set DURATION=%%a

:: 5. Log the time taken
echo Compile Time: %DURATION% seconds >> %LOG_FILE%

:: 6. Handle Success vs Failure
if %BUILD_STATUS% equ 0 (
    echo Status: SUCCESS >> %LOG_FILE%
    
    :: Get the file size in bytes
    for %%I in (%EXE_NAME%) do set FILE_SIZE_BYTES=%%~zI
    
    :: Calculate the file size in Megabytes (MB) using PowerShell
    for /f %%a in ('powershell -Command "[math]::Round(!FILE_SIZE_BYTES! / 1048576, 2)"') do set FILE_SIZE_MB=%%a
    
    echo Output File: %EXE_NAME% >> %LOG_FILE%
    :: Note: The parentheses around the MB value are escaped with ^ so they don't break the IF block
    echo File Size: !FILE_SIZE_BYTES! bytes ^(!FILE_SIZE_MB! MB^) >> %LOG_FILE%
    
    echo Compilation Successful! [%DURATION%s]
) else (
    echo Status: FAILED >> %LOG_FILE%
    echo Errors: >> %LOG_FILE%
    
    :: Append the contents of the error log to the main log file
    type temp_errors.log >> %LOG_FILE%
    
    echo Compilation Failed. [%DURATION%s] Check %LOG_FILE% for details.
    
    :: Print errors to the console so you can still see them immediately
    type temp_errors.log
)

echo. >> %LOG_FILE%

:: Clean up the temporary error capture file
if exist temp_errors.log del temp_errors.log

endlocal
