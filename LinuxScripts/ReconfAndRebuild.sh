set -e

echo ================================
echo Step 1 Reconfigure
echo ================================
cmake --preset linux-amd64-relwithdebinfo

echo ================================
echo Step 2 Final build
echo ================================
cmake --build --preset linux-amd64-relwithdebinfo

echo ================================
echo Build completed successfully
echo ================================
pause
