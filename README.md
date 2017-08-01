## Bildverarbeitung

### Statistik ausrechnen

#### Mittelwert
Man rechnet die Summe aller Werte der Pixel aus und Teilt diese anschließend durch die gesamte Pixelzahl.

$$\mu := \frac{1}{|Loc|} \cdot \sum_{p \epsilon Loc} I(p)$$

#### Standardabweichung
Die Standardabweichung gibt an, wie weit auseinander die Werte der Pixel sind.

#### Varianz
Die Varianz ist das Quadrat der Standardabweichung und berechnet sich folgender maßen:

$$\sigma^2 := \frac{1}{|Loc|} \cdot \sum_{p \epsilon Loc} (I(p) - \mu)^2 $$

---
Beim Programmieren muss man umbedingt darauf achten, dass man einen Wertebereich wählt, der groß genug ist, z.B. ``double``.
```cpp
int N = img.width() * img.height;
double sum = 0.0;
double sumq = 0.0;

for (int i = 0; ...){
	for (int j = 0; ...){
    	int val = img[i][j];
        sum += val;
        sumq += val * val;
    }
}

double mu = N / sum;
double var = sumq / N - mu * mu;
double std_dev = sqrt(var);
```

#### Sum of Squared Differences (SSD)
```cpp
float ssd(const SimpleGrayImage &in1, const SimpleGrayImage &in2)
{
	if (in1.height() != in2.height() || in1.width() != in2.width())
 		throw "ssd: Bilder müssen gleiche Größe haben";

	float sum = 0.0;
	
    for (int i = 0; i < in1.height(); i++) {
		for (int j = 0; j < in1.width(); j++) {
			float dif = in1[i][j] - in2[i][j];
			sum += dif * dif;
		}
	}
return sum;
```

### Histogramme

```cpp
void historam (const SimpleGrayImage &img, long (&tab)[256])
{
	for ( int k = 0; k < 256; k++){
    	tab[k] = 0; // Tabellen clearen
    }
    
    for (int i = 0;...){
    	for (int j = 0;...){
        	tab[img[i][j]] ++;
        }
    }
}
```

#### Histogrammspreizung

```cpp
void hist_spread_lut(const long (&hist)[256], int (&lut)[256])
{
	int min = 0;
    int max = 255;
    
    while (hist[min] <= 0 && min < 255){
    	min++; //Rutsche von unten an minimum ran
	}
    while (hist[max] <= 0 && max > 0){
    	max--; //Rutsche von oben an max ran
    }
    
    if (min > max) throw std::runtime_error;
    
	for (int i = 0; i < 256; i++){
	      lut[i] = 255 * (i - min)/(max - min);
	}
}
```


### Look Up Tabellen (LUT)
In Look-Up-Tabellen werden werte gespeichert um ein Program effektiver zu machen. So muss man z.b. nich bei Iterieren über ein Bild für jedes Pixel auf neue eine Funktion berechnen sonder kann einfach in der Tabelle "nachschauen".

Das hat vor allem bei Histogrammen einen großen Mehrwert!

```cpp
void apply_lut(const SimpleGrayImage &in, SimpleGrayImage &out, int (&lut) [256])
{
	out.resize(in.width(), in.height());
	out.clear();

	for (int i = 0; i < in.height(); i++)
	{
		for (int j = 0; j < in.width(); j++)
		{
			out[i][j] = lut[in[i][j]];
		}
	}
}

```


### Filter Generieren

#### Mittelwertfilter

So lässt sich ein Mittelwertfilter generieren:

```cpp
void genMeanKernel (int n, SimpleFloatImage &kern)
{
	if (n % 2 != 1) throw std::runtime_error ("n muss ungerade sein");
    kern.resize(n, n);
    kern.clear(1.0/(n*n));
}
```
So ergibt sich beispielsweise ein 3 x 3 Mittelwertfilter mit 9 Einträgen je mit dem Wert 1/9.


#### Binomialfilter

Zur Berechnung eines Binomialfilters muss man die Binomialkoeffizienten ausrechnen. Im Codebeispiel passiert dies durch eine Hilfsfunktion, die die Ungeraden Zeilen des pacalischen Dreiecks zurück gibt

