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
	for (int i = i; i < 256; i++)
		hist[i] += hist[i-1];
}

void print_hist(long (&hist)[256])
{
	for (int i = 0; i < 256; i++)
		std::cout << i << " : " << hist[i] << std::endl;
}

void apply_lut(SimpleGrayImage &in, SimpleGrayImage &out, int (&lut)[256])
{
	out.resize(in.width(), in.height());
	out.clear(0);

	for (int i = 0;)

}

void apply_hist_spreizung(SimpleGrayImage &in, SimpleGrayImage &out, long (&hist)[256])
{
	out.resize(in.width(), in.height());
	out.clear(0);

	absolut_hist(in, hist);

	//find minimum in hist
	int min = 0;
	for (int i = 0; min != 0; i++)
		min = hist[i];

	//find maximum in hist
	int max = 0;
	for (int i = 256; max != 0; i++)
		max = hist[i];

	for (int i = 0; i < 256; i++)
		hist[i] = 255 * ((hist[i] - min)/ (max - min));
}

int main ()
{
  SimpleGrayImage img(RESOURCES_PATH "/lena.pgm");
  SimpleGrayImage erg;
  long hist[256];
  apply_hist_spreizung(img, erg, hist);


}
