@echo off
for /f "tokens=1,2 delims==" %%a in (.env) do set %%a=%%b

cmake -S . -B %BUILD_DIR% -DCMAKE_BUILD_TYPE=%BUILD_TYPE%
cmake --build %BUILD_DIR% -j