```cpp
void binom_mask(SimpleFloatImage &bmask, int mrad)
{
  int mwid = 2*mrad + 1;
  int pascal[100];
  if (mrad < 1 || mwid > 33) // integer overflow in pascal_zeile ab mwid=35
    throw "binom_mask: mrad zu groß oder < 1";
  bmask.resize(mwid, mwid); // bmask MUSS diese Größe bekommen
  pascal_zeile(pascal, mwid);
  double sum = pow(2.0, 2*(mwid-1)); // kann man so ausrechnen ...
  for (int i = 0; i < mwid; i++)
    for (int j = 0; j < mwid; j++) {
      double val = pascal[i] * double(pascal[j]);
      bmask[i][j] = val / sum;   // Normalisieren, damit die Gesamt-Summe 1 ist
    }
}
```

### Randbehandlung

### Separable Filter anwenden

In diesem Code ist eine Randbehandlung bereits integriert:
```cpp
void sepFilter2(const SimpleGrayImage &in,
				SimpleFloatImage &out,
				const std::vector<float> &maskH,
				const std::vector<float> &maskV)
{
	if ((maskH.size() % 2) == 0)
    	throw std::runtime_error("kantenläne muss ungerade sein");
	if (maskH.size() != maskV.size())
    	throw std::runtime_error("Maske muss quadratisch sein");

	out.resize(in.width(), in.height());
	out.clear(255);

	SimpleFloatImage temp(in.width(), in.height());
	temp.clear(255);

	// Radius der Maske setzen
	int r = (maskH.size() - 1) / 2;

	// Ergebnis, dass nach anwendung der Maske auf den jeweiligen pixel geschrieben wird
	double pixelValue = 0;

	//hilfsvariablen zum positionieren der Maske auf dem Bild
	int n = 0;
	int m = 0;

	//hilfsvariablen zur behandlung des randes
	int my = 0;
	int nx = 0;

	//Horizontalen Kern anwenden
	for (int i = 0; i < in.height(); i++)
	{
			for (int j = 0; j < in.width(); j++)
			{
				pixelValue = 0;
				n = i - r;
				for (int x = 0; x < maskH.size(); x++)
				{
					nx = n + x;

					if(nx < 0)
					{
						nx = -nx;
					}
					else if (nx >= in.height())
					{
						nx = (2 * in.height()) -nx -r;
					}
					m = j - r;
					pixelValue += in[nx][j] * maskH[x];
				}
				temp[i][j] = pixelValue;

			}
	}
	//Vertikalen Kern anwenden
	for (int i = 0; i < in.height(); i++)
	{
			for (int j = 0; j < in.width(); j++)
			{
				pixelValue = 0;
				m = j - r;
				for (int y = 0; y < maskV.size(); y++)
				{
					my = m + y;

					if (my < 0)
					{
						my = -my;
					}

					else if (my >= in.width())
					{
						my = (2 * in.width()) -my -r;
					}
					pixelValue += temp[i][my] * maskV[y];
				}

				out[i][j] = pixelValue;
			}
	}

}

```

### Sobel

Es gibt 2 Sobeloperatioren, einen zur Vertikalen Kantendedektion und einen zur Horizontalen.
Diese sehen folgendermaßen aus:

$$

S_v = 
\begin{pmatrix}
-1 & 0 & 1 \\
-2 & 0 & 2 \\
-1 & 0 & 1
 \end{pmatrix}
 , 
S_h = 
\begin{pmatrix}
-1 & -2 & -1 \\
0 & 0 & 0 \\
1 & 2 & 1
 \end{pmatrix}
$$

Diese lassen sich auf diese 1D-Vekotoren zurückführen und somit separieren:
$$
x = (-1, 0, 1)
$$
$$
y = (1, 2, 1)
$$
---
Nachdem man für beide Richtungen die Sobeloperatoren auf einem Bild durchgeführt hat, kann man die beiden daraus resultierenden Bilder miteinander verrechnen.

