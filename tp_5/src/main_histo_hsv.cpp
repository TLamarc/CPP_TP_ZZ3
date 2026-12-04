#include <sstream>

#define cimg_display 0
#include <CImg.h>

#include <histogramme.hpp>

using Image = cimg_library::CImg<float>;

void histoHsv(Image const& img, int nbClasses) {
	// canal 0 : H (hue, teinte) dans [0, 360]
	// canal 1 : S (saturation) dans [0, 1]
	// canal 2 : V (value, valeur) dans [0, 1]
	Image hsv = img.get_RGBtoHSV();
	Histogramme<> h(0.0, 360.0, nbClasses);

    for (int y = 0; y < hsv.height(); ++y) {
        for (int x = 0; x < hsv.width(); ++x) {

            double teinte = hsv(x, y, 0, 0);
            double saturation = hsv(x, y, 0, 1);

            if (saturation != 0) {
                h.ajouter(teinte);
            }
        }
    }

	// Image 500×500×1 pixels (CImg permet des images 3 dimensions, on met 1 pour la profondeur)
	// avec 3 canaux pour la couleur : H, S, V
	Image out(500, 500, 1, 3);

	out.HSVtoRGB();
	out.save("histogram.bmp");
} 

int main(int argc, char** argv) {
	std::string filename = "assets/logo_google.bmp";
	int nbClasses = 12;

	if(argc >= 2) filename = argv[1];
	if(argc >= 3) std::istringstream{argv[2]} >> nbClasses;

	Image img(filename.c_str());

	histoHsv(img, nbClasses);
}
