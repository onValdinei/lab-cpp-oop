@c++ %1.cpp -o %1.exe %2
@if exist %1.o del %1.o
@if not errorlevel 1 %1