Um die ergebnissbilder darzustellen müssen diese mit ``copyToGray()`` zu Grauwertbildern umgewandelt werden!

#### Gradientenstärke

Man muss jedeglich die beiden Ergebnissbilder miteinander "addieren".
```cpp
void city_strength(const SimpleFloatImage &sobx, const SimpleFloatImage &soby, SimpleFloatImage &str)
{
	str.resize(soby.width(), soby.height());
	for (int i = 0; i < str.height(); i++)
	{
		for (int j = 0; j < str.width(); j++)
		{
            // Formel aus dem Priesebuch
            str[i][j] = abs(sobx[i][j]) + abs(soby[i][j]);
        }
	}
}
```

#### Gradientenrichtung
```cpp
void grad_dir(const	SimpleFloatImage &sobx,
					const SimpleFloatImage &soby,
                	SimpleGrayImage &dir)
{
    dir.resize(sobx.width(), sobx.height());
    
    for (int i = 0; i < soby.height(); i++)
    {
        for (int j = 0; j < soby.width(); j++)
        {
            // Formel aus dem Priesebuch
            dir[i][j] = clampToByte((atan2(soby[i][j], sobx[i][j])*90)/M_PI+90);
        }
    }  
}

```

### Morphologie
In der Morphologie wird mit Strukturelementen gearbeitet. Diese sind eine Art Markerfilter mit denen die über das Bild gegangen wird und die Erosion, bzw. Dilatation berechnet wird.

In der Regel wird schwarz (0) als Hintergrund und Weiß (255) als Vordergrund in einem Bild gesehen.

#### Dilatation
Die Dilatation vergrößert Bildobjekte, d.h. sie macht die weißen Bereiche Größer.

```cpp
void dilatation (const SimpleGrayImage &inImg, const SimpleGrayImage &inSE, SimpleGrayImage &outImg)
{
    outImg.resize(inImg.width(), inImg.height());
    outImg.clear();
    
    //hilfsvariablen zum positionieren der Maske auf dem Bild
    int n = 0;
    int m = 0;
    
    //hilfsvariablen zur behandlung des randes
    int my = 0;
    int nx = 0;
    
    // Ergebnis, dass nach anwendung der Maske auf den jeweiligen pixel geschrieben wird
    int pixelValue;
    
    // Radius der Maske setzen
    int r = (inSE.width() - 1) / 2;
    
    
    for (int i = 0; i < inImg.height(); i++)
    {
        for (int j = 0; j < inImg.width(); j++)
        {
            pixelValue = 0;
            //"positionieren" der Maske und iterieren über die maske
            n = i - r;
            for (int x = 0; x < inSE.width(); x++)
            {
                nx = n + x;
                
                // Behandlung der randfaelle
                if(nx < 0)
                {
                    nx = 0;
                }
                else if (nx >= inImg.height())
                {
                    nx = 0;
                }
                m = j - r;
                
                for (int y = 0; y < inSE.height(); y++)
                {
                    my = m + y;
                    
                    if (my < 0)
                    {
                        my = 0;
                    }
                    
                    else if (my >= inImg.width())
                    {
                        my = 0;
                    }
                    if (inImg[nx][my] == 255 && inSE[x][y] == 1)
                    {
                        pixelValue = 255;
                        break;
                    }
                }
            }
            outImg[i][j] = pixelValue;
        }
    }

}


```

#### Erosion
Die Erosion verkleinert die weißen Bereiche.

