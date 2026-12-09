#include <iostream>
#include <cstdlib>
#include <ctime>

import Utility;
import PixelArtist;
import BWPixelArtist;
import GrayscalePixelArtist;

using namespace std;

int main(int argc, char* argv[]){
	srand(time(nullptr));
	
	// if(argc > 2) {
		// cerr << "Wrong number of argumenhts" << endl;
		// exit(ERROR_RANGE);
	// }
	
	
	
	ArtistType eArtistType = convToArtistType(argv[1]); 
    ShapeType eShapeType = convToShapeType(argv[2]); 
  
    switch(eArtistType) 
    { 
        case COLOUR: 
        { 
            PixelArtist objArtist; 
            objArtist.illustrateShape(eShapeType); 
            std::cout << objArtist.generateImage() << std::endl; 
            break; 
        } 
        case BLACK_AND_WHITE: 
        { 
            BWPixelArtist objArtist; 
            objArtist.illustrateShape(eShapeType); 
            std::cout << objArtist.generateImage() << std::endl; 
            break; 
        } 
        case GRAYSCALE: 
        { 
            GrayscalePixelArtist objArtist; 
            objArtist.illustrateShape(eShapeType); 
            std::cout << objArtist.generateImage() << std::endl; 
            break; 
        } 
    }
	
	return SUCCESS;
}

