:: This is a very basic example script for automating the build process with
:: clang on mingw64.

set INPUT=main

luajit -bXd -n main %INPUT%.lua include/lua_main.h
clang -Iinclude src/main.c lua51.dll -o main.exe