module;   // Global Module Fragment

#include <iostream>
#include <sstream>
#include <string>

export module Utility;

export enum CONSTANTS{
	SUCCESS,
	ERROR_RANGE = -1,
	ERROR_CONV = -2
};

export struct RGBpixel{
	int red;
	int green;
	int blue;
};

export using ROW = RGBpixel*;
export using Canvas = ROW*;

export enum ShapeType { 
CIRCLE, 
SQUARE, 
TRIANGLE 
}; 
export enum ArtistType { 
COLOUR, 
BLACK_AND_WHITE, 
GRAYSCALE 
}; 

export ShapeType convToShapeType(std::string strArg) 
{ 
std::stringstream ssConv{strArg}; 
int intTemp = 0; 
ssConv >> intTemp; 
if (ssConv.fail() || intTemp < 0 || intTemp > 2) 
{ 
std::cerr << "ERROR! Could not convert command line argument to a shape type. Terminating." << std::endl; 
exit(ERROR_CONV); 
} 
return static_cast<ShapeType>(intTemp); 
} 
export ArtistType convToArtistType(std::string strArg) 
{ 
std::stringstream ssConv{strArg}; 
int intTemp = 0; 
ssConv >> intTemp; 
if (ssConv.fail() || intTemp < 0 || intTemp > 2) 
{ 
std::cerr << "ERROR! Could not convert command line argument to an artist type. Terminating." << std::endl; 
exit(ERROR_CONV); 
} 
return static_cast<ArtistType>(intTemp); 
} 
