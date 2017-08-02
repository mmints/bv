/* Lösungen zu BV1, WS 2016/17, Blatt 00, Abgabegruppe 'demos'
 *  Teil Nehmer <tnehmer@uni-koblenz.de>
 *  Kommi Litone <kommil@uni-koblenz.de>
 */

#include <iostream>
#include "SimpleImage/SimpleGrayImage.h"

void absolut_hist(SimpleGrayImage &in, long (&hist)[256])
{
	for (int i = 0; i < 256; i++)
		hist[i] = 0;

	for (int i = 0; i < in.height(); i++)
		for (int j = 0; j < in.width(); j++)
			hist[in[i][j]]++;
}

void akku_hist(SimpleGrayImage &in, long (&hist)[256])
{
	absolut_hist(in, hist);
	for (int i = 0; i < 256; i++)
		hist[i] += hist[i-1];
    
}

void print_hist(long (&hist)[256])
{
	for (int i = 0; i < 256; i++)
		std::cout << i << " : " << hist[i] << std::endl;
}

void apply_lut(SimpleGrayImage &in, SimpleGrayImage &out, int (&lut)[256])
{
    int corrlut[256];
    
    for (int k = 0; k < 256; k++)
        corrlut[k] = clampToByte(lut[k]);
    
    for (int i = 0; i < in.height(); i++)
        for (int j = 0; j < in.width(); j++)
            out[i][j] = corrlut[in[i][j]];

}

void hist_min_max(int &min, int &max, long (&hist)[256])
{
    min = 0;
    max = 255;
    
    while (hist[min] <= 0 && min < 255)
        min++;
    
    while (hist[max] <= 0 && max > 0)
        max--;
    
    if(min > max)
        throw "apply_hist_spread: Fatal Error Histogram";
}

void apply_hist_spread(SimpleGrayImage &in, SimpleGrayImage &out, long (&hist)[256])
{
	out.resize(in.width(), in.height());
	out.clear(0);

	absolut_hist(in, hist);

    //Find maximum and minimum of histogram
    int min = 0;
    int max = 255;

    hist_min_max(min, max, hist);
    
    // apply an img
    int lut[256];
    for (int i = 0; i < 256; i++){
        lut[i] = i;
		lut[i] = 255 * (lut[i] - min)/ (max - min);
    }
    
    apply_lut(in, out, lut);
}

void apply_hist_equalization (SimpleGrayImage &in, SimpleGrayImage &out, long (&akk_hist)[256])
{
    out.resize(in.width(), in.height());
    out.clear(0);
    long abs_hist[256];
    akku_hist(in, akk_hist);
    absolut_hist(in, abs_hist);
    
    int min = 0;
    int max = 255;
    
    hist_min_max(min, max, abs_hist);
    
    int lut[256];
    for (int i = 0; i < 256; i++) {
        lut[i] = i;
        lut[i] = max * akk_hist[i];
    }
    apply_lut(in, out, lut);
    
    
}

int main ()
{
    SimpleGrayImage img(RESOURCES_PATH "/lena.pgm");
    SimpleGrayImage erg;
    long hist[256];
    absolut_hist(img, hist);
    print_hist(hist);
    apply_hist_spread(img, erg, hist);
    apply_hist_equalization(img, erg, hist);
    erg.show();


}
