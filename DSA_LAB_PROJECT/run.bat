@echo off
echo ====================================================
echo   Graph-Based Fraud Detection - One-Click Runner
echo ====================================================

echo [1/3] Compiling C++17 Fraud Detector...
g++ -O2 -std=c++17 cpp/main.cpp -o cpp/fraud_detector.exe
if %errorlevel% neq 0 (
    echo ERROR: g++ compilation failed. Ensure MinGW g++ is installed and in PATH.
    pause
    exit /b %errorlevel%
)

echo [2/3] Running Full Detection Pipeline...
python run_all.py
if %errorlevel% neq 0 (
    echo ERROR: Pipeline execution failed.
    pause
    exit /b %errorlevel%
)

echo [3/3] Launching Streamlit GUI...
python -m streamlit run gui/app.py
