@echo off
echo Compiling crackme programs...
echo.

echo [1/6] Compiling crackme_easy.c...
gcc -o "1-Kolay-StringKarsilastirma.exe" crackme_easy.c -m64
if %errorlevel% equ 0 (
    echo     [OK] 1-Kolay-StringKarsilastirma.exe created
) else (
    echo     [ERROR] Failed to compile crackme_easy.c
)

echo.
echo [2/6] Compiling crackme_medium.c...
gcc -o "2-Orta-XORSifreleme.exe" crackme_medium.c -m64
if %errorlevel% equ 0 (
    echo     [OK] 2-Orta-XORSifreleme.exe created
) else (
    echo     [ERROR] Failed to compile crackme_medium.c
)

echo.
echo [3/6] Compiling crackme_hard.c...
gcc -o "3-Zor-SerialKeyValidation.exe" crackme_hard.c -m64
if %errorlevel% equ 0 (
    echo     [OK] 3-Zor-SerialKeyValidation.exe created
) else (
    echo     [ERROR] Failed to compile crackme_hard.c
)

echo.
echo [4/6] Compiling crackme_license_easy.c...
gcc -o "4-Kolay-LisansKontrolu.exe" crackme_license_easy.c -m64
if %errorlevel% equ 0 (
    echo     [OK] 4-Kolay-LisansKontrolu.exe created
) else (
    echo     [ERROR] Failed to compile crackme_license_easy.c
)

echo.
echo [5/6] Compiling crackme_license_medium.c...
gcc -o "5-Orta-TrialSuresi.exe" crackme_license_medium.c -m64
if %errorlevel% equ 0 (
    echo     [OK] 5-Orta-TrialSuresi.exe created
) else (
    echo     [ERROR] Failed to compile crackme_license_medium.c
)

echo.
echo [6/6] Compiling crackme_license_hard.c...
gcc -o "6-Zor-GelismisLisans.exe" crackme_license_hard.c -m64
if %errorlevel% equ 0 (
    echo     [OK] 6-Zor-GelismisLisans.exe created
) else (
    echo     [ERROR] Failed to compile crackme_license_hard.c
)

echo.
echo ================================
echo Compilation complete!
echo ================================
pause
