module;  // Global Module Fragment

#include <iostream>
#include <sstream>
#include <string>

export module GrayscalePixelArtist;

import Utility;
import UJImage;
import PixelArtist;

using namespace std;

export class GrayscalePixelArtist : public PixelArtist{
	
	private:
	
	public:
	/// constructors
	GrayscalePixelArtist();  // default constructor
	~GrayscalePixelArtist();  // destructor
	
	string generateImage() const;
	
	double getPixelAverage(RGBpixel color) const;
};

GrayscalePixelArtist::GrayscalePixelArtist()
   : PixelArtist()
{
	// just pasting the base class constructor here
}

double GrayscalePixelArtist::getPixelAverage(RGBpixel color) const
{
	return ((color.red + color.green + color.blue) / 3);
}

string GrayscalePixelArtist::generateImage() const
{
	stringstream ssPGM;
	//Image header 
	ssPGM << "P2" << endl
	      << _image->getCols() << " " << _image->getRows() << endl
		  << 255 << endl;
		  
		  for(int r = 0, rows = _image->getRows(); r < rows; r++) {
			  for(int c = 0, cols = _image->getCols(); c < cols; c++) {
				  ssPGM << getPixelAverage(_image->getPixel(r, c)) << " ";
			  }
			  ssPGM << endl;
		  }
		  
		  return ssPGM.str();
}

GrayscalePixelArtist::~GrayscalePixelArtist()
{
	// release memory
}

