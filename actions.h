#ifndef ACTIONS_H__
#define ACTIONS_H__

#include "image.h"

#define ARGS      2

enum resampling {
  NEAREST,
};

enum color {
  NONE,
  RGB,
  ANSI,
};

void toascii(const Image, const char *, const char *);
void toasciirgb(const Image, const char *, const char *);
Image resize(const Image, double, double, enum resampling);


#endif
