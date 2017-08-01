/* Lösungen zu BV1, WS 2016/17, Blatt 00, Abgabegruppe 'demos' 
 *  Teil Nehmer <tnehmer@uni-koblenz.de>
 *  Kommi Litone <kommil@uni-koblenz.de>
 */

#include <iostream>
#include "SimpleImage/SimpleGrayImage.h"

void binarize (const SimpleGrayImage &in, SimpleGrayImage &out)
{
  out.resize(in.width(), in.height());
  for (int i = 0; i < in.height(); i++)
    for (int j = 0; j < in.width(); j++)
      out[i][j] = (in[i][j] > 127) ? 255 : 0;
}

int main ()
{
  std::cout << "Hello world!" << std::endl;

  SimpleGrayImage img(RESOURCES_PATH "/lena.pgm");
  SimpleGrayImage erg;
  binarize (img, erg);
  erg.show();

  for (int i = 3; i > 0; i--)
    std::cout << i << "  ";
  std::cout << "Fertig." << std::endl;
}
