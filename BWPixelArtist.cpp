module;  // Global Module Fragment

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

export module BWPixelArtist;

import Utility;
import UJImage;
import PixelArtist;

using namespace std;

export class BWPixelArtist : public PixelArtist{
	
	private:
	
	public:
	/// constructors
	BWPixelArtist();  // default constructor
	~BWPixelArtist();  // destructor
	
	string generateImage() const;
	
	int IsWhiteOrBlack(RGBpixel color) const;
	bool isWhite(RGBpixel recPixel) const;
};

BWPixelArtist::BWPixelArtist()
   : PixelArtist()
{
	// just pasting the base class constructor here
}

// int BWPixelArtist::IsWhiteOrBlack(RGBpixel color) const
// {
     // int randomInt = rand() % 1;
     
    // if(randomInt == 0) {
		// color = {0, 0, 0};
		// return color.red + color.green + color.blue;
	// }else {
		// color = {0, 0, 255};
		// return color.red + color.green + color.blue;
	// }	 
// }

// string BWPixelArtist::generateImage() const
// {
	// stringstream ssPBM;
	
	// ssPBM << "P1" << endl
	      // << _image->getRows() << " " << _image->getCols() << endl;
		  
		  // for(int r = 0, rows = _image->getRows(); r < rows; r++) {
			  // for(int c = 0, cols =_image->getCols(); c < cols; c++) {
				  // ssPBM << IsWhiteOrBlack(_image->getPixel(r, c)) << " ";
			  // }
			  // ssPBM << endl;
		  // }
		  
		  // return ssPBM.str();
// }

  
string BWPixelArtist::generateImage() const 
{ 
    stringstream ssPBM; 
    // Image header. P1 PBM images have no maximum value line. 
    ssPBM << "P1" << endl 
          << _image->getCols() << ' ' <<  _image->getRows() << std::endl; 
    // Image body. 
    for(int r = 0; r < _image->getRows(); r++) 
    { 
        for(int c = 0; c < _image->getCols(); c++) 
        { 
            ssPBM << (isWhite(_image->getPixel(r, c)) ? 0 : 1) << ' '; 
        } 
        ssPBM << endl; 
    } 
    return ssPBM.str(); 
} 
  
bool BWPixelArtist::isWhite(RGBpixel recPixel) const 
{ 
    return (recPixel.red == 255) && (recPixel.green == 255) && (recPixel.blue == 255); 
} 
 

BWPixelArtist::~BWPixelArtist()
{
	// release memory
}