@echo off 
REM Create the bin directory if it doesn't exist 
if not exist "..\bin" mkdir "..\bin" 
REM Create the output directory if it doesn't exist 
if not exist "..\output" mkdir "..\output"
echo Compiling. 
REM Listing the source files individually, in dependency order, prevents 
REM issues that may arise if the compiler reads a file before the module(s) 
REM it imports have themselves been compiled. 
g++ -std=c++20 -fmodules-ts -c Utility.cpp 
g++ -std=c++20 -fmodules-ts -c UJImage.cpp 
g++ -std=c++20 -fmodules-ts -c PixelArtist.cpp 
g++ -std=c++20 -fmodules-ts -c BWPixelArtist.cpp 
g++ -std=c++20 -fmodules-ts -c GrayscalePixelArtist.cpp 
g++ -std=c++20 -fmodules-ts -c main.cpp 
g++ -std=c++20 -fmodules-ts Utility.o UJImage.o PixelArtist.o BWPixelArtist.o GrayscalePixelArtist.o main.o -o ..\bin\main.exe 
echo Cleaning up. 
REM The following command deletes the gcm.cache directory and all its contents 
REM or subdirectories (/s) quietly (/q) 
rmdir /s /q gcm.cache 
del *.o 
echo Testing Colour Artist. 
..\bin\main 0 0 > ..\output\image_colour_circle.ppm 
..\bin\main 0 1 > ..\output\image_colour_square.ppm 
..\bin\main 0 2 > ..\output\image_colour_triangle.ppm 
echo Testing Black and White Artist. 
..\bin\main 1 0 > ..\output\image_bw_circle.pbm 
..\bin\main 1 1 > ..\output\image_bw_square.pbm 
..\bin\main 1 2 > ..\output\image_bw_triangle.pbm 
echo Testing Grayscale Artist. 
..\bin\main 2 0 > ..\output\image_gray_circle.pgm 
..\bin\main 2 1 > ..\output\image_gray_square.pgm 
..\bin\main 2 2 > ..\output\image_gray_triangle.pgm 
echo Images exported successfully. 
pause