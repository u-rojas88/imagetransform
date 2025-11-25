/*
 * always winning
 */

#ifndef IMAGE_H__
#define IMAGE_H__

typedef unsigned char uchar;

typedef struct {
  int height;
  int width;
  int colortype;
  int bitdepth;
  int channels;
  uchar **pxls;
} Image;

int read(Image *, const char *);
void printstruct(const Image, int);

#endif
