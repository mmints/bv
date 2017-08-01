#include "SimpleImage/SimpleGrayImage.h"
#include "SimpleImage/SimpleFloatImage.h"

/** @param in        Referenz auf das zu filternde Eingabebild
 *  @param out       Referenz auf ein Bildobjekt für das Ergebnis
 *  @param mask      Referenz auf eine Filter-Maske
 *  @brief Die Funktion filtert das Eingabebild mit der 2D-Maske mask.
 *  Randbehandlung durch "Spiegeln am Rand mit Randverdopplung".
 *  Unterteilung in die 9 unterschiedlichen Überlappungsbereiche, dadurch
 *  keine Bereichsüberprüfungen in den inneren Schleifen nötig.
 */

void apply_mask(const SimpleGrayImage &in, SimpleGrayImage &out, const SimpleFloatImage &mask)
{
  const int W = in.width();
  const int H = in.height();

  if (mask.width() < 1 || mask.height() < 1)
    throw "apply_mask: leere Maske";
  if (mask.width() % 2 != 1 || mask.height() % 2 != 1)
    throw "apply_mask: Masken-Breite oder -Höhe nicht ungerade";
    if (mask.width() > W || mask.height() > H)
      throw "apply_mask: Maske ist größer als das zu filternde Bild";
  const int radh = (mask.width()  - 1) / 2; // mask radius horizontal
  const int radv = (mask.height() - 1) / 2; // mask radius vertical
  out.resize (W, H);
  
  for (int i = 0; i < radv; i++) { // maske ragt oben über das Bild
    for (int j = 0; j < radh; j++) { // Maske ragt oben UND links über
      double sum = 0;
      for (int mi = -radv; mi < -i; mi++) { // vertical außerhalb
        const int ki = radv + mi;
        const int ii = -1 - i - mi;
        for (int mj = -radh; mj < -j; mj++) { // draussen
          sum += in[ii][-1-j-mj] * mask[ki][radh+mj];
        }
        for (int mj = -j; mj <= radh; mj++) { // "drinnen"
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      for (int mi = -i; mi <= radv; mi++) { // vertical innerhalb
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj < -j; mj++) { // draussen
          sum += in[ii][-1-j-mj] * mask[ki][radh+mj];
        }
        for (int mj = -j; mj <= radh; mj++) { // drinnen
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
    for (int j = radh; j < W-radh; j++) { // Maske ragt NUR oben über
      double sum = 0;
      for (int mi = -radv; mi < -i; mi++) { // oben überragender Teil
        const int ki = radv + mi;
        const int ii = -1 - i - mi;
        for (int mj = -radh; mj <= radh; mj++) {
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      for (int mi = -i; mi <= radv; mi++) { // innen liegender Teil
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj <= radh; mj++) {
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
    for (int j = W-radh; j < W; j++) { // Maske ragt oben UND rechts über
      int ofh = W+W-j-1; // offset horizontal
      double sum = 0;
      for (int mi = -radv; mi < -i; mi++) { // oben überragender Teil
        const int ki = radv + mi;
        const int ii = -1 -i - mi;
        for (int mj = -radh; mj < (W-j); mj++) { // "drinnen"
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
        for (int mj = W-j; mj <= radh; mj++) { // draussen
          sum += in[ii][ofh-mj] * mask[ki][radh+mj];
        }
      }
      for (int mi = -i; mi <= radv; mi++) { // innen liegender Teil
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj < (W-j); mj++) { // drinnen
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
        for (int mj = W-j; mj <= radh; mj++) { // draussen
          sum += in[ii][ofh-mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
  }
  // =========== Maske ragt nur links oder rechts über, nicht oben oder unten
  for (int i = radv; i < H-radv; i++) {
    for (int j = 0; j < radh; j++) { // Maske ragt links über
      double sum = 0;
      for (int mi = -radv; mi <= radv; mi++) {
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj < -j; mj++) { // draussen
          sum += in[ii][-1-j-mj] * mask[ki][radh+mj];
        }
        for (int mj = -j; mj <= radh; mj++) { // drinnen
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
    for (int j = radh; j < W-radh; j++) { // Maske liegt völlig innerhalb
      double sum = 0;
      for (int mi = -radv; mi <= radv; mi++) {
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj <= radh; mj++) {
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
    for (int j = W-radh; j < W; j++) { // Maske ragt rechts über
      int ofh = W+W-j-1; // offset horizontal
      double sum = 0;
      for (int mi = -radv; mi <= radv; mi++) {
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj < (W-j); mj++) { // drinnen
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
        for (int mj = W-j; mj <= radh; mj++) { // draussen
          sum += in[ii][ofh-mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
  }
  // ==================================================================
  for (int i = H-radv; i < H; i++) { // Maske ragt unten über das Bild
    int ofv = H+H-i-1; // offset vertical
    for (int j = 0; j < radh; j++) { // Maske ragt unten UND links über
      double sum = 0;
      for (int mi = -radv; mi < H-i; mi++) { // vertical innerhalb
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj < -j; mj++) { // draussen
          sum += in[ii][-1-j-mj] * mask[ki][radh+mj];
        }
        for (int mj = -j; mj <= radh; mj++) { // drinnen
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      for (int mi = H-i; mi <= radv; mi++) { // vertical außerhalb
        const int ki = radv + mi;
        const int ii =  ofv - mi;
        for (int mj = -radh; mj < -j; mj++) { // draussen
          sum += in[ii][-1-j-mj] * mask[ki][radh+mj];
        }
        for (int mj = -j; mj <= radh; mj++) { // "drinnen"
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
    for (int j = radh; j < W-radh; j++) { // Maske ragt NUR unten über
      double sum = 0;
      for (int mi = -radv; mi < H-i; mi++) { // innen liegender Teil
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj <= radh; mj++) {
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      for (int mi = H-i; mi <= radv; mi++) { // unten überragender Teil
        const int ki = radv + mi;
        const int ii =  ofv - mi;
        for (int mj = -radh; mj <= radh; mj++) {
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
    for (int j = W-radh; j < W; j++) { // Maske ragt unten UND rechts über
      int ofh = W+W-j-1; // offset horizontal
      double sum = 0;
      for (int mi = -radv; mi < H-i; mi++) { // innen liegender Teil
        const int ki = radv + mi;
        const int ii =    i + mi;
        for (int mj = -radh; mj < (W-j); mj++) { // drinnen
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
        for (int mj = W-j; mj <= radh; mj++) { // draussen
          sum += in[ii][ofh-mj] * mask[ki][radh+mj];
        }
      }
      for (int mi = H-i; mi <= radv; mi++) { // unten überragender Teil
        const int ki = radv + mi;
        const int ii =  ofv - mi;
        for (int mj = -radh; mj < (W-j); mj++) { // "drinnen"
          sum += in[ii][j+mj] * mask[ki][radh+mj];
        }
        for (int mj = W-j; mj <= radh; mj++) { // draussen
          sum += in[ii][ofh-mj] * mask[ki][radh+mj];
        }
      }
      out[i][j] = clampToByte (static_cast<int>(sum));
    }
  }
}
