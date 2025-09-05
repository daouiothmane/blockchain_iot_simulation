@echo off
REM IoT Blockchain Security Simulation - Attack Scenarios Runner
REM Based on thesis: "Blockchain for IoT Privacy Protection" by OTHMANE DAOUI
REM Runs 3 attack scenarios for both Traditional and Blockchain security

echo ================================================================
echo IoT Blockchain Security Simulation - Attack Scenarios
echo ================================================================
echo.

REM Create results directory
if not exist "results" mkdir results

echo Starting Traditional Security Attack Scenarios...
echo.

REM Traditional Security Scenarios
echo [1/7] Running Traditional Security - No Attack (Baseline)...
./run -c TraditionalSecurity_NoAttack -r 1
if exist "results/TraditionalSecurity_NoAttack-0.vec" (
    echo    ✓ Traditional Security Baseline completed
) else (
    echo    ✗ Traditional Security Baseline failed
)

echo [2/7] Running Traditional Security - Attack 1 (UDP Flood)...
./run -c TraditionalSecurity_Attack1_Flood -r 1
if exist "results/TraditionalSecurity_Attack1_Flood-0.vec" (
    echo    ✓ Traditional Security Flood Attack completed
) else (
    echo    ✗ Traditional Security Flood Attack failed
)

echo [3/7] Running Traditional Security - Attack 2 (Spoofing)...
./run -c TraditionalSecurity_Attack2_Spoofing -r 1
if exist "results/TraditionalSecurity_Attack2_Spoofing-0.vec" (
    echo    ✓ Traditional Security Spoofing Attack completed
) else (
    echo    ✗ Traditional Security Spoofing Attack failed
)

echo [4/7] Running Traditional Security - Attack 3 (Sniffing)...
./run -c TraditionalSecurity_Attack3_Sniffing -r 1
if exist "results/TraditionalSecurity_Attack3_Sniffing-0.vec" (
    echo    ✓ Traditional Security Sniffing Attack completed
) else (
    echo    ✗ Traditional Security Sniffing Attack failed
)

echo.
echo Starting Blockchain Security Attack Scenarios...
echo.

REM Blockchain Security Scenarios
echo [5/7] Running Blockchain Security - No Attack (Baseline)...
./run -c BlockchainSecurity_NoAttack -r 1
if exist "results/BlockchainSecurity_NoAttack-0.vec" (
    echo    ✓ Blockchain Security Baseline completed
) else (
    echo    ✗ Blockchain Security Baseline failed
)

echo [6/7] Running Blockchain Security - Attack 1 (UDP Flood)...
./run -c BlockchainSecurity_Attack1_Flood -r 1
if exist "results/BlockchainSecurity_Attack1_Flood-0.vec" (
    echo    ✓ Blockchain Security Flood Attack completed
) else (
    echo    ✗ Blockchain Security Flood Attack failed
)

echo [7/7] Running Blockchain Security - Attack 2 (Spoofing)...
./run -c BlockchainSecurity_Attack2_Spoofing -r 1
if exist "results/BlockchainSecurity_Attack2_Spoofing-0.vec" (
    echo    ✓ Blockchain Security Spoofing Attack completed
) else (
    echo    ✗ Blockchain Security Spoofing Attack failed
)

echo [8/8] Running Blockchain Security - Attack 3 (Sniffing)...
./run -c BlockchainSecurity_Attack3_Sniffing -r 1
if exist "results/BlockchainSecurity_Attack3_Sniffing-0.vec" (
    echo    ✓ Blockchain Security Sniffing Attack completed
) else (
    echo    ✗ Blockchain Security Sniffing Attack failed
)

echo.
echo ================================================================
echo All Attack Scenarios Completed!
echo ================================================================
echo.
echo Results saved in 'results/' directory:
echo   - Traditional Security: 4 scenarios (baseline + 3 attacks)
echo   - Blockchain Security: 4 scenarios (baseline + 3 attacks)
echo   - Total: 8 simulation runs
echo.
echo To analyze results, run:
echo   python analyze_results.py --results-dir results
echo.
pause