```cpp
void erosion (const SimpleGrayImage &inImg, const SimpleGrayImage &inSE, SimpleGrayImage &outImg)
{
    outImg.resize(inImg.width(), inImg.height());
    outImg.clear();
    
    //hilfsvariablen zum positionieren der Maske auf dem Bild
    int n = 0;
    int m = 0;
    
    //hilfsvariablen zur behandlung des randes
    int my = 0;
    int nx = 0;
    
    // Ergebnis, dass nach anwendung der Maske auf den jeweiligen pixel geschrieben wird
    int pixelValue;
    
    // Radius der Maske setzen
    int r = (inSE.width() - 1) / 2;
    
    
    for (int i = 0; i < inImg.height(); i++)
    {
        for (int j = 0; j < inImg.width(); j++)
        {
            pixelValue = 255;
            //"positionieren" der Maske und iterieren über die maske
            n = i - r;
            for (int x = 0; x < inSE.width(); x++)
            {
                nx = n + x;
                
                // Behandlung der randfaelle
                if(nx < 0)
                {
                    nx = 0;
                }
                else if (nx >= inImg.height())
                {
                    nx = 0;
                }
                m = j - r;
                
                for (int y = 0; y < inSE.height(); y++)
                {
                    my = m + y;
                    
                    if (my < 0)
                    {
                        my = 0;
                    }
                    
                    else if (my >= inImg.width())
                    {
                        my = 0;
                    }
                    if (inImg[nx][my] == 0 && inSE[x][y] == 1)
                    {
                        pixelValue = 0;
                        break;
                    }
                }
            }
            outImg[i][j] = pixelValue;
        }
    }
}

```

#### Öffnen und Schließen
Zu öffnen und schließen muss man das Struckturelement um den Mittelpunkt spiegeln:
```cpp
SimpleGrayImage pointReflection(const SimpleGrayImage &matrix)
{
    if ((matrix.width() % 2) == 0) throw std::runtime_error("kantenläne muss ungerade sein");
    if (matrix.width() != matrix.height()) throw std::runtime_error("Maske muss quadratisch seinS");
    
    // hilfsvariable um nullpunkt in die mitte der Matrix zetzen setzte
    int zero = (matrix.height() - 1) / 2;
    
    // gespielgelte matrix
    SimpleGrayImage result;
    result.resize(matrix.width(), matrix.height());
    int i_r;
    int j_r;
    
    // spiegeln
    for (int i = 0; i < matrix.height(); i++)
    {
        for (int j = 0; j < matrix.width(); j++)
        {
            i_r = i - zero;
            j_r = j - zero;
            i_r *= -1;
            j_r *= -1;
            i_r += zero;
            j_r += zero;
            
            result[i_r][j_r] = matrix[i][j];
        }
    }
    return result;
}

```

##### Öffnen
Öffnen entfernt kleine Störungen zwischen zwei Objekten des Vordergrundes.
B: Bild
S: Strukturelement
$$ 
öffnen = dilatation(erosion(B,S), S^\uparrow)
$$
```cpp
void opening (const SimpleGrayImage &inImg, const SimpleGrayImage &inSE, SimpleGrayImage &outImg)
{
    SimpleGrayImage tempImg;
    
    erosion(inImg, inSE, tempImg);
    dilatation(tempImg, pointReflection(inSE), outImg);
}
```

##### Schließen
Schließen schließt Lücken in Objekten und verschmilzt benachbarte Vordergrundobjekte.
B: Bild
S: Strukturelement
$$ 
öffnen = erosion(dilatation(B,S), S^\uparrow)
$$
```cpp
void closeing (const SimpleGrayImage &inImg, const SimpleGrayImage &inSE, SimpleGrayImage &outImg)
{
    SimpleGrayImage tempImg;
    
    dilatation(inImg, inSE, tempImg);
    erosion(tempImg, pointReflection(inSE), outImg);
}
```

#### Morphologischer Gradient

Viel kann man nicht sagen:

B: Bild
S: Strukturelement
$$ 
gradient = dilatation(B, S) - erosion(B,S)
$$
```cpp
void morphGradient (const SimpleGrayImage &inImg, const SimpleGrayImage&inSE, SimpleGrayImage &outImg)
{
    outImg.resize(inImg.width(), inImg.height());
    
    SimpleGrayImage tempImg1;
    
    SimpleGrayImage tempImg2;
    
    erosion (inImg, inSE, tempImg1);
    dilatation (inImg, inSE, tempImg2);
    
    for (int i = 0; i < outImg.height(); i++)
    {
        for (int j = 0; j < outImg.width(); j++)
        {
            outImg[i][j] = tempImg2[i][j] - tempImg1[i][j];
        }
    }
}
